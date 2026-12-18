#include "lff4.h"

#include "fold/graph/vertices.h"
#include "fold/graph/properties.h"
#include "fold/graph/edges.h"
#include "fold/graph/faces.h"

#include "math/vector2.h"

struct GenerationContext {
	union {
		struct FoldFileGenerateLFF4Parameters parameters;
		struct {
			usize columns, rows;
			bool dual_maekawa;
			usize min_frames;
			usize max_frames;
			usize seed;
		};
	};
	RNG* rng;
};

static inline
Error fold_file_generate_lff4_step2(FoldFile* file,
	struct GenerationContext* context)
{
	FoldFrame* key_frame = fold_file_get_key_frame(file);
	FoldGraph* graph = &key_frame->graph;

	TRY(fold_graph_VV_from_EV(graph, false));

	MAP_CREATE(EV_map, usize, usize);
	TRY_OR_ELSE(fold_graph_get_EV_map(graph, &EV_map),
		map_destroy(&EV_map));

	TRY_OR_ELSE(fold_graph_VE_from_VV(graph, &EV_map),
		map_destroy(&EV_map));

	if (context->dual_maekawa) {
		TRY_OR_ELSE(fold_graph_FE_from_FV(graph, &EV_map),
			map_destroy(&EV_map));
	}

	map_destroy(&EV_map);
	long double maekawa_edges = (long double)
		(MAX(context->columns * context->rows - 2, 0));

	long double maekawa_variants = POW(2.0L, maekawa_edges);
	long double progress = 0.0, progress_step = 1.0;
	long double progress_stop = maekawa_variants;
	usize progress_frames = 0;

	if (context->max_frames != 0) {
		long double max_frames = (long double)context->max_frames;
		progress_stop = MIN(progress_stop, max_frames);
	}

	bool can_finish_early = BOOL(context->seed != 0);
	can_finish_early &= NOT(context->dual_maekawa);

