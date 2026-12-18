#include "svg.h"

#include "fold/graph/attributes.h"
#include "fold/graph/properties.h"
#include "fold/graph/coordinates.h"

#include "definitions/constants.h"
#include "definitions/random.h"
#include "definitions/math.h"

#include <stdlib.h>
#include <stdio.h>

#define _F "%g"
#define _FF float

#define SVG_DEPTH_STEP \
	SWITCH_BASED_ON_REAL_TYPE \
		(1e-5f, 1e-9, 1e-11L)

#define SVG_FONT "sans-serif"
#define SVG_COLOR_WHITE "#ffffff"
#define SVG_COLOR_BLACK "#000000"

#define SVG_XMLNS "http://www.w3.org/2000/svg"

struct SVGPrintingContext {
	const struct FoldFileFrameToSVGParameters* parameters;
	const FoldGraph* graph;
	const Array* VC;

	real scale, svg_scale;
	Vector2 min, size, svg_size;

	real circle_radius;
	real circle_stroke_radius;
	real circle_shrink_factor;

	real dash_size;
	real circle2_radius;
	real circle2_stroke_radius;
	real circle2_edge_offset_factor;
	real circle2_edge_offset_diagonal_factor;
	FoldGraphEdgeAssignment edge_assignment;
	char* edge_color; f32 edge_width;

	f32 __width;
	real circle3_radius;
	real circle3_stroke_radius;

	FILE* output_file;
	usize index;
};

struct SVGEdge {
	FoldGraphEdgeAssignment assignment;
	char* color; f32 width; isize order;
};

static inline
int _sort_svg_edges_ascending(const void* a, const void* b) {
	const struct SVGEdge* A = a;
	const struct SVGEdge* B = b;
	if (A->order < B->order) return -1;
	if (A->order > B->order) return 1;
	return 0;
}

struct SVGZPrimitive {
	usize index; real z;
	isize priority;
};

static inline
int _sort_svg_zprimitives_ascending(const void* a, const void* b) {
	const struct SVGZPrimitive* A = a;
	const struct SVGZPrimitive* B = b;
	if (A->z < B->z) return -1;
	if (A->z > B->z) return 1;
	if (A->priority < B->priority) return -1;
	if (A->priority > B->priority) return 1;
	return 0;
}

static inline
void _print_svg_header(const struct SVGPrintingContext* context) {
	FILE* output_file = context->output_file;

	Vector2 min = context->min;
	Vector2 size = context->size;
	Vector2 svg_size = context->svg_size;

	fprintf(output_file,
		"<?xml "
		"version=\"1.0\" "
		"encoding=\"utf-8\"?"
		">\n");

	fprintf(output_file,
		"<svg "
		"xmlns=\""SVG_XMLNS"\" "
		"viewBox=\""_F" "_F" "_F" "_F"\" "
		"width=\""_F"\" "
		"height=\""_F"\" "
		"fill=\"none\""
		">\n",
			(_FF)min.x, (_FF)min.y,
			(_FF)size.x, (_FF)size.y,
			(_FF)svg_size.x,
			(_FF)svg_size.y);
}

static inline
void _print_svg_vertex(const struct SVGPrintingContext* context) {
	const struct FoldFileFrameToSVGParameters* parameters =
		context->parameters;

	FILE* output_file = context->output_file;
	const FoldGraph* graph = context->graph;
	const Array* VC = context->VC;
	usize vi = context->index;

	real scale = context->scale;
	real circle_radius = context->circle_radius;
	real circle_stroke_radius = context->circle_stroke_radius;
	real circle_shrink_factor = context->circle_shrink_factor;

	real x = 0.0, y = 0.0;
	if (fold_graph_is_2D(graph)) {
		Vector2* vc = array_get(VC, vi);
		x = vc->x * scale; y = vc->y * scale;
	} else if (fold_graph_is_3D(graph)) {
		Vector3* vc = array_get(VC, vi);
		x = vc->x * scale; y = vc->y * scale;
	}

	Color vpc = color_white();
	if NOT(parameters->disable_vertices_color) {
		if (graph->VP.size != 0) {
			usize* vpi = array_get(&graph->VP, vi);
			vpc = *(Color*)array_get(&graph->PC, *vpi);
		}
	}

	Color ivpc = color_invert(vpc);
	bool has_alpha = BOOL(vpc.a != 1.0);

	char VPC[COLOR_HTML_RGBA_SIZE];
	color_to_html(vpc, VPC, has_alpha);

	char IVPC[COLOR_HTML_RGBA_SIZE];
	color_to_html(ivpc, IVPC, has_alpha);

	if (parameters->enable_vertices_index) {
		fprintf(output_file, "<g>\n");
	}

	fprintf(output_file,
		"<circle "
		"cx=\""_F"\" cy=\""_F"\" "
		"r=\""_F"\" "
		"stroke=\"%s\" "
		"stroke-width=\""_F"\" "
		"fill=\"%s\" "
		"/>\n",
			(_FF)x, (_FF)y,
			(_FF)circle_radius,
			IVPC,
			(_FF)(circle_stroke_radius),
			VPC);

	if (parameters->enable_vertices_index) {
		fprintf(output_file,
			"<text "
			"x=\""_F"\" y=\""_F"\" "
			"font-size=\""_F"\" "
			"font-family=\"%s\" "
			"font-weight=\"bold\" "
			"fill=\"%s\" "
			"text-anchor=\"middle\" "
			"dominant-baseline=\"central\""
			">%zu</text>\n",
				(_FF)x, (_FF)y,
				(_FF)((vi < 100) ? circle_radius
					: (circle_radius * circle_shrink_factor)
						/ F64(1 + U8(LOG10(F64(vi))))),
				SVG_FONT,
				IVPC,
				vi);

		fprintf(output_file, "</g>\n");
	}
}

