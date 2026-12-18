#include "lff.h"

#include "fold/graph/vertices.h"
#include "fold/graph/properties.h"
#include "fold/graph/edges.h"
#include "fold/graph/faces.h"

#include "math/vector2.h"
#include "definitions/constants.h"

#undef REAL
#define REAL double
#include "triangle.h"

struct GenerationContext {
	union {
		struct FoldFileGenerateLFFParameters parameters;
		struct {
			usize min_boundary_vertices;
			usize max_boundary_vertices;
			usize min_interior_vertices;
			usize max_interior_vertices;
			real boundary_offset;
			real cell_size;
			real kawasaki_error;
			bool dual_maekawa;
			usize min_frames;
			usize max_frames;
			usize graph_seed;
			usize seed;
		};
	};
	bool success;
	RNG* graph_rng;
	RNG* rng;
};

static inline
void _triangulateio_destroy(struct triangulateio* io) {
	trifree(io->pointlist);
	trifree(io->pointattributelist);
	trifree(io->pointmarkerlist);
	trifree(io->trianglelist);
	trifree(io->triangleattributelist);
	trifree(io->trianglearealist);
	trifree(io->neighborlist);
	trifree(io->segmentlist);
	trifree(io->segmentmarkerlist);
	trifree(io->holelist);
	trifree(io->regionlist);
	trifree(io->edgelist);
	trifree(io->edgemarkerlist);
	trifree(io->normlist);
}

static inline
Error fold_file_generate_lff_step5(FoldFile* file,
	struct GenerationContext* context)
{
	FoldFrame* key_frame = fold_file_get_key_frame(file);
	FoldGraph* graph = &key_frame->graph;

	TRY(fold_graph_VV_from_EV(graph, true));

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
	usize progress_frames = 0;
	if (context->max_frames != 0) {
		if (context->max_frames == context->min_frames) {
			context->success = true;
			return OK;
		}
	}

	usize e0 = graph->EA.size;
	ARRAY_FOR_EACH(&graph->EA, ei, FoldGraphEdgeAssignment*, ea) {
		if (*ea == FOLD_GRAPH_EDGE_ASSIGNMENT_BOUNDARY) continue;
		e0 = ei;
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
		if (has_finished) progress_frames++;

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
			FOLD_GRAPH_CREATE(new_graph);

			TRY_OR_ELSE(array_copy(&new_graph.EV, &graph->EV),
				fold_graph_destroy(&new_graph));

			TRY_OR_ELSE(array_copy(&new_graph.EA, &graph->EA),
				fold_graph_destroy(&new_graph));

			TRY_OR_ELSE(array2_copy(&new_graph.FV, &graph->FV),
				fold_graph_destroy(&new_graph));

			/* TODO: implement method */
			//TRY_OR_ELSE(fold_graph_FV_untriangulate(&new_graph),
			//	fold_graph_destroy(&new_graph));

			TRY_OR_ELSE(fold_graph_FE_from_FV(&new_graph, NULL),
				fold_graph_destroy(&new_graph));

			if NOT(fold_graph_is_dual_maekawa_compliant(&new_graph)) {
				can_append_frame = false;
			}

			fold_graph_destroy(&new_graph);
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
			bool can_prune = true;
			ARRAY_FOR_EACH_IN_RANGE_FROM_END(&graph->EA,
				index, FoldGraphEdgeAssignment*, ea, e0, ei)
			{
				if (*ea == FOLD_GRAPH_EDGE_ASSIGNMENT_VALLEY) {
					can_prune = false;
					break;
				}
			}
			*eA = (can_prune)
				? FOLD_GRAPH_EDGE_ASSIGNMENT_JOIN
				: FOLD_GRAPH_EDGE_ASSIGNMENT_MOUNTAIN;
		} else if (*eA == FOLD_GRAPH_EDGE_ASSIGNMENT_MOUNTAIN) {
			*eA = FOLD_GRAPH_EDGE_ASSIGNMENT_JOIN;
		} else if (*eA == FOLD_GRAPH_EDGE_ASSIGNMENT_JOIN) {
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
		bool is_edge_kawasaki_compliant = true;

		FOR_EACH(index, 2) {
			usize ab = edge->components[index];
			usize ve_start = array2_start_offset_at(&graph->VE, ab);
			usize ve_end = array2_end_offset_at(&graph->VE, ab);
			usize M_edges = 0, V_edges = 0, U_edges = 0;
			bool is_boundary = false;

			ARRAY_FOR_EACH_IN_RANGE(&graph->VE.data,
				i, usize*, vei, ve_start, ve_end)
			{
				FoldGraphEdgeAssignment* ea = array_get(&graph->EA, *vei);
				if (*ea == FOLD_GRAPH_EDGE_ASSIGNMENT_BOUNDARY) {
					is_boundary = true;
				} else if (*ea == FOLD_GRAPH_EDGE_ASSIGNMENT_MOUNTAIN) {
					M_edges++;
				} else if (*ea == FOLD_GRAPH_EDGE_ASSIGNMENT_VALLEY) {
					V_edges++;
				} else if (*ea == FOLD_GRAPH_EDGE_ASSIGNMENT_UNKNOWN) {
					U_edges++;
				}
			}

			if (U_edges == 0 && M_edges == 0 && V_edges == 0) {
				is_edge_maekawa_compliant = false;
				break;
			}

			if (is_boundary) continue;
			usize MV = MAX(M_edges, V_edges) - MIN(M_edges, V_edges);
			if (U_edges == 0 && (M_edges == 0 || V_edges == 0)) {
				is_edge_maekawa_compliant = false;
				break;
			}

			if (U_edges == 0 && MV != 2) {
				is_edge_maekawa_compliant = false;
				break;
			}

			if (U_edges != 0 && MV > U_edges + 2) {
				is_edge_maekawa_compliant = false;
				break;
			}

			if (U_edges != 0) continue;
			if NOT(fold_graph_is_vertex_kawasaki_compliant(
				graph, ab, context->kawasaki_error)) {
				is_edge_kawasaki_compliant = false;
				break;
			}
		}

		if NOT(is_edge_maekawa_compliant) continue;
		if (is_edge_kawasaki_compliant) ei++;
	}