	if (can_finish_early) {
		long double r = random_f64_in_range(
			context->rng, MIN(F64(context->min_frames)
				/ F64(progress_stop), 1.0), 1.0);

		long double _progress_stop = progress_stop;
		progress_stop = FLOOR(r * progress_stop) + 1.0;
		progress_stop = MIN(progress_stop, _progress_stop);
	} else if (context->max_frames == 0 && maekawa_variants >= 1e6) {
		fprintf(stderr, ANSI_COLOR_BOLD
			ANSI_COLOR_YELLOW "WARNING" ANSI_COLOR_RESET ": "
			ANSI_COLOR_YELLOW "risking running out of memory"
			ANSI_COLOR_RESET "\n");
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
		bool has_finished = BOOL(ei == graph->EA.size);
		bool can_append_frame = BOOL(has_finished);
		can_append_frame &= NOT(can_finish_early);

		if (has_finished) {
			progress += 1.0L;
			progress_frames++;
			if (progress >= progress_step) {
				progress_step += step;
				fprintf(stderr, "\rProgress: %5.1Lf%%",
					100.0L * (progress / progress_stop));
				fflush(stderr);
			}
		}

		if (has_finished && can_finish_early) {
			if (progress >= progress_stop) break;
		}

		if (can_append_frame) {
			if (progress_frames > context->max_frames) {
				if (context->max_frames != 0) break;
			}
		}

		if (can_append_frame) {
			if (progress_frames <= context->min_frames) {
				can_append_frame = false;
			}
		}

		if (can_append_frame && context->dual_maekawa) {
			if NOT(fold_graph_is_dual_maekawa_compliant(graph)) {
				can_append_frame = false;
			}
		}

		if (can_append_frame) {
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

		if (has_finished) {
			ei_next = USIZE_MAX;
			ARRAY_FOR_EACH_IN_RANGE_FROM_END(&graph->EA,
				index, FoldGraphEdgeAssignment*, ea, e0, ei)
			{
				if (*ea == FOLD_GRAPH_EDGE_ASSIGNMENT_BOUNDARY) continue;
				ei_next = index;
				break;
			}

			if (ei_next == USIZE_MAX) break;
			ei = ei_next;
			continue;
		}

		FoldGraphEdgeAssignment* eA = array_get(&graph->EA, ei);
		if (*eA == FOLD_GRAPH_EDGE_ASSIGNMENT_UNKNOWN) {
			*eA = FOLD_GRAPH_EDGE_ASSIGNMENT_VALLEY;
		} else if (*eA == FOLD_GRAPH_EDGE_ASSIGNMENT_VALLEY) {
			*eA = FOLD_GRAPH_EDGE_ASSIGNMENT_MOUNTAIN;
		} else if (*eA == FOLD_GRAPH_EDGE_ASSIGNMENT_MOUNTAIN) {
			*eA = FOLD_GRAPH_EDGE_ASSIGNMENT_UNKNOWN;

			ei_next = USIZE_MAX;
			ARRAY_FOR_EACH_IN_RANGE_FROM_END(&graph->EA,
				index, FoldGraphEdgeAssignment*, ea, e0, ei)
			{
				if (*ea == FOLD_GRAPH_EDGE_ASSIGNMENT_BOUNDARY) continue;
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
			usize M_edges = 0, V_edges = 0, U_edges = 0;
			bool is_boundary = false;

			ARRAY_FOR_EACH_IN_RANGE(&graph->VE.data,
				_, usize*, vei, ve_start, ve_end)
			{
				FoldGraphEdgeAssignment* ea = array_get(&graph->EA, *vei);
				if (*ea == FOLD_GRAPH_EDGE_ASSIGNMENT_BOUNDARY) {
					is_boundary = true;
					break;
				} else if (*ea == FOLD_GRAPH_EDGE_ASSIGNMENT_MOUNTAIN) {
					M_edges++;
				} else if (*ea == FOLD_GRAPH_EDGE_ASSIGNMENT_VALLEY) {
					V_edges++;
				} else if (*ea == FOLD_GRAPH_EDGE_ASSIGNMENT_UNKNOWN) {
					U_edges++;
				}
			}

			if (is_boundary) continue;
			if (M_edges == 0 && V_edges == 0) continue;
			usize MV = MAX(M_edges, V_edges) - MIN(M_edges, V_edges);

			if (U_edges == 0 && MV != 2) {
				is_edge_maekawa_compliant = false;
				break;
			}

			if (U_edges != 0 && MV > U_edges + 2) {
				is_edge_maekawa_compliant = false;
				break;
			}
		}

		if (is_edge_maekawa_compliant) ei++;
	}

	bool can_clear = BOOL(context->seed == 0);
	can_clear |= BOOL(context->dual_maekawa &&
		file->frames.size == 1);

	if (can_clear) {
		ARRAY_FOR_EACH(&graph->EA, index, FoldGraphEdgeAssignment*, ea) {
			if (*ea == FOLD_GRAPH_EDGE_ASSIGNMENT_BOUNDARY) continue;
			ARRAY_SET(&graph->EA, index, FoldGraphEdgeAssignment,
				FOLD_GRAPH_EDGE_ASSIGNMENT_JOIN);
		}
	}

	else if (context->dual_maekawa) {
		usize index = random_usize_in_range(
			context->rng, 1, (file->frames.size - 1));

		FoldFrame* frame = array_get(&file->frames, index);
		TRY(array_copy(&graph->EA, &frame->graph.EA));
		TRY(array_resize(&file->frames, 1));
	}

	fprintf(stderr, "\rProgress: 100.0%%\n");
	fflush(stderr);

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
			: FOLD_GRAPH_EDGE_ASSIGNMENT_UNKNOWN;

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
				: FOLD_GRAPH_EDGE_ASSIGNMENT_UNKNOWN;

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

	return fold_file_generate_lff4_step2(file, context);
}

Error fold_file_generate_lff4(FoldFile* file,
	const struct FoldFileGenerateLFF4Parameters* parameters)
{
	TRY(fold_file_recreate(file));
	FoldFrame* key_frame = fold_file_get_key_frame(file);

	FoldGraph* graph = &key_frame->graph;
	graph->VC.element_size = sizeof(Vector2);

	struct GenerationContext context;
	context.parameters = *parameters;
	context.rng = NULL;

	context.columns = MAX(context.columns, 1);
	context.rows = MAX(context.rows, 1);

	if (context.max_frames != 0) {
		context.min_frames = MIN(
			context.min_frames,
			context.max_frames);
	}

	random_set_seed(context.rng, context.seed);
	return fold_file_generate_lff4_step1(file, &context);
}