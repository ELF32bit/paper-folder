#include "lff4.h"

#include "fold/graph/vertices.h"
#include "fold/graph/properties.h"

#include "math/vector2.h"

#include <math.h>

struct GenerationContext {
	union {
		struct FoldFileGenerateLFF4Parameters parameters;
		struct {
			usize columns, rows;
			usize max_frames;
			usize seed;
		};
	};
	bool success;
	RNG* rng;
};

static inline
Error fold_file_generate_lff4_step2(FoldFile* file,
	struct GenerationContext* context)
{
	FoldFrame* key_frame = fold_file_get_key_frame(file);
	FoldGraph* graph = &key_frame->graph;

	TRY(fold_graph_VV_from_EV(graph, false));
	TRY(fold_graph_VE_from_VV(graph, NULL));

	int grid_size = MAX(context->columns * context->rows, 2);
	long double maekawa_variants = ldexpl(1.0, (grid_size - 2));
	long double progress = 0.0, progress_step = 1.0;
	long double progress_stop = maekawa_variants;

	if (context->max_frames != 0) {
		long double max_frames = (long double)context->max_frames;
		progress_stop = MIN(progress_stop, max_frames);
	}

	if (context->seed != 0) {
		long double r = random_f64_in_range(context->rng, 0.0, 1.0);
		long double _progress_stop = progress_stop;
		progress_stop = FLOOR(r * progress_stop) + 1.0;
		progress_stop = MIN(progress_stop, _progress_stop);
	} else if (context->max_frames == 0 && maekawa_variants >= 1e6) {
		fprintf(stderr, ANSI_COLOR_BOLD ANSI_COLOR_YELLOW);
		fprintf(stderr, "WARNING" ANSI_COLOR_RESET ": ");
		fprintf(stderr, ANSI_COLOR_YELLOW);
		fprintf(stderr, "risking running out of memory");
		fprintf(stderr, ANSI_COLOR_RESET "\n");
	}

	long double step = FLOOR((progress_stop - 1.0) / 1000.0);
	step = MAX(step, 1.0);

	usize e0 = graph->EA.size;
	ARRAY_FOR_EACH(&graph->EA, ei, FoldGraphEdgeAssignment*, ea) {
		if (*ea == FOLD_GRAPH_EDGE_ASSIGNMENT_BOUNDARY) continue;
		ARRAY_SET(&graph->EA, ei, FoldGraphEdgeAssignment,
			FOLD_GRAPH_EDGE_ASSIGNMENT_VALLEY);
		e0 = ei + 1;
		break;
	}

