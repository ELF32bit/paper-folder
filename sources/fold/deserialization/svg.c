#include "svg.h"

#define NANOSVG_IMPLEMENTATION
#include <nanosvg.h>

#include "math/vector2.h"
#include "math/bezier2.h"

#define SVG_COLOR_EPSILON 0.1

/* ========================================================================= */
/* FOLD Graph                                                                */
/* ========================================================================= */

static inline
Color _color_to_abgr(Color color) {
	return color_from_components(
		1.0, color.b, color.g, color.r);
}

static inline
Error fold_graph_from_svg(FoldGraph* graph, void* SVG,
	const struct FoldFileFrameFromSVGParameters* parameters)
{
	const NSVGimage* image = SVG;

	Color B_color = _color_to_abgr(parameters->B_color);
	Color M_color = _color_to_abgr(parameters->M_color);
	Color V_color = _color_to_abgr(parameters->V_color);
	Color F_color = _color_to_abgr(parameters->F_color);
	Color U_color = _color_to_abgr(parameters->U_color);
	Color C_color = _color_to_abgr(parameters->C_color);
	Color J_color = _color_to_abgr(parameters->J_color);

	real min_segment_length =
		CLAMP(parameters->min_segment_length, 0.0, REAL_INFINITY);

	real max_segment_height =
		CLAMP(parameters->max_segment_height, 0.0, REAL_INFINITY);

	for (NSVGshape* shape = image->shapes; shape != NULL; shape = shape->next) {
		if (shape->fill.type != NSVG_PAINT_NONE) continue;
		Color color = color_unpack(shape->stroke.color);
		real fold_angle = color.r * shape->opacity;
		color.r = 1.0;

		FoldGraphEdgeAssignment assignment =
			FOLD_GRAPH_EDGE_ASSIGNMENT_UNKNOWN;

		if (color_is_equal(color, B_color, SVG_COLOR_EPSILON)) {
			assignment = FOLD_GRAPH_EDGE_ASSIGNMENT_BOUNDARY;
		} else if (color_is_equal(color, M_color, SVG_COLOR_EPSILON)) {
			assignment = FOLD_GRAPH_EDGE_ASSIGNMENT_MOUNTAIN;
		} else if (color_is_equal(color, V_color, SVG_COLOR_EPSILON)) {
			assignment = FOLD_GRAPH_EDGE_ASSIGNMENT_VALLEY;
		} else if (color_is_equal(color, F_color, SVG_COLOR_EPSILON)) {
			assignment = FOLD_GRAPH_EDGE_ASSIGNMENT_FLAT;
		} else if (color_is_equal(color, U_color, SVG_COLOR_EPSILON)) {
			assignment = FOLD_GRAPH_EDGE_ASSIGNMENT_UNKNOWN;
		} else if (color_is_equal(color, C_color, SVG_COLOR_EPSILON)) {
			assignment = FOLD_GRAPH_EDGE_ASSIGNMENT_CUT;
		} else if (color_is_equal(color, J_color, SVG_COLOR_EPSILON)) {
			assignment = FOLD_GRAPH_EDGE_ASSIGNMENT_JOIN;
		}

		fold_angle *=
			(assignment == FOLD_GRAPH_EDGE_ASSIGNMENT_MOUNTAIN) ? -180.0
			: (assignment == FOLD_GRAPH_EDGE_ASSIGNMENT_VALLEY) ? 180.0
			: 0.0;

		for (NSVGpath* path = shape->paths; path != NULL; path = path->next) {
			for (int i = 0; i < (path->npts - 3) * 2; i += 6) {
				Bezier2 curve = bezier2_from_components(
					vector2_from_components(
						path->pts[i + 0],
						path->pts[i + 1]),
					vector2_from_components(
						path->pts[i + 2],
						path->pts[i + 3]),
					vector2_from_components(
						path->pts[i + 4],
						path->pts[i + 5]),
					vector2_from_components(
						path->pts[i + 6],
						path->pts[i + 7]));

				/* TODO:
					1: skip degenerate curves
					2: intersect bezier curves using BVH
					3: discard degenerate edges and run CDT
					4: remove holes surrounded by C creases
				*/

				Bezier2Vertices vertices =
					(parameters->tessellate_uniform)
						? bezier2_tessellate_uniform(curve,
							min_segment_length)
						: bezier2_tessellate_adaptive(curve,
							min_segment_length, max_segment_height);

				if (vertices.count <= 1) continue;
				FOR_EACH(index, vertices.count - 1) {
					Vector2 A = vertices.points[index + 0];
					Vector2 B = vertices.points[index + 1];

					FoldGraphEdge edge;
					edge.a = graph->VC.size + 0;
					edge.b = graph->VC.size + 1;
					TRY(array_append(&graph->VC, &A));
					TRY(array_append(&graph->VC, &B));
					TRY(array_append(&graph->EV, &edge));
					TRY(array_append(&graph->EA, &assignment));
					TRY(array_append(&graph->EFA, &fold_angle));
				}
			}
		}
	}

	return OK;
}

/* ========================================================================= */
/* FOLD Frame                                                                */
/* ========================================================================= */

static inline
Error fold_frame_from_svg(FoldFrame* frame, void* SVG,
	const struct FoldFileFrameFromSVGParameters* parameters)
{
	fold_frame_recreate(frame);
	frame->graph.VC.element_size = sizeof(Vector2);
	TRY(fold_graph_from_svg(&frame->graph, SVG, parameters));
	return OK;
}

/* ========================================================================= */
/* FOLD File                                                                 */
/* ========================================================================= */

Error fold_file_frame_from_svg(FoldFile* file, usize index, void* SVG,
	const struct FoldFileFrameFromSVGParameters* parameters)
{
	if NOT(index < file->frames.size) return ERROR;
	FoldFrame* frame = array_get(&file->frames, index);
	TRY(fold_frame_from_svg(frame, SVG, parameters));
	return OK;
}