	context->success = BOOL(file->frames.size > 1);
	if NOT(context->success) return OK;

	if (context->seed == 0) {
		ARRAY_FOR_EACH(&graph->EA, index, FoldGraphEdgeAssignment*, ea) {
			if (*ea == FOLD_GRAPH_EDGE_ASSIGNMENT_BOUNDARY) continue;
			ARRAY_SET(&graph->EA, index, FoldGraphEdgeAssignment,
				FOLD_GRAPH_EDGE_ASSIGNMENT_JOIN);
		}
	}

	else if (context->seed != 0) {
		usize index = random_usize_in_range(
			context->rng, 1, (file->frames.size - 1));

		FoldFrame* frame = array_get(&file->frames, index);
		TRY(array_copy(&graph->EA, &frame->graph.EA));
		TRY(array_resize(&file->frames, 1));
	}

	return OK;
}

static inline
Error fold_file_generate_lff_step4(FoldFile* file,
	struct GenerationContext* context)
{
	FoldFrame* key_frame = fold_file_get_key_frame(file);
	FoldGraph* graph = &key_frame->graph;

	struct triangulateio in = {0};
	struct triangulateio out = {0};

	bool is_real = false;
	in.numberofpoints = graph->VC.size;
	if (sizeof(REAL) == sizeof(real)) {
		in.pointlist = graph->VC.data;
		is_real = true;
	} else {
		TRY_MULTIPLY(graph->VC.size, 2);
		TRY_SIZEOF(REAL, graph->VC.size * 2);
		in.pointlist = malloc(SIZEOF(REAL, graph->VC.size * 2));
		ARRAY_FOR_EACH(&graph->VC, index, Vector2*, vc) {
			in.pointlist[index * 2 + 0] = (REAL)vc->x;
			in.pointlist[index * 2 + 1] = (REAL)vc->y;
		}
	}

	triangulate("zeQ", &in, &out, NULL);

	TRY_OR_ELSE(array_resize(&graph->EV, out.numberofedges),
		if NOT(is_real) free(in.pointlist);
		_triangulateio_destroy(&out));

	TRY_OR_ELSE(array_resize(&graph->EA, out.numberofedges),
		if NOT(is_real) free(in.pointlist);
		_triangulateio_destroy(&out));

	TRY_OR_ELSE(array_resize(&graph->FV.data, out.numberoftriangles * 3),
		if NOT(is_real) free(in.pointlist);
		_triangulateio_destroy(&out));

	TRY_OR_ELSE(array_resize(&graph->FV.offsets, out.numberoftriangles),
		if NOT(is_real) free(in.pointlist);
		_triangulateio_destroy(&out));

