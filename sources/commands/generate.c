#include "generate.h"

int command_generate(int argc, const char* argv[]) {
	struct CommandGenerateArgs args;
	command_generate_args_default(&args);

	const char* usage[] = {
		"\n" INDENT EXECUTABLE
			" generate [options]",
		NULL,
	};

	struct argparse_option options[] = {
		OPT_GROUP(ANSI_COLOR_BOLD "Options" ANSI_COLOR_RESET ":"),

		OPT_INTEGER('b', NULL, &args.min_boundary_vertices,
			"min number of boundary vertices (default: 4)",
			NULL, 0, 0),

		OPT_INTEGER('B', NULL, &args.max_boundary_vertices,
			"max number of boundary vertices (default: 4)",
			NULL, 0, 0),

		OPT_INTEGER('i', NULL, &args.min_interior_vertices,
			"min number of interior vertices (default: 0)",
			NULL, 0, 0),

		OPT_INTEGER('I', NULL, &args.max_interior_vertices,
			"max number of interior vertices (default: 0)",
			NULL, 0, 0),

		OPT_FLOAT('o', NULL, &args.boundary_offset,
			"min boundary offset distance (default: 0.015625)",
			NULL, 0, 0),

		OPT_FLOAT('c', NULL, &args.cell_size,
			"cell size for 3x3 vertex merging (default: 0.015625)",
			NULL, 0, 0),

		OPT_FLOAT('e', NULL, &args.kawasaki_error,
			"max Kawasaki theorem deviation (default: 1.0)",
			NULL, 0, 0),

		OPT_INTEGER('S', NULL, &args.seed,
			"seed for random generator (default: 0)",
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
	if (argc > 0) {
		fprintf(stderr, TOO_MANY_ARGUMENTS_ERROR);
		argparse_usage(&argparse);
		return EXIT_FAILURE;
	}

	Error result = execute_generate(&args);

	return IS_ERROR(result)
		? EXIT_FAILURE : EXIT_SUCCESS;
}