static inline
void _print_svg_edge(const struct SVGPrintingContext* context) {
	const struct FoldFileFrameToSVGParameters* parameters =
		context->parameters;

	FILE* output_file = context->output_file;
	const FoldGraph* graph = context->graph;
	const Array* VC = context->VC;
	usize ei = context->index;

	real scale = context->scale;
	real svg_scale = context->svg_scale;

	real dash_size = context->dash_size;
	real circle2_radius = context->circle_radius;
	real circle2_stroke_radius = context->circle_stroke_radius;
	real circle_shrink_factor = context->circle_shrink_factor;

	real circle2_edge_offset_factor =
		context->circle2_edge_offset_factor;
	real circle2_edge_offset_diagonal_factor =
		context->circle2_edge_offset_diagonal_factor;

	FoldGraphEdge* ev = array_get(&graph->EV, ei);
	FoldGraphEdgeAssignment assignment = context->edge_assignment;
	char* color = context->edge_color;
	f32 width = context->edge_width;

	real x1 = 0.0, y1 = 0.0;
	real x2 = 0.0, y2 = 0.0;
	if (fold_graph_is_2D(graph)) {
		Vector2* A = array_get(VC, ev->a);
		Vector2* B = array_get(VC, ev->b);
		x1 = A->x * scale; y1 = A->y * scale;
		x2 = B->x * scale; y2 = B->y * scale;
	} else if (fold_graph_is_3D(graph)) {
		Vector3* A = array_get(VC, ev->a);
		Vector3* B = array_get(VC, ev->b);
		x1 = A->x * scale; y1 = A->y * scale;
		x2 = B->x * scale; y2 = B->y * scale;
	}

	Vector2 v1 = vector2_from_components(x1, y1);
	Vector2 v2 = vector2_from_components(x2, y2);
	Vector2 v12 = vector2_subtract(v2, v1);

	real angle = REAL_DEGREES(ATAN2(v12.y, v12.x));
	angle = (angle > 90.0) ? (angle - 180.0)
		: (angle < -90.0) ? (angle + 180.0)
		: angle;

	Vector2 n12 = vector2_orthogonal(v12);
	n12 = vector2_normalize(n12);

	real d = MAX((ABS(n12.x) + ABS(n12.y)) - 1.0, 0.0);
	d = 1.0 + d * (circle2_edge_offset_diagonal_factor
		/ (REAL_SQRT2 - 1.0));

	real opacity = 1.0;
	real fold_angle = 0.0;
	if (graph->EFA.size != 0 &&
		(assignment == FOLD_GRAPH_EDGE_ASSIGNMENT_MOUNTAIN ||
		assignment == FOLD_GRAPH_EDGE_ASSIGNMENT_VALLEY)) {
			real* efa = array_get(&graph->EFA, ei);
			opacity = (ABS(*efa) / 180.0);
			fold_angle = *efa;
	}

	if (parameters->enable_edges_index ||
		parameters->enable_edges_length) {
		fprintf(output_file, "<g>\n");
	}

	fprintf(output_file,
		"<line "
		"x1=\""_F"\" y1=\""_F"\" "
		"x2=\""_F"\" y2=\""_F"\" "
		"stroke=\"%s\" "
		"stroke-width=\""_F"\" "
		"stroke-opacity=\""_F"\" "
		"stroke-linecap=\"round\"",
			(_FF)x1, (_FF)y1,
			(_FF)x2, (_FF)y2,
			color,
			(_FF)(width / svg_scale),
			(_FF)opacity);

	if (parameters->enable_stroke_dash) {
		switch (assignment) {
			case FOLD_GRAPH_EDGE_ASSIGNMENT_BOUNDARY:
			case FOLD_GRAPH_EDGE_ASSIGNMENT_FLAT:
				fprintf(output_file,
					" stroke-dasharray=\"none\"");
				break;
			case FOLD_GRAPH_EDGE_ASSIGNMENT_MOUNTAIN:
				fprintf(output_file,
					" stroke-dasharray=\""_F","_F","_F","_F"\"",
						(_FF)(dash_size * 3.0),
						(_FF)(dash_size * 0.9),
						(_FF)(dash_size * 0.2),
						(_FF)(dash_size * 0.9));
				break;
			case FOLD_GRAPH_EDGE_ASSIGNMENT_VALLEY:
				fprintf(output_file,
					" stroke-dasharray=\""_F","_F"\"",
						(_FF)(dash_size * 3.0),
						(_FF)(dash_size * 2.0));
				break;
			case FOLD_GRAPH_EDGE_ASSIGNMENT_CUT:
				fprintf(output_file,
					" stroke-dasharray=\""_F","_F"\"",
						(_FF)(dash_size * 0.0),
						(_FF)(dash_size * 1.0));
				break;
			case FOLD_GRAPH_EDGE_ASSIGNMENT_JOIN:
				fprintf(output_file,
					" stroke-dasharray=\""_F","_F"\"",
						(_FF)(dash_size * 0.0),
						(_FF)(dash_size * 2.5));
				break;
			case FOLD_GRAPH_EDGE_ASSIGNMENT_UNKNOWN:
			default:
				fprintf(output_file,
					" stroke-dasharray=\""_F","_F"\"",
						(_FF)(dash_size * 1.0),
						(_FF)(dash_size * 1.0));
				break;
		}
	}
	fprintf(output_file, "/>\n");

	if (parameters->enable_edges_index) {
		fprintf(output_file, "<g>\n");

		Vector2 o12 = vector2_add(
			vector2_add(v1, vector2_scale(v12, 0.5)),
			vector2_scale(n12, d * circle2_radius *
				circle2_edge_offset_factor));

		fprintf(output_file,
			"<rect "
			"x=\""_F"\" y=\""_F"\" "
			"width=\""_F"\" height=\""_F"\" "
			"fill=\"%s\" "
			"stroke=\"%s\" "
			"stroke-width=\""_F"\""
			"/>\n",
				(_FF)(o12.x - circle2_radius),
				(_FF)(o12.y - circle2_radius),
				(_FF)(2.0 * circle2_radius),
				(_FF)(2.0 * circle2_radius),
					SVG_COLOR_WHITE, SVG_COLOR_BLACK,
					(_FF)(circle2_stroke_radius));

		fprintf(output_file,
			"<text "
			"x=\""_F"\" y=\""_F"\" "
			"font-size=\""_F"\" "
			"font-family=\"%s\" "
			"font-weight=\"bold\" "
			"fill=\"%s\" "
			"text-anchor=\"middle\" "
			"dominant-baseline=\"central\""
			">%zu</text>\n",
				(_FF)o12.x, (_FF)o12.y,
				(_FF)((ei < 100) ? circle2_radius
					: (circle2_radius * circle_shrink_factor)
						/ F64(1 + U8(LOG10(F64(ei))))),
				SVG_FONT,
				SVG_COLOR_BLACK,
				ei);

		fprintf(output_file, "</g>\n");
	}

	if (parameters->enable_edges_fold_angle) {
		if (fold_angle != 0.0) {
			real _sign = (parameters->enable_edges_index
				&& (NOT(parameters->enable_edges_length)
				|| graph->EL.size == 0))
					? -1.0 : 1.0;

			Vector2 o12 = vector2_add(
				vector2_add(v1, vector2_scale(v12, 0.5)),
				vector2_scale(n12, _sign * circle2_radius *
					circle2_edge_offset_factor));

			fprintf(output_file,
				"<text "
				"x=\""_F"\" y=\""_F"\" "
				"font-size=\""_F"\" "
				"font-family=\"%s\" "
				"font-weight=\"bold\" "
				"fill=\"%s\" "
				"stroke=\"%s\" "
				"stroke-width=\""_F"\" "
				"stroke-linejoin=\"round\" "
				"paint-order=\"stroke\" "
				"text-anchor=\"middle\" "
				"dominant-baseline=\"central\" "
				"transform=\"rotate("_F" "_F" "_F")\""
				">"_F"</text>\n",
					(_FF)o12.x, (_FF)o12.y,
					(_FF)circle2_radius,
					SVG_FONT,
					SVG_COLOR_BLACK,
					SVG_COLOR_WHITE,
					(_FF)circle2_stroke_radius,
					(_FF)angle, (_FF)o12.x, (_FF)o12.y,
					(_FF)fold_angle);
		}
	}

	if (parameters->enable_edges_length) {
		if (graph->EL.size != 0) {
			real* el = array_get(&graph->EL, ei);

			Vector2 o21 = vector2_subtract(
				vector2_add(v1, vector2_scale(v12, 0.5)),
				vector2_scale(n12, circle2_radius *
					circle2_edge_offset_factor));

			fprintf(output_file,
				"<text "
				"x=\""_F"\" y=\""_F"\" "
				"font-size=\""_F"\" "
				"font-family=\"%s\" "
				"font-weight=\"bold\" "
				"fill=\"%s\" "
				"stroke=\"%s\" "
				"stroke-width=\""_F"\" "
				"stroke-linejoin=\"round\" "
				"paint-order=\"stroke\" "
				"text-anchor=\"middle\" "
				"dominant-baseline=\"central\" "
				"transform=\"rotate("_F" "_F" "_F")\""
				">"_F"</text>\n",
					(_FF)o21.x, (_FF)o21.y,
					(_FF)circle2_radius,
					SVG_FONT,
					SVG_COLOR_WHITE,
					SVG_COLOR_BLACK,
					(_FF)circle2_stroke_radius,
					(_FF)angle, (_FF)o21.x, (_FF)o21.y,
					(_FF)*el);
		}
	}

	if (parameters->enable_edges_index ||
		parameters->enable_edges_length) {
		fprintf(output_file, "</g>\n");
	}
}