	usize ei = e0;
	while (true) {
		usize ei_next = graph->EA.size;
		ARRAY_FOR_EACH_IN_RANGE(&graph->EA, index,
			FoldGraphEdgeAssignment*, ea, ei, graph->EA.size)
		{
			if (*ea == FOLD_GRAPH_EDGE_ASSIGNMENT_BOUNDARY) continue;
			ei_next = index;
			break;
		}
		ei = ei_next;

		if (ei == graph->EA.size) {
			progress += 1.0L;
			if (progress >= progress_step) {
				progress_step += step;
				fprintf(stderr, "\rProgress: %5.1Lf%%",
					100.0L * (progress / progress_stop));
				fflush(stderr);
			}
		}

		if (ei == graph->EA.size && context->seed != 0) {
			if (progress >= progress_stop) break;
		}

		if (ei == graph->EA.size && context->seed == 0) {
			if ((file->frames.size - 1) >= context->max_frames) {
				if (context->max_frames != 0) break;
			}
		}

		if (ei == graph->EA.size && context->seed == 0) {
			FOLD_FRAME_CREATE(frame);
			frame.inherit = true;
			frame.parent = 0;

			TRY_OR_ELSE(array_copy(&frame.graph.EA, &graph->EA),
				fold_frame_destroy(&frame));

			TRY_OR_ELSE(array_append(&file->frames, &frame),
				fold_frame_destroy(&frame));

			key_frame = fold_file_get_key_frame(file);
			graph = &key_frame->graph;
		}

		if (ei == graph->EA.size) {
			ei_next = USIZE_MAX;
			ARRAY_FOR_EACH_IN_RANGE_FROM_END(&graph->EA, index,
				FoldGraphEdgeAssignment*, ea, e0, ei)
			{
				if (*ea == FOLD_GRAPH_EDGE_ASSIGNMENT_BOUNDARY) continue;
				ei_next = index;
				break;
			}

			if (ei_next == USIZE_MAX) break;
			ei = ei_next;
			continue;
		}

		FoldGraphEdgeAssignment* ea = array_get(&graph->EA, ei);
		if (*ea == FOLD_GRAPH_EDGE_ASSIGNMENT_JOIN) {
			*ea = FOLD_GRAPH_EDGE_ASSIGNMENT_VALLEY;
		} else if (*ea == FOLD_GRAPH_EDGE_ASSIGNMENT_VALLEY) {
			*ea = FOLD_GRAPH_EDGE_ASSIGNMENT_MOUNTAIN;
		} else if (*ea == FOLD_GRAPH_EDGE_ASSIGNMENT_MOUNTAIN) {
			*ea = FOLD_GRAPH_EDGE_ASSIGNMENT_JOIN;

			ei_next = USIZE_MAX;
			ARRAY_FOR_EACH_IN_RANGE_FROM_END(&graph->EA, index,
				FoldGraphEdgeAssignment*, _ea, e0, ei)
			{
				if (*_ea == FOLD_GRAPH_EDGE_ASSIGNMENT_BOUNDARY) continue;
				ei_next = index;
				break;
			}

			if (ei_next == USIZE_MAX) break;
			ei = ei_next;
			continue;
		}

		FoldGraphEdge* edge = array_get(&graph->EV, ei);
		bool is_edge_maekawa_compliant = true;

		FOR_EACH(index, 2) {
			usize ab = edge->components[index];
			usize ve_start = array2_start_offset_at(&graph->VE, ab);
			usize ve_end = array2_end_offset_at(&graph->VE, ab);
			usize M_edges = 0, V_edges = 0, J_edges = 0;
			bool is_boundary = false;

			ARRAY_FOR_EACH_IN_RANGE(&graph->VE.data,
				i, usize*, vei, ve_start, ve_end)
			{
				FoldGraphEdgeAssignment* vei_ea = array_get(&graph->EA, *vei);
				if (*vei_ea == FOLD_GRAPH_EDGE_ASSIGNMENT_BOUNDARY) {
					is_boundary = true;
					break;
				} else if (*vei_ea == FOLD_GRAPH_EDGE_ASSIGNMENT_MOUNTAIN) {
					M_edges++;
				} else if (*vei_ea == FOLD_GRAPH_EDGE_ASSIGNMENT_VALLEY) {
					V_edges++;
				} else if (*vei_ea == FOLD_GRAPH_EDGE_ASSIGNMENT_JOIN) {
					J_edges++;
				}
			}

			if (is_boundary) continue;
			usize MV = MAX(M_edges, V_edges) - MIN(M_edges, V_edges);

			if (J_edges == 0 && MV != 2) {
				is_edge_maekawa_compliant = false;
				break;
			}

			if (J_edges > 0 && (M_edges + V_edges + J_edges) % 2 != 0) {
				is_edge_maekawa_compliant = false;
				break;
			}

			if (J_edges > 0 && MV > J_edges + 2) {
				is_edge_maekawa_compliant = false;
				break;
			}
		}

		if (is_edge_maekawa_compliant) ei++;
	}

	if (context->seed == 0) {
		ARRAY_FOR_EACH(&graph->EA, index, FoldGraphEdgeAssignment*, ea) {
			if (*ea == FOLD_GRAPH_EDGE_ASSIGNMENT_BOUNDARY) continue;
			ARRAY_SET(&graph->EA, index, FoldGraphEdgeAssignment,
				FOLD_GRAPH_EDGE_ASSIGNMENT_JOIN);
		}
	}

	fprintf(stderr, "\rProgress: 100.0%%\n");
	fflush(stderr);

	context->success = true;
	return OK;
}

static inline
Error fold_file_generate_lff4_step1(FoldFile* file,
	struct GenerationContext* context)
{
	FoldFrame* key_frame = fold_file_get_key_frame(file);
	FoldGraph* graph = &key_frame->graph;