	FOR_EACH(index, out.numberofedges) {
		FoldGraphEdge edge;
		edge.a = out.edgelist[index * 2 + 0];
		edge.b = out.edgelist[index * 2 + 1];
		array_set(&graph->EV, index, &edge);

		if (out.edgemarkerlist[index] == 0) {
			ARRAY_SET(&graph->EA, index, FoldGraphEdgeAssignment,
				FOLD_GRAPH_EDGE_ASSIGNMENT_UNKNOWN);
		} else {
			ARRAY_SET(&graph->EA, index, FoldGraphEdgeAssignment,
				FOLD_GRAPH_EDGE_ASSIGNMENT_BOUNDARY);
		}
	}

	FOR_EACH(index, out.numberoftriangles) {
		usize a = out.trianglelist[index * 3 + 0];
		usize b = out.trianglelist[index * 3 + 1];
		usize c = out.trianglelist[index * 3 + 2];
		array_set(&graph->FV.data, index * 3 + 0, &a);
		array_set(&graph->FV.data, index * 3 + 1, &b);
		array_set(&graph->FV.data, index * 3 + 2, &c);
		ARRAY_SET(&graph->FV.offsets, index, usize,
			index * 3 + 3);
	}

	_triangulateio_destroy(&out);
	if NOT(is_real) free(in.pointlist);
	return fold_file_generate_lff_step5(file, context);
}

static inline
Error fold_file_generate_lff_step3(FoldFile* file,
	struct GenerationContext* context)
{
	FoldFrame* key_frame = fold_file_get_key_frame(file);
	FoldGraph* graph = &key_frame->graph;

	SET_CREATE(set, usize);
	set.hash = usize_hash_identity;

	ARRAY_CREATE(unique_vertices, Vector2);
	TRY_OR_ELSE(array_resize(&unique_vertices, graph->VC.size),
		array_destroy(&unique_vertices);
		set_destroy(&set));

	unique_vertices.size = 0;
	usize unique_boundary_vertices = 0;
	usize unique_interior_vertices = 0;
	ARRAY_FOR_EACH(&graph->VC, vi, Vector2*, vc) {
		isize ix = ISIZE(vc->x / context->cell_size);
		isize iy = ISIZE(vc->y / context->cell_size);

		bool is_duplicate = false;
		for (int dx = -1; dx <= 1; dx++) {
			for (int dy = -1; dy <= 1; dy++) {
				usize cell = USIZE(hash_isize_pack2(ix + dx, iy + dy));
				if (set_has(&set, &cell)) {
					is_duplicate = true;
					break;
				}
			}
			if (is_duplicate) break;
		}
		if (is_duplicate) continue;

		usize cell = USIZE(hash_isize_pack2(ix, iy));
		TRY_OR_ELSE(set_add(&set, &cell),
			array_destroy(&unique_vertices);
			set_destroy(&set));

		unique_vertices.size++;
		array_set(&unique_vertices,
			unique_vertices.size - 1, vc);

		if (vc->x == 0.0 || vc->y == 0.0 ||
			vc->x == 1.0 || vc->y == 1.0) {
			unique_boundary_vertices++;
		} else {
			unique_interior_vertices++;
		}
	}

	set_destroy(&set);
	TRY_OR_ELSE(array_resize(&unique_vertices, unique_vertices.size),
		array_destroy(&unique_vertices));

	array_destroy(&graph->VC);
	graph->VC = unique_vertices;

	if (unique_boundary_vertices <
		context->min_boundary_vertices) {
		return OK;
	}
	if (unique_interior_vertices <
		context->min_interior_vertices) {
		return OK;
	}

	return fold_file_generate_lff_step4(file, context);
}

static inline
Error fold_file_generate_lff_step2(FoldFile* file,
	struct GenerationContext* context)
{
	FoldFrame* key_frame = fold_file_get_key_frame(file);
	FoldGraph* graph = &key_frame->graph;

	RNG* rng = context->graph_rng;
	usize n1 = random_usize_in_range(rng,
		context->min_boundary_vertices,
		context->max_boundary_vertices);
	usize n2 = random_usize_in_range(rng,
		context->min_interior_vertices,
		context->max_interior_vertices);
	real offset = context->boundary_offset;