static inline
void _print_svg_face(const struct SVGPrintingContext* context) {
	const struct FoldFileFrameToSVGParameters* parameters =
		context->parameters;

	FILE* output_file = context->output_file;
	const FoldGraph* graph = context->graph;
	const Array* VC = context->VC;
	usize fi = context->index;

	real scale = context->scale;
	real svg_scale = context->svg_scale;

	f32 __width = context->__width;
	real circle3_radius = context->circle_radius;
	real circle3_stroke_radius = context->circle_stroke_radius;
	real circle_shrink_factor = context->circle_shrink_factor;

	Array2Iterator fv = { .index = fi };
	fv.start = array2_start_offset_at(&graph->FV, fi);
	fv.end = array2_end_offset_at(&graph->FV, fi);
	fv.size = array2_size_at(&graph->FV, fi);

	if (parameters->enable_faces_index ||
		parameters->enable_faces_material) {
		fprintf(output_file, "<g>\n");
	}

	fprintf(output_file,
		"<polygon points=\"");

	real cx = 0.0, cy = 0.0;
	ARRAY_FOR_EACH_IN_RANGE(&graph->FV.data,
		i, usize*, fvi, fv.start, fv.end)
	{
		real x = 0.0, y = 0.0;
		if (fold_graph_is_2D(graph)) {
			Vector2* p = array_get(VC, *fvi);
			x = p->x * scale; y = p->y * scale;
		} else if (fold_graph_is_3D(graph)) {
			Vector3* p = array_get(VC, *fvi);
			x = p->x * scale; y = p->y * scale;
		}

		cx += x; cy += y;
		fprintf(output_file, ""_F","_F"%s",
			(_FF)x, (_FF)y, (i != (fv.end - 1))
				? " " : "");
	}
	cx /= fv.size; cy /= fv.size;
	fprintf(output_file, "\" ");

	char material[COLOR_HTML_RGBA_SIZE];
	color_to_html(parameters->faces_default_color, material,
		BOOL(parameters->faces_default_color.a != 1.0));

	if (parameters->enable_faces_material) {
		if (graph->FM.size != 0) {
			usize* fmi = array_get(&graph->FM, fv.index);
			char* fmn = array_get(&graph->MN, *fmi);
			if (color_is_valid_html(fmn)) {
				Color color = color_from_html(fmn);
				color_to_html(color, material,
					BOOL(color.a != 1.0));
			}
		}
	}

	fprintf(output_file,
		"fill=\"%s\" "
		"stroke=\"none\" "
		"stroke-width=\""_F"\""
		"/>\n",
			material,
			(_FF)(__width / svg_scale));

	if (parameters->enable_faces_index) {
		fprintf(output_file, "<g>\n");

		fprintf(output_file,
			"<polygon points=\""
			_F","_F","_F","_F","_F","_F"\" "
			"fill=\"%s\" "
			"stroke=\"%s\" "
			"stroke-width=\""_F"\""
			"/>\n",
				(_FF)cx,
				(_FF)(cy - 2.0 * circle3_radius),
				(_FF)(cx - circle3_radius * REAL_SQRT3),
				(_FF)(cy + circle3_radius),
				(_FF)(cx + circle3_radius * REAL_SQRT3),
				(_FF)(cy + circle3_radius),
					SVG_COLOR_WHITE, SVG_COLOR_BLACK,
					(_FF)(circle3_stroke_radius));

		fprintf(output_file,
			"<text "
			"x=\""_F"\" y=\""_F"\" "
			"font-size=\""_F"\" "
			"font-family=\"%s\" "
			"font-weight=\"bold\" "
			"fill=\"%s\" "
			"text-anchor=\"middle\" "
			"dominant-baseline=\"central\""
			">%zu</text>\n",
				(_FF)cx, (_FF)cy,
				(_FF)((fv.index < 100) ? circle3_radius
					: (circle3_radius * circle_shrink_factor)
						/ F64(1 + U8(LOG10(F64(fv.index))))),
				SVG_FONT,
				SVG_COLOR_BLACK,
				fv.index);

		fprintf(output_file, "</g>\n");
	}

	if (parameters->enable_faces_index ||
		parameters->enable_faces_material) {
		fprintf(output_file, "</g>\n");
	}
}

