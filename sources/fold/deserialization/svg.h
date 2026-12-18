#ifndef FOLD_DESERIALIZATION_SVG_H
#define FOLD_DESERIALIZATION_SVG_H

#include "fold/specification/file.h"

#include "math/color.h"

struct FoldFileFrameFromSVGParameters {
	const char* image_units;
	f32 image_dpi;

	real scale;
	Color B_color;
	Color M_color;
	Color V_color;
	Color F_color;
	Color U_color;
	Color C_color;
	Color J_color;

	real min_segment_length;
	real max_segment_height;
	bool tessellate_uniform;

	bool triangulate;
};

static inline
void fold_file_frame_from_svg_parameters_default(
	struct FoldFileFrameFromSVGParameters* parameters)
{
	parameters->image_units = "px";
	parameters->image_dpi = 96.0;
	parameters->scale = 1.0;

	parameters->B_color = /* BLACK */
		color_from_html("#000000");

	parameters->M_color = /* RED */
		color_from_html("#ff0000");

	parameters->V_color = /* BLUE */
		color_from_html("#0000ff");

	parameters->F_color = /* GRAY */
		color_from_html("#808080");

	parameters->U_color = /* YELLOW */
		color_from_html("#ffff00");

	parameters->C_color = /* GREEN */
		color_from_html("#00ff00");

	parameters->J_color = /* TRANSPARENT */
		color_from_html("#c0c0c080");

	parameters->min_segment_length = 1.0;
	parameters->max_segment_height = 0.5;
	parameters->tessellate_uniform = false;

	parameters->triangulate = true;
}

/* TODO: Need very complex, BVH2 accelerated, Bezier curve intersector */
Error fold_file_frame_from_svg(FoldFile* file, usize index, void* SVG,
	const struct FoldFileFrameFromSVGParameters* parameters);

#endif /* FOLD_DESERIALIZATION_SVG_H */
