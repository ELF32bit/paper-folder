#include "to_svg.h"

int command_to_svg(int argc, const char* argv[]) {
	struct CommandToSVGArgs args;
	command_to_svg_args_default(&args);

	const char* usage[] = {
		USAGE_PREFIX "to-svg <input> [options]",
		NULL,
	};

	int _argparse_bool = 0;
	const char* _argparse_string = NULL;
	struct argparse_option options[] = {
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

		OPTION_BOOL(0, "enable_vertices",
			&args.parameters.enable_vertices,
			"draw vertices circles"),

		OPTION_BOOL(0, "enable_vertices_indices",
			&args.parameters.enable_vertices_index,
			"write vertices array indices"),

		OPTION_BOOL(0, "disable_vertices_colors",
			&args.parameters.disable_vertices_color,
			"omit custom vertices colors"),

		OPTION_REAL(0, "vertices_scale",
			&args.parameters.vertices_scale,
			"scale vertices (default: 1.0)"),

		OPTION_GROUP("Edges Options"),

		OPTION_BOOL(0, "disable_edges",
			&args.parameters.disable_edges,
			"omit edges creases"),

		OPTION_BOOL(0, "enable_edges_indices",
			&args.parameters.enable_edges_index,
			"write edges array indices"),

		OPTION_BOOL(0, "enable_edges_fold_angles",
			&args.parameters.enable_edges_fold_angle,
			"write edges fold angles"),

		OPTION_BOOL(0, "enable_edges_lengths",
			&args.parameters.enable_edges_length,
			"write edges lengths"),

		OPTION_REAL(0, "edges_scale",
			&args.parameters.edges_annotations_scale,
			"scale edges annotations (default: 1.0)"),

		OPTION_GROUP("Crease Colors"),

		OPTION_STRING(0, "B", &args.B_color,
			"boundary crease color (default: #000000ff)"),

		OPTION_STRING(0, "M", &args.M_color,
			"mountain crease color (default: #ff0000ff)"),

		OPTION_STRING(0, "V", &args.V_color,
			"valley crease color (default: #0000ffff)"),

		OPTION_STRING(0, "F", &args.F_color,
			"flat crease color (default: #808080ff)"),

		OPTION_STRING(0, "U", &args.U_color,
			"unknown crease color (default: #ffff00ff)"),

		OPTION_STRING(0, "C", &args.C_color,
			"cut crease color (default: #00ff00ff)"),

		OPTION_STRING(0, "J", &args.J_color,
			"join crease color (default: #c0c0c080)"),

		OPTION_GROUP("Crease Scaling"),

		OPTION_F32(0, "Bs", &args.parameters.B_scale,
			"boundary crease scale (default: 1.25)"),

		OPTION_F32(0, "Ms", &args.parameters.M_scale,
			"mountain crease scale (default: 1.0)"),

		OPTION_F32(0, "Vs", &args.parameters.V_scale,
			"valley crease scale (default: 1.0)"),

		OPTION_F32(0, "Fs", &args.parameters.F_scale,
			"flat crease scale (default: 1.0)"),

		OPTION_F32(0, "Us", &args.parameters.U_scale,
			"unknown crease scale (default: 1.0)"),

		OPTION_F32(0, "Cs", &args.parameters.C_scale,
			"cut crease scale (default: 1.25)"),

		OPTION_F32(0, "Js", &args.parameters.J_scale,
			"join crease scale (default: 0.75)"),

		OPTION_GROUP("Crease Ordering"),

		OPTION_ISIZE(0, "Bo", &args.parameters.B_order,
			"boundary crease display order (default: 60)"),

		OPTION_ISIZE(0, "Mo", &args.parameters.M_order,
			"mountain crease display order (default: 50)"),

		OPTION_ISIZE(0, "Vo", &args.parameters.V_order,
			"valley crease display order (default: 40)"),

		OPTION_ISIZE(0, "Fo", &args.parameters.F_order,
			"flat crease display order (default: 30)"),

		OPTION_ISIZE(0, "Uo", &args.parameters.U_order,
			"unknown crease display order (default: 20)"),

		OPTION_ISIZE(0, "Co", &args.parameters.C_order,
			"cut crease display order (default: 70)"),

		OPTION_ISIZE(0, "Jo", &args.parameters.J_order,
			"join crease display order (default: 10)"),

		OPTION_GROUP("Faces Options"),

		OPTION_BOOL(0, "disable_faces",
			&args.parameters.disable_faces,
			"omit faces polygons"),

		OPTION_BOOL(0, "enable_faces_indices",
			&args.parameters.enable_faces_index,
			"write faces array indices"),

		OPTION_BOOL(0, "enable_faces_materials",
			&args.parameters.enable_faces_material,
			"write custom faces materials (HTML)"),

		OPTION_REAL(0, "faces_scale",
			&args.parameters.faces_annotations_scale,
			"scale faces annotations (default: 1.0)"),

		OPTION_GROUP("Image Options"),

		OPTION_F32('m', "min_size",
			&args.parameters.image_min_size,
			"min SVG size in pixels (default: 512.0)"),

		OPTION_F32('g', "grow_size",
			&args.parameters.image_grow_size,
			"SVG grow size in pixels (default: 64.0)"),

		OPTION_F32('w', "stroke_width",
			&args.parameters.stroke_width,
			"SVG stroke width pixels (default: 1.0)"),

		OPTION_REAL('d', "dash_scale",
			&args.parameters.stroke_dash_scale,
			"SVG dash-array scale (default: 1.0)"),

		OPTION_BOOL('p', "printable",
			&args.parameters.enable_stroke_dash,
			"SVG dash-array enable"),

		OPTION_GROUP("Help Options"),
		OPTION_HELP(),
		OPTION_END()
	};

	struct argparse argparse;
	argparse_init(&argparse, options, usage, 0);

	argparse_describe(&argparse, DESCRIPTION_PREFIX
		"...", NULL);

	argc = argparse_parse(&argparse, argc, argv);
	if (argc > 1) {
		fprintf(stderr, TOO_MANY_ARGUMENTS_ERROR);
		argparse_usage(&argparse);
		return EXIT_FAILURE;
	}

	args.input = (argc == 1) ? argv[0] : NULL;
	Error result = execute_to_svg(&args);

	return IS_ERROR(result)
		? EXIT_FAILURE : EXIT_SUCCESS;
}