#include "generate.h"

int command_generate(int argc, const char* argv[]) {
	struct CommandGenerateArgs args;
	command_generate_args_default(&args);

	const char* usage[] = {
		USAGE_PREFIX "generate [options]",
		NULL,
	};

	const char* _argparse_string = NULL;
	struct argparse_option options[] = {
		OPTION_GROUP("Options"),

		OPTION_USIZE('b', NULL,
			&args.parameters.min_boundary_vertices,
			"min number of boundary vertices (default: 4)"),

		OPTION_USIZE('B', NULL,
			&args.parameters.max_boundary_vertices,
			"max number of boundary vertices (default: 4)"),

		OPTION_USIZE('i', NULL,
			&args.parameters.min_interior_vertices,
			"min number of interior vertices (default: 0)"),

		OPTION_USIZE('I', NULL,
			&args.parameters.max_interior_vertices,
			"max number of interior vertices (default: 0)"),

		OPTION_REAL('o', NULL,
			&args.parameters.boundary_offset,
			"min boundary offset distance (default: 0.015625)"),

		OPTION_REAL('c', NULL,
			&args.parameters.cell_size,
			"cell size for 3x3 vertex merging (default: 0.015625)"),

		OPTION_REAL('e', NULL,
			&args.parameters.kawasaki_error,
			"max Kawasaki theorem deviation (default: 1.0)"),

		OPTION_ISIZE('S', NULL,
			&args.parameters.seed,
			"seed for random generator (default: 0)"),

		OPTION_GROUP("Help Options"),
		OPTION_HELP(),
		OPTION_END()
	};

	struct argparse argparse;
	argparse_init(&argparse, options, usage, 0);

	argparse_describe(&argparse, DESCRIPTION_PREFIX
		"...", NULL);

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