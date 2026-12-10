#include "from_svg.h"

int command_from_svg(int argc, const char* argv[]) {
	struct CommandFromSVGArgs args;
	command_from_svg_args_default(&args);

	const char* usage[] = {
		USAGE_PREFIX "from-svg <input> [options]",
		NULL,
	};

	int _argparse_bool = 0;
	const char* _argparse_string = NULL;
	struct argparse_option options[] = {
		OPTION_GROUP("Options"),

		OPTION_STRING('o', "output", &args.output,
			"path to the SVG destination"),

		OPTION_REAL('s', "scale",
			&args.parameters.scale,
			"scale coordinates (default: 1.0)"),

		OPTION_REAL('f', NULL,
			&args.parameters.flatness,
			"curve flatness (default: 0.5)"),

		OPTION_REAL('l', NULL,
			&args.parameters.min_segment_length,
			"min segment length (default: 1.0)"),

		OPTION_BOOL('t', "triangulate",
			&args.parameters.triangulate,
			"triangulate by intersecting paths"),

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

		OPTION_GROUP("Image Options"),

		OPTION_STRING('u', "units",
			&args.parameters.image_units,
			"SVG pt|pc|mm|cm|in units (default: px)"),

		OPTION_F32('d', "dpi",
			&args.parameters.image_dpi,
			"SVG dots per inch (default: 96.0)"),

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
	Error result = execute_from_svg(&args);

	return IS_ERROR(result)
		? EXIT_FAILURE : EXIT_SUCCESS;
}