	usize old_size = graph->VC.size;
	TRY_ADD(old_size, n1); TRY_ADD(old_size + n1, n2);
	TRY(array_resize(&graph->VC, old_size + n1 + n2));

	FOR_EACH_IN_RANGE(index, old_size, old_size + n1) {
		real t = random_real_in_range(rng, 0.0, 4.0);
		u32 side = MIN(U32(t), 3);
		t -= F32(side);

		Vector2 v;
		v.x = (side == 0) ? t
			: (side == 1) ? 1.0
			: (side == 2) ? t
			: 0.0;

		v.y = (side == 0) ? 0.0
			: (side == 1) ? t
			: (side == 2) ? 1.0
			: t;

		array_set(&graph->VC, index, &v);
	}

	FOR_EACH_IN_RANGE(index, old_size + n1, old_size + n1 + n2) {
		Vector2 v;
		v.x = random_real_in_range(rng, offset, 1.0 - offset);
		v.y = random_real_in_range(rng, offset, 1.0 - offset);
		array_set(&graph->VC, index, &v);
	}

	return fold_file_generate_lff_step3(file, context);
}

static inline
Error fold_file_generate_lff_step1(FoldFile* file,
	struct GenerationContext* context)
{
	FoldFrame* key_frame = fold_file_get_key_frame(file);
	FoldGraph* graph = &key_frame->graph;

	TRY(array_resize(&graph->VC, 4));
	ARRAY_SET(&graph->VC, 0, Vector2, { .x = 0.0, .y = 0.0 });
	ARRAY_SET(&graph->VC, 1, Vector2, { .x = 1.0, .y = 0.0 });
	ARRAY_SET(&graph->VC, 2, Vector2, { .x = 1.0, .y = 1.0 });
	ARRAY_SET(&graph->VC, 3, Vector2, { .x = 0.0, .y = 1.0 });

	return fold_file_generate_lff_step2(file, context);
}

#undef REAL
#define REAL(x) ((real)(x))
Error fold_file_generate_lff(FoldFile* file,
	const struct FoldFileGenerateLFFParameters* parameters)
{
	TRY(fold_file_recreate(file));
	FoldFrame* key_frame = fold_file_get_key_frame(file);

	FoldGraph* graph = &key_frame->graph;
	graph->VC.element_size = sizeof(Vector2);

	RNG rng;
	struct GenerationContext context;
	context.parameters = *parameters;
	context.graph_rng = NULL;
	context.rng = &rng;

	context.min_boundary_vertices =
		CLAMP(context.min_boundary_vertices, 4, USIZE_MAX) - 4;

	context.max_boundary_vertices =
		CLAMP(context.max_boundary_vertices, 4, USIZE_MAX) - 4;

	context.max_boundary_vertices =
		MAX(context.min_boundary_vertices, context.max_boundary_vertices);

	context.max_interior_vertices =
		MAX(context.min_interior_vertices, context.max_interior_vertices);

	context.boundary_offset = CLAMP(context.boundary_offset, 0.0, 0.5);
	context.cell_size = CLAMP(context.cell_size, 1.0 / 1024.0, 0.25);

	context.kawasaki_error = REAL_RADIANS(context.kawasaki_error);
	if (context.kawasaki_error < VECTOR2_EPSILON) {
		context.kawasaki_error = REAL_INFINITY;
	}

	if (context.max_frames != 0) {
		context.min_frames = MIN(
			context.min_frames,
			context.max_frames);
	}

	random_set_seed(context.graph_rng, context.graph_seed);
	random_set_seed(context.rng, context.seed);

	TRY_ADD(context.max_boundary_vertices, 1);
	TRY_MULTIPLY(context.max_interior_vertices, 2);
	TRY_ADD(context.max_interior_vertices * 2,
		context.max_boundary_vertices + 1);

	long double maekawa_edges = (long double)
		(context.max_interior_vertices * 2 +
			context.max_boundary_vertices + 1);

	long double maekawa_variants = POW(3.0L, maekawa_edges);
	if (context.max_frames == 0 && maekawa_variants >= 1e6) {
		fprintf(stderr, ANSI_COLOR_BOLD
			ANSI_COLOR_YELLOW "WARNING" ANSI_COLOR_RESET ": "
			ANSI_COLOR_YELLOW "risking running out of memory"
			ANSI_COLOR_RESET "\n");
	}

	context.success = false;
	while NOT(context.success) {
		TRY(fold_file_generate_lff_step1(file, &context));
	}

	return OK;
}