/* ========================================================================= */
/* FOLD Graph                                                                */
/* ========================================================================= */

static inline real __snap(real value) {
	return value - REMAINDER(value, SVG_DEPTH_STEP);
}

static inline
FoldGraphEdgeAssignment __get_ea(const FoldGraph* graph, usize ei) {
	FoldGraphEdgeAssignment ea = (graph->EA.size != 0) ?
		*(FoldGraphEdgeAssignment*)array_get(&graph->EA, ei)
		: FOLD_GRAPH_EDGE_ASSIGNMENT_UNKNOWN;

	return FOLD_GRAPH_EDGE_ASSIGNMENT_ANY(ea)
		? ea : FOLD_GRAPH_EDGE_ASSIGNMENT_UNKNOWN;
}

static inline
int __get_ea0(const FoldGraph* graph, usize ei) {
	int i = 4;
	switch (__get_ea(graph, ei)) {
		case FOLD_GRAPH_EDGE_ASSIGNMENT_BOUNDARY: i = 0; break;
		case FOLD_GRAPH_EDGE_ASSIGNMENT_MOUNTAIN: i = 1; break;
		case FOLD_GRAPH_EDGE_ASSIGNMENT_VALLEY: i = 2; break;
		case FOLD_GRAPH_EDGE_ASSIGNMENT_FLAT: i = 3; break;
		case FOLD_GRAPH_EDGE_ASSIGNMENT_UNKNOWN: i = 4; break;
		case FOLD_GRAPH_EDGE_ASSIGNMENT_CUT: i = 5; break;
		case FOLD_GRAPH_EDGE_ASSIGNMENT_JOIN: i = 6; break;
	}
	return i;
}

