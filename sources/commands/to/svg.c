#include "svg.h"

int command_to_svg(int argc, const char* argv[]) {
	struct CommandToSVGArgs args;
	command_to_svg_args_default(&args);

	struct ArgparseOption options[] = {
		OPTION_GROUP("Options"),

		OPTION_STRING('o', "output", &args.output,
			"path to the SVG destination"),

		OPTION_USIZE('f', "frame", &args.frame,
			"FOLD frame (default: 0)"),

		OPTION_REAL('s', "scale",
			&args.parameters.scale,
			"scale coordinates (default: 1.0)"),

		OPTION_ISIZE('S', "seed",
			&args.parameters.abstract_seed,
			"seed for abstract graphs (default: 0)"),

		OPTION_GROUP("Vertices Options"),

		OPTION_BOOL(0, "enable-vertices",
			&args.parameters.enable_vertices,
			"draw vertices circles"),

		OPTION_BOOL(0, "enable-vertices-indices",
			&args.parameters.enable_vertices_index,
			"write vertices array indices"),

		OPTION_BOOL(0, "disable-vertices-colors",
			&args.parameters.disable_vertices_color,
			"omit custom vertices colors"),

		OPTION_REAL(0, "vertices-scale",
			&args.parameters.vertices_scale,
			"scale vertices (default: 1.0)"),

		OPTION_GROUP("Edges Options"),

		OPTION_BOOL(0, "disable-edges",
			&args.parameters.disable_edges,
			"omit edges creases"),

		OPTION_BOOL(0, "enable-edges-indices",
			&args.parameters.enable_edges_index,
			"write edges array indices"),

		OPTION_BOOL(0, "enable-edges-fold-angles",
			&args.parameters.enable_edges_fold_angle,
			"write edges fold angles"),

		OPTION_BOOL(0, "enable-edges-lengths",
			&args.parameters.enable_edges_length,
			"write edges lengths"),

		OPTION_REAL(0, "edges-scale",
			&args.parameters.edges_annotations_scale,
			"scale edges annotations (default: 1.0)"),

		OPTION_GROUP("Crease Colors"),

		OPTION_STRING('B', "B-color", &args.B_color,
			"boundary crease color (default: #000000)"),

		OPTION_STRING('M', "M-color", &args.M_color,
			"mountain crease color (default: #ff0000)"),

		OPTION_STRING('V', "V-color", &args.V_color,
			"valley crease color (default: #0000ff)"),

		OPTION_STRING('F', "F-color", &args.F_color,
			"flat crease color (default: #808080)"),

		OPTION_STRING('U', "U-color", &args.U_color,
			"unknown crease color (default: #ffff00)"),

		OPTION_STRING('C', "C-color", &args.C_color,
			"cut crease color (default: #00ff00)"),

		OPTION_STRING('J', "J-color", &args.J_color,
			"join crease color (default: #c0c0c080)"),

		OPTION_GROUP("Crease Scaling"),

		OPTION_F32(0, "B-scale", &args.parameters.B_scale,
			"boundary crease scale (default: 1.25)"),

		OPTION_F32(0, "M-scale", &args.parameters.M_scale,
			"mountain crease scale (default: 1.0)"),

		OPTION_F32(0, "V-scale", &args.parameters.V_scale,
			"valley crease scale (default: 1.0)"),

		OPTION_F32(0, "F-scale", &args.parameters.F_scale,
			"flat crease scale (default: 1.0)"),

		OPTION_F32(0, "U-scale", &args.parameters.U_scale,
			"unknown crease scale (default: 1.0)"),

		OPTION_F32(0, "C-scale", &args.parameters.C_scale,
			"cut crease scale (default: 1.25)"),

		OPTION_F32(0, "J-scale", &args.parameters.J_scale,
			"join crease scale (default: 0.75)"),

		OPTION_GROUP("Crease Ordering"),

		OPTION_ISIZE(0, "B-order", &args.parameters.B_order,
			"boundary crease display order (default: 60)"),

		OPTION_ISIZE(0, "M-order", &args.parameters.M_order,
			"mountain crease display order (default: 50)"),

		OPTION_ISIZE(0, "V-order", &args.parameters.V_order,
			"valley crease display order (default: 40)"),

		OPTION_ISIZE(0, "F-order", &args.parameters.F_order,
			"flat crease display order (default: 30)"),

		OPTION_ISIZE(0, "U-order", &args.parameters.U_order,
			"unknown crease display order (default: 20)"),

		OPTION_ISIZE(0, "C-order", &args.parameters.C_order,
			"cut crease display order (default: 70)"),

		OPTION_ISIZE(0, "J-order", &args.parameters.J_order,
			"join crease display order (default: 10)"),

		OPTION_GROUP("Faces Options"),

		OPTION_BOOL(0, "disable-faces",
			&args.parameters.disable_faces,
			"omit faces polygons"),

		OPTION_BOOL(0, "enable-faces-indices",
			&args.parameters.enable_faces_index,
			"write faces array indices"),

		OPTION_BOOL(0, "enable-faces-materials",
			&args.parameters.enable_faces_material,
			"write custom faces materials (HTML)"),

		OPTION_STRING(0, "faces-color", &args.faces_default_color,
			"faces default color (default: #ffffff)"),

		OPTION_REAL(0, "faces-scale",
			&args.parameters.faces_annotations_scale,
			"scale faces annotations (default: 1.0)"),

		OPTION_GROUP("Image Options"),

		OPTION_F32('m', "min-size",
			&args.parameters.image_min_size,
			"min SVG size in pixels (default: 512.0)"),

		OPTION_F32('g', "grow-size",
			&args.parameters.image_grow_size,
			"SVG grow size in pixels (default: 64.0)"),

		OPTION_F32('w', "stroke-width",
			&args.parameters.stroke_width,
			"SVG stroke width pixels (default: 1.0)"),

		OPTION_REAL('d', "dash-scale",
			&args.parameters.stroke_dash_scale,
			"SVG dash-array scale (default: 1.0)"),

		OPTION_BOOL('p', "printable",
			&args.parameters.enable_stroke_dash,
			"SVG dash-array enable"),

		OPTION_GROUP("Other Options"),
		OPTION_HELP,
		OPTION_END
	};

	struct Argparse argparse;
	argparse_create(&argparse, options, 0);

	argparse_describe(&argparse,
		EXECUTABLE " to-svg <input> [options]",
		"Renders FOLD frame as SVG crease pattern.\n"
		ARGPARSE_INDENT "Supports face coloring via material names.",
		NULL);

	argc = argparse_parse(&argparse, argc, argv);
	if (argc > 1) {
		fprintf(stderr, TOO_MANY_ARGUMENTS_ERROR);
		return EXIT_FAILURE;
	}

	args.input = (argc == 1) ? argv[0] : NULL;
	Error result = execute_to_svg(&args);

	return IS_ERROR(result)
		? EXIT_FAILURE : EXIT_SUCCESS;
}