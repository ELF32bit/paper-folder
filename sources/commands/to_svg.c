#include "to_svg.h"

int command_to_svg(int argc, const char* argv[]) {
	struct CommandToSVGArgs args;
	command_to_svg_args_default(&args);

	const char* usage[] = {
		"\n" INDENT EXECUTABLE
			" to-svg [options]",
		NULL,
	};

	struct argparse_option options[] = {
		OPT_GROUP(ANSI_COLOR_BOLD "Options" ANSI_COLOR_RESET ":"),

		OPT_STRING('o', "output", &args.output,
			"path to the SVG destination",
			NULL, 0, 0),

		OPT_INTEGER('f', "frame", &args.frame,
			"FOLD frame (default: 0)",
			NULL, 0, 0),

		OPT_FLOAT('s', "scale", &args.scale,
			"scale coordinates (default: 1.0)",
			NULL, 0, 0),

		OPT_INTEGER('S', "seed", &args.seed,
			"seed for abstract graphs (default: 0)",
			NULL, 0, 0),

		OPT_GROUP(ANSI_COLOR_BOLD "Vertices Options" ANSI_COLOR_RESET ":"),

		OPT_BOOLEAN(0, "enable_vertices", &args.enable_vertices,
			"draw vertices circles",
			NULL, 0, 0),

		OPT_BOOLEAN(0, "enable_vertices_indices", &args.enable_vertices_indices,
			"write vertices array indices",
			NULL, 0, 0),

		OPT_BOOLEAN(0, "disable_vertices_colors", &args.disable_vertices_colors,
			"omit custom vertices colors",
			NULL, 0, 0),

		OPT_FLOAT(0, "vertices_scale", &args.vertices_scale,
			"scale vertices (default: 1.0)",
			NULL, 0, 0),

		OPT_GROUP(ANSI_COLOR_BOLD "Edges Options" ANSI_COLOR_RESET ":"),

		OPT_BOOLEAN(0, "disable_edges", &args.disable_edges,
			"omit edges creases",
			NULL, 0, 0),

		OPT_BOOLEAN(0, "enable_edges_indices", &args.enable_edges_indices,
			"write edges array indices",
			NULL, 0, 0),

		OPT_BOOLEAN(0, "enable_edges_fold_angles", &args.enable_edges_fold_angles,
			"write edges fold angles",
			NULL, 0, 0),

		OPT_BOOLEAN(0, "enable_edges_lengths", &args.enable_edges_lengths,
			"write edges lengths",
			NULL, 0, 0),

		OPT_FLOAT(0, "edges_scale", &args.edges_scale,
			"scale edges annotations (default: 1.0)",
			NULL, 0, 0),

		OPT_GROUP(ANSI_COLOR_BOLD "Crease Colors" ANSI_COLOR_RESET ":"),

		OPT_STRING(0, "B", &args.B_color,
			"boundary crease color (default: #000000ff)",
			NULL, 0, 0),

		OPT_STRING(0, "M", &args.M_color,
			"mountain crease color (default: #ff0000ff)",
			NULL, 0, 0),

		OPT_STRING(0, "V", &args.V_color,
			"valley crease color (default: #0000ffff)",
			NULL, 0, 0),

		OPT_STRING(0, "F", &args.F_color,
			"flat crease color (default: #808080ff)",
			NULL, 0, 0),

		OPT_STRING(0, "U", &args.U_color,
			"unknown crease color (default: #ffff00ff)",
			NULL, 0, 0),

		OPT_STRING(0, "C", &args.C_color,
			"cut crease color (default: #00ff00ff)",
			NULL, 0, 0),

		OPT_STRING(0, "J", &args.J_color,
			"join crease color (default: #c0c0c080)",
			NULL, 0, 0),

		OPT_GROUP(ANSI_COLOR_BOLD "Crease Scaling" ANSI_COLOR_RESET ":"),

		OPT_FLOAT(0, "Bs", &args.B_scale,
			"boundary crease scale (default: 1.25)",
			NULL, 0, 0),

		OPT_FLOAT(0, "Ms", &args.M_scale,
			"mountain crease scale (default: 1.0)",
			NULL, 0, 0),

		OPT_FLOAT(0, "Vs", &args.V_scale,
			"valley crease scale (default: 1.0)",
			NULL, 0, 0),

		OPT_FLOAT(0, "Fs", &args.F_scale,
			"flat crease scale (default: 1.0)",
			NULL, 0, 0),

		OPT_FLOAT(0, "Us", &args.U_scale,
			"unknown crease scale (default: 1.0)",
			NULL, 0, 0),

		OPT_FLOAT(0, "Cs", &args.C_scale,
			"cut crease scale (default: 1.25)",
			NULL, 0, 0),

		OPT_FLOAT(0, "Js", &args.J_scale,
			"join crease scale (default: 0.75)",
			NULL, 0, 0),

		OPT_GROUP(ANSI_COLOR_BOLD "Crease Ordering" ANSI_COLOR_RESET ":"),

		OPT_INTEGER(0, "Bo", &args.B_order,
			"boundary crease display order (default: 60)",
			NULL, 0, 0),

		OPT_INTEGER(0, "Mo", &args.M_order,
			"mountain crease display order (default: 50)",
			NULL, 0, 0),

		OPT_INTEGER(0, "Vo", &args.V_order,
			"valley crease display order (default: 40)",
			NULL, 0, 0),

		OPT_INTEGER(0, "Fo", &args.F_order,
			"flat crease display order (default: 30)",
			NULL, 0, 0),

		OPT_INTEGER(0, "Uo", &args.U_order,
			"unknown crease display order (default: 20)",
			NULL, 0, 0),

		OPT_INTEGER(0, "Co", &args.C_order,
			"cut crease display order (default: 70)",
			NULL, 0, 0),

		OPT_INTEGER(0, "Jo", &args.J_order,
			"join crease display order (default: 10)",
			NULL, 0, 0),

		OPT_GROUP(ANSI_COLOR_BOLD "Faces Options" ANSI_COLOR_RESET ":"),

		OPT_BOOLEAN(0, "disable_faces", &args.disable_faces,
			"omit faces polygons",
			NULL, 0, 0),

		OPT_BOOLEAN(0, "enable_faces_indices", &args.enable_faces_indices,
			"write faces array indices",
			NULL, 0, 0),

		OPT_BOOLEAN(0, "enable_faces_materials", &args.enable_faces_materials,
			"write custom faces materials (HTML)",
			NULL, 0, 0),

		OPT_FLOAT(0, "faces_scale", &args.faces_scale,
			"scale faces annotations (default: 1.0)",
			NULL, 0, 0),

		OPT_GROUP(ANSI_COLOR_BOLD "Image Options" ANSI_COLOR_RESET ":"),

		OPT_FLOAT('m', "min_size", &args.min_size,
			"min SVG size in pixels (default: 512.0)",
			NULL, 0, 0),

		OPT_FLOAT('g', "grow_size", &args.grow_size,
			"SVG grow size in pixels (default: 64.0)",
			NULL, 0, 0),

		OPT_FLOAT('w', "stroke_width", &args.stroke_width,
			"SVG stroke width pixels (default: 1.0)",
			NULL, 0, 0),

		OPT_FLOAT('d', "dash_scale", &args.dash_scale,
			"SVG dash-array scale (default: 1.0)",
			NULL, 0, 0),

		OPT_BOOLEAN('p', "printable", &args.printable,
			"SVG dash-array enable",
			NULL, 0, 0),

		OPT_GROUP(ANSI_COLOR_BOLD "Help Options" ANSI_COLOR_RESET ":"),
		OPT_HELP(),
		OPT_END()
	};

	struct argparse argparse;
	argparse_init(&argparse, options, usage, 0);

	argparse_describe(&argparse, "\n"
		ANSI_COLOR_BOLD "Description" ANSI_COLOR_RESET ":\n"
			INDENT "...", NULL);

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