static inline
Error fold_graph_to_svg(FoldGraph* graph, void* SVG,
	const struct FoldFileFrameToSVGParameters* parameters)
{
	struct SVGPrintingContext context;
	context.parameters = parameters;
	context.output_file = SVG;
	context.graph = graph;

	char B_color[COLOR_HTML_RGBA_SIZE];
	char M_color[COLOR_HTML_RGBA_SIZE];
	char V_color[COLOR_HTML_RGBA_SIZE];
	char F_color[COLOR_HTML_RGBA_SIZE];
	char U_color[COLOR_HTML_RGBA_SIZE];
	char C_color[COLOR_HTML_RGBA_SIZE];
	char J_color[COLOR_HTML_RGBA_SIZE];

	color_to_html(parameters->B_color, B_color,
		BOOL(parameters->B_color.a != 1.0));
	color_to_html(parameters->M_color, M_color,
		BOOL(parameters->M_color.a != 1.0));
	color_to_html(parameters->V_color, V_color,
		BOOL(parameters->V_color.a != 1.0));
	color_to_html(parameters->F_color, F_color,
		BOOL(parameters->F_color.a != 1.0));
	color_to_html(parameters->U_color, U_color,
		BOOL(parameters->U_color.a != 1.0));
	color_to_html(parameters->C_color, C_color,
		BOOL(parameters->C_color.a != 1.0));
	color_to_html(parameters->J_color, J_color,
		BOOL(parameters->J_color.a != 1.0));

	context.__width = MAX(parameters->stroke_width * 0.5, 0.0);
	f32 B_width = MAX(parameters->stroke_width * parameters->B_scale, 0.0);
	f32 M_width = MAX(parameters->stroke_width * parameters->M_scale, 0.0);
	f32 V_width = MAX(parameters->stroke_width * parameters->V_scale, 0.0);
	f32 F_width = MAX(parameters->stroke_width * parameters->F_scale, 0.0);
	f32 U_width = MAX(parameters->stroke_width * parameters->U_scale, 0.0);
	f32 C_width = MAX(parameters->stroke_width * parameters->C_scale, 0.0);
	f32 J_width = MAX(parameters->stroke_width * parameters->J_scale, 0.0);

	RNG rng;
	random_set_seed(&rng, parameters->abstract_seed);
	struct SVGEdge svg_edges0[FOLD_GRAPH_EDGE_ASSIGNMENTS_COUNT];
	struct SVGEdge svg_edges[FOLD_GRAPH_EDGE_ASSIGNMENTS_COUNT];

	svg_edges[0].assignment = FOLD_GRAPH_EDGE_ASSIGNMENT_BOUNDARY;
	svg_edges[0].color = B_color; svg_edges[0].width = B_width;
	svg_edges[0].order = parameters->B_order;

	svg_edges[1].assignment = FOLD_GRAPH_EDGE_ASSIGNMENT_MOUNTAIN;
	svg_edges[1].color = M_color; svg_edges[1].width = M_width;
	svg_edges[1].order = parameters->M_order;

	svg_edges[2].assignment = FOLD_GRAPH_EDGE_ASSIGNMENT_VALLEY;
	svg_edges[2].color = V_color; svg_edges[2].width = V_width;
	svg_edges[2].order = parameters->V_order;

	svg_edges[3].assignment = FOLD_GRAPH_EDGE_ASSIGNMENT_FLAT;
	svg_edges[3].color = F_color; svg_edges[3].width = F_width;
	svg_edges[3].order = parameters->F_order;

	svg_edges[4].assignment = FOLD_GRAPH_EDGE_ASSIGNMENT_UNKNOWN;
	svg_edges[4].color = U_color; svg_edges[4].width = U_width;
	svg_edges[4].order = parameters->U_order;

	svg_edges[5].assignment = FOLD_GRAPH_EDGE_ASSIGNMENT_CUT;
	svg_edges[5].color = C_color; svg_edges[5].width = C_width;
	svg_edges[5].order = parameters->C_order;

	svg_edges[6].assignment = FOLD_GRAPH_EDGE_ASSIGNMENT_JOIN;
	svg_edges[6].color = J_color; svg_edges[6].width = J_width;
	svg_edges[6].order = parameters->J_order;

	memcpy(svg_edges0,
		svg_edges, sizeof(svg_edges));

	qsort(svg_edges,
		BUFFER_SIZE(svg_edges), sizeof(svg_edges[0]),
			_sort_svg_edges_ascending);

	f32 svg_min_size = MAX(parameters->image_min_size, 0.0);
	f32 svg_grow_size = MAX(parameters->image_grow_size, 0.0);
	f32 svg_content_size = MAX(svg_min_size - svg_grow_size, 0.0);

	Array VC = {0};
	array_view(&VC, &graph->VC);
	if (fold_graph_is_abstract(graph)) {
		if (parameters->abstract_seed != 0) {
			array_recreate(&VC);
			TRY_OR_ELSE(array_resize(&VC,
				fold_graph_get_abstract_size(graph)),
					array_destroy(&VC));

			if (fold_graph_is_2D(graph)) {
				FOR_EACH(index, VC.size) {
					ARRAY_SET(&VC, index, Vector2, {
						.x = random_real_in_range(&rng, 0.0, 1.0),
						.y = random_real_in_range(&rng, 0.0, 1.0)
					});
				}
			} else if (fold_graph_is_3D(graph)) {
				FOR_EACH(index, VC.size) {
					ARRAY_SET(&VC, index, Vector3, {
						.x = random_real_in_range(&rng, 0.0, 1.0),
						.y = random_real_in_range(&rng, 0.0, 1.0),
						.z = random_real_in_range(&rng, 0.0, 1.0)
					});
				}
			}
		}
	}

	FoldGraph abstract_graph;
	fold_graph_create(&abstract_graph);
	abstract_graph.VC = VC;
	context.VC = &VC;

	context.scale = parameters->scale;
	AABB2 aabb2 = fold_graph_get_aabb2(&abstract_graph);
	aabb2.min = vector2_scale(aabb2.min, context.scale);
	aabb2.max = vector2_scale(aabb2.max, context.scale);
	aabb2 = aabb2_abs(aabb2);

	real min_size =
		aabb2_axis_size(aabb2,
			aabb2_shortest_axis_index(aabb2));

	context.svg_scale = MAX((min_size > REAL_EPSILON)
		? (svg_content_size / min_size)
		: 1.0, REAL_EPSILON);

	context.min = aabb2.min;
	context.min.x -= (svg_grow_size / context.svg_scale) * 0.5;
	context.min.y -= (svg_grow_size / context.svg_scale) * 0.5;

	context.size = aabb2_size(aabb2);
	context.size.x += svg_grow_size / context.svg_scale;
	context.size.y += svg_grow_size / context.svg_scale;

	context.dash_size = vector2_max_axis(aabb2_size(aabb2)) / 100.0;
	context.dash_size /= MAX(parameters->stroke_dash_scale, REAL_EPSILON);

	context.circle_shrink_factor = 2.5;
	context.circle_radius = (8.0 * parameters->vertices_scale)
		* ((parameters->stroke_width * 0.5) / context.svg_scale);

	context.circle2_edge_offset_factor = 1.5;
	context.circle2_edge_offset_diagonal_factor = 1.5 / 6.0;
	context.circle2_radius = (8.0 * parameters->edges_annotations_scale)
		* ((parameters->stroke_width * 0.5) / context.svg_scale);

	context.circle3_radius = (8.0 * parameters->faces_annotations_scale)
		* ((parameters->stroke_width * 0.5) / context.svg_scale);

	context.circle_stroke_radius = context.circle_radius * 0.1;
	context.circle2_stroke_radius = context.circle2_radius * 0.1;
	context.circle3_stroke_radius = context.circle3_radius * 0.1;

	context.svg_size = vector2_scale(context.size, context.svg_scale);
	context.svg_size.x = MAX(ROUND(context.svg_size.x), 1.0);
	context.svg_size.y = MAX(ROUND(context.svg_size.y), 1.0);

	_print_svg_header(&context);
	if (fold_graph_is_abstract(graph)) {
		if (parameters->abstract_seed == 0) {
			goto svg_finish;
		}
	}

	if (fold_graph_is_2D(graph)) {
		if NOT(parameters->disable_faces) {
			fprintf(context.output_file,
				"<g id=\"faces\">\n");

			FOR_EACH(fi, graph->FV.size) {
				context.index = fi;
				_print_svg_face(&context);
			}

			fprintf(context.output_file, "</g>\n");
		}

		if NOT(parameters->disable_edges) {
			fprintf(context.output_file,
				"<g id=\"edges\">\n");

			FOR_EACH(index, BUFFER_SIZE(svg_edges)) {
				context.edge_assignment = svg_edges[index].assignment;
				context.edge_color = svg_edges[index].color;
				context.edge_width = svg_edges[index].width;
				if (context.edge_width <= 0.0) continue;

				FOR_EACH(ei, graph->EV.size) {
					FoldGraphEdgeAssignment ea = __get_ea(graph, ei);
					if (ea != context.edge_assignment) continue;

					context.index = ei;
					_print_svg_edge(&context);
				}
			}

			fprintf(context.output_file, "</g>\n");
		}

		if (parameters->enable_vertices) {
			fprintf(context.output_file,
				"<g id=\"vertices\">\n");

			FOR_EACH(vi, graph->VC.size) {
				context.index = vi;
				_print_svg_vertex(&context);
			}

			fprintf(context.output_file, "</g>\n");
		}
	} else if (fold_graph_is_3D(graph)) {
		ARRAY_CREATE(svg_zvertices, struct SVGZPrimitive);
		ARRAY_CREATE(svg_zedges, struct SVGZPrimitive);
		ARRAY_CREATE(svg_zfaces, struct SVGZPrimitive);

		if (parameters->enable_vertices) {
			TRY_OR_ELSE(
				array_resize(&svg_zvertices, graph->VC.size),
					fold_graph_destroy(&abstract_graph);
					array_destroy(&svg_zvertices);
					array_destroy(&svg_zedges);
					array_destroy(&svg_zfaces));

			FOR_EACH(index, graph->VC.size) {
				Vector3* vc = array_get(&VC, index);

				struct SVGZPrimitive primitive;
				primitive.z = __snap(vc->z);

				primitive.priority = 0;
				primitive.index = index;
				array_set(&svg_zvertices, index, &primitive);
			}
		}

		if NOT(parameters->disable_edges) {
			TRY_OR_ELSE(
				array_resize(&svg_zedges, graph->EV.size),
					fold_graph_destroy(&abstract_graph);
					array_destroy(&svg_zvertices);
					array_destroy(&svg_zedges);
					array_destroy(&svg_zfaces));

			FOR_EACH(index, graph->EV.size) {
				FoldGraphEdge* ev = array_get(&graph->EV, index);
				Vector3* A = array_get(&VC, ev->a);
				Vector3* B = array_get(&VC, ev->b);

				struct SVGZPrimitive primitive;
				primitive.z = __snap((A->z + B->z) * 0.5);

				int i = __get_ea0(graph, index);
				primitive.priority = svg_edges0[i].order;

				primitive.index = index;
				array_set(&svg_zedges, index, &primitive);
			}
		}

		if NOT(parameters->disable_faces) {
			TRY_OR_ELSE(
				array_resize(&svg_zfaces, graph->FV.size),
					fold_graph_destroy(&abstract_graph);
					array_destroy(&svg_zvertices);
					array_destroy(&svg_zedges);
					array_destroy(&svg_zfaces));

			ARRAY2_ITERATE(&graph->FV, fv) {
				real cz = 0.0;
				ARRAY_FOR_EACH_IN_RANGE(&graph->FV.data,
					i, usize*, fvi, fv.start, fv.end)
				{
					Vector3* p = array_get(&VC, *fvi);
					cz += p->z;
				}

				struct SVGZPrimitive primitive;
				primitive.z = __snap(cz / fv.size);

				primitive.priority = 0;
				primitive.index = fv.index;
				array_set(&svg_zfaces, fv.index, &primitive);
			}
		}

		array_sort(&svg_zvertices, _sort_svg_zprimitives_ascending);
		array_sort(&svg_zedges, _sort_svg_zprimitives_ascending);
		array_sort(&svg_zfaces, _sort_svg_zprimitives_ascending);

		usize svg_zvertex_index = 0;
		usize svg_zedge_index = 0;
		usize svg_zface_index = 0;
		while (
			svg_zvertex_index < svg_zvertices.size ||
			svg_zedge_index < svg_zedges.size ||
			svg_zface_index < svg_zfaces.size)
		{
			struct SVGZPrimitive* zvertex =
				(svg_zvertex_index < svg_zvertices.size) ?
					array_get(&svg_zvertices, svg_zvertex_index)
					: NULL;

			struct SVGZPrimitive* zedge =
				(svg_zedge_index < svg_zedges.size) ?
					array_get(&svg_zedges, svg_zedge_index)
					: NULL;

			struct SVGZPrimitive* zface =
				(svg_zface_index < svg_zfaces.size) ?
					array_get(&svg_zfaces, svg_zface_index)
					: NULL;

			if (zface != NULL &&
				(zedge == NULL || zface->z <= zedge->z) &&
				(zvertex == NULL || zface->z <= zvertex->z))
			{
				context.index = zface->index;
				_print_svg_face(&context);
				svg_zface_index++;
			} else if (zedge != NULL &&
				(zvertex == NULL || zedge->z <= zvertex->z))
			{
				int i = __get_ea0(graph, zedge->index);
				context.edge_assignment = svg_edges0[i].assignment;
				context.edge_color = svg_edges0[i].color;
				context.edge_width = svg_edges0[i].width;
				if (context.edge_width > 0.0) {
					context.index = zedge->index;
					_print_svg_edge(&context);
				}
				svg_zedge_index++;
			} else {
				context.index = zvertex->index;
				_print_svg_vertex(&context);
				svg_zvertex_index++;
			}
		}

		array_destroy(&svg_zvertices);
		array_destroy(&svg_zedges);
		array_destroy(&svg_zfaces);
	}

svg_finish:
	fprintf(context.output_file, "</svg>\n");

	fold_graph_destroy(&abstract_graph);
	return OK;
}