	TRY_ADD(context->columns, 1);
	usize vx = context->columns + 1;

	TRY_ADD(context->rows, 1);
	usize vy = context->rows + 1;

	TRY_MULTIPLY(context->columns, vy);
	usize ex = context->columns * vy;

	TRY_MULTIPLY(context->rows, vx);
	usize ey = context->rows * vx;

	TRY_MULTIPLY(vx, vy);
	usize VC_size = vx * vy;

	TRY_ADD(ex, ey);
	usize EV_size = ex + ey;

	TRY_MULTIPLY(context->columns, context->rows);
	usize FV_size = context->columns * context->rows;

	TRY_MULTIPLY(FV_size, 4);
	TRY(array_resize(&graph->VC, VC_size));
	TRY(array_resize(&graph->EV, EV_size));
	TRY(array_resize(&graph->EA, EV_size));
	TRY(array_resize(&graph->FV.data, FV_size * 4));
	TRY(array_resize(&graph->FV.offsets, FV_size));
	FOR_EACH(index, graph->FV.offsets.size) {
		ARRAY_SET(&graph->FV.offsets, index,
			usize, (index + 1) * 4);
	}

	FOR_EACH(y, vy) {
		FOR_EACH(x, vx) {
			Vector2 vc;
			vc.x = REAL(x);
			vc.y = REAL(y);

			usize vi = y * vx + x;
			array_set(&graph->VC, vi, &vc);
		}
	}

	usize ei = 0;
	FOR_EACH(y, vy) {
		bool is_boundary = (y == 0 || y == vy - 1);
		FoldGraphEdgeAssignment ea = (is_boundary)
			? FOLD_GRAPH_EDGE_ASSIGNMENT_BOUNDARY
			: FOLD_GRAPH_EDGE_ASSIGNMENT_JOIN;

		FOR_EACH(x, vx - 1) {
			FoldGraphEdge ev;
			ev.a = y * vx + x;
			ev.b = y * vx + (x + 1);
			array_set(&graph->EV, ei, &ev);
			array_set(&graph->EA, ei, &ea);
			ei++;
		}
	}

	FOR_EACH(y, vy - 1) {
		FOR_EACH(x, vx) {
			bool is_boundary = (x == 0 || x == vx - 1);
			FoldGraphEdgeAssignment ea = (is_boundary)
				? FOLD_GRAPH_EDGE_ASSIGNMENT_BOUNDARY
				: FOLD_GRAPH_EDGE_ASSIGNMENT_JOIN;

			FoldGraphEdge ev;
			ev.a = y * vx + x;
			ev.b = (y + 1) * vx + x;
			array_set(&graph->EV, ei, &ev);
			array_set(&graph->EA, ei, &ea);
			ei++;
		}
	}

	FOR_EACH(y, vy - 1) {
		FOR_EACH(x, vx - 1) {
			usize v00 = y * vx + x;
			usize v10 = y * vx + (x + 1);
			usize v11 = (y + 1) * vx + (x + 1);
			usize v01 = (y + 1) * vx + x;

			usize fvi = (y * (vx - 1) + x) * 4;
			array_set(&graph->FV.data, fvi + 0, &v00);
			array_set(&graph->FV.data, fvi + 1, &v10);
			array_set(&graph->FV.data, fvi + 2, &v11);
			array_set(&graph->FV.data, fvi + 3, &v01);
		}
	}

	TRY(fold_file_generate_lff4_step2(file, context));
	return OK;
}

Error fold_file_generate_lff4(FoldFile* file,
	const struct FoldFileGenerateLFF4Parameters* parameters)
{
	TRY(fold_file_recreate(file));
	FoldFrame* key_frame = fold_file_get_key_frame(file);

	FoldGraph* graph = &key_frame->graph;
	graph->VC.element_size = sizeof(Vector2);

	struct GenerationContext c;
	c.parameters = *parameters;
	c.columns = MAX(c.columns, 1);
	c.rows = MAX(c.rows, 1);

	c.rng = NULL;
	random_set_seed(c.rng, c.seed);
	c.success = false;

	while NOT(c.success) {
		TRY(fold_file_generate_lff4_step1(file, &c));
	}

	return OK;
}