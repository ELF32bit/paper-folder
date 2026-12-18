#include "svg.h"

int command_from_svg(int argc, const char* argv[]) {
	struct CommandFromSVGArgs args;
	command_from_svg_args_default(&args);

	struct ArgparseOption options[] = {
		OPTION_GROUP("Options"),

		OPTION_STRING('o', "output", &args.output,
			"path to the SVG destination"),

		OPTION_REAL('s', "scale",
			&args.parameters.scale,
			"scale coordinates (default: 1.0)"),

		OPTION_BOOL('t', "triangulate",
			&args.parameters.triangulate,
			"triangulate by intersecting curves"),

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

		OPTION_GROUP("Triangulation Options"),

		OPTION_GROUP("Tessellation Options"),

		OPTION_REAL('l', "min-segment-length",
			&args.parameters.min_segment_length,
			"min segment length units (default: 1.0)"),

		OPTION_REAL('L', "max-segment-height",
			&args.parameters.max_segment_height,
			"max segment height units (default: 0.5)"),

		OPTION_BOOL('T', "tessellate-uniform",
			&args.parameters.tessellate_uniform,
			"disable height-adaptive tessellation"),

		OPTION_GROUP("Image Options"),

		OPTION_STRING('u', "units",
			&args.parameters.image_units,
			"SVG pt,pc,mm,cm,in units (default: px)"),

		OPTION_F32('d', "dpi",
			&args.parameters.image_dpi,
			"SVG dots per inch (default: 96.0)"),

		OPTION_GROUP("Other Options"),
		OPTION_HELP,
		OPTION_END
	};

	struct Argparse argparse;
	argparse_create(&argparse, options, 0);

	argparse_describe(&argparse,
		EXECUTABLE " from-svg <input> [options]",
		"Reads SVG data from input file or stdin.\n"
		ARGPARSE_INDENT "Supports Delaunay triangulation of curves.",
		NULL);

	argc = argparse_parse(&argparse, argc, argv);
	if (argc > 1) {
		fprintf(stderr, TOO_MANY_ARGUMENTS_ERROR);
		return EXIT_FAILURE;
	}

	args.input = (argc == 1) ? argv[0] : NULL;
	Error result = execute_from_svg(&args);

	return IS_ERROR(result)
		? EXIT_FAILURE : EXIT_SUCCESS;
}