/* ========================================================================= */
/* FOLD Frame                                                                */
/* ========================================================================= */

static inline
Error fold_frame_to_svg(FoldFrame* frame, void* NULLABLE(SVG),
	const struct FoldFileFrameToSVGParameters* parameters)
{
	FILE* output_file = (SVG != NULL)
		? fopen((const char*)SVG, "w")
		: stdout;

	TRY_NEW_MEMORY_OR_ERROR(output_file,
		return ERROR);

	TRY_OR_ELSE(
		fold_graph_to_svg(&frame->graph, output_file, parameters),
			if (output_file != stdout) fclose(output_file));

	TRY_OR_ERROR(ferror(output_file),
		if (output_file != stdout)
			fclose(output_file);
		return ERROR);

	if (output_file == stdout) return OK;
	return IS_ERROR(fclose(output_file))
		? ERROR : OK;
}

/* ========================================================================= */
/* FOLD File                                                                 */
/* ========================================================================= */

Error fold_file_frame_to_svg(FoldFile* file, usize index, void* NULLABLE(SVG),
	const struct FoldFileFrameToSVGParameters* parameters)
{
	if NOT(index < file->frames.size) return ERROR;
	FoldFrame* frame = fold_file_frame_inherit(file, index);
	TRY(fold_frame_to_svg(frame, SVG, parameters));
	return OK;
}