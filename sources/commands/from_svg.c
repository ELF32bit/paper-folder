#include "from_svg.h"

int command_from_svg(int argc, const char* argv[]) {
	struct CommandFromSVGArgs args;
	command_from_svg_args_default(&args);

	const char* usage[] = {
		"\n" INDENT EXECUTABLE
			" from-svg [options]",
		NULL,
	};

	struct argparse_option options[] = {
		OPT_GROUP(ANSI_COLOR_BOLD "Options" ANSI_COLOR_RESET ":"),

		OPT_STRING('o', "output", &args.output,
			"path to the SVG destination",
			NULL, 0, 0),

		OPT_FLOAT('s', "scale", &args.scale,
			"scale coordinates (default: 1.0)",
			NULL, 0, 0),

		OPT_FLOAT('f', NULL, &args.flatness,
			"curve flatness (default: 0.5)",
			NULL, 0, 0),

		OPT_FLOAT('l', NULL, &args.min_length,
			"min segment length (default: 1.0)",
			NULL, 0, 0),

		OPT_BOOLEAN('t', "triangulate", &args.triangulate,
			"triangulate by intersecting paths",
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

		OPT_GROUP(ANSI_COLOR_BOLD "Image Options" ANSI_COLOR_RESET ":"),

		OPT_STRING('u', "units", &args.units,
			"SVG pt|pc|mm|cm|in units (default: px)",
			NULL, 0, 0),

		OPT_FLOAT('d', "dpi", &args.dpi,
			"SVG dots per inch (default: 96.0)",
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
	Error result = execute_from_svg(&args);

	return IS_ERROR(result)
		? EXIT_FAILURE : EXIT_SUCCESS;
}