#include "lff.h"

int command_generate_lff(int argc, const char* argv[]) {
	struct CommandGenerateLFFArgs args;
	command_generate_lff_args_default(&args);

	struct ArgparseOption options[] = {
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

		OPTION_ISIZE('S', "seed",
			&args.parameters.seed,
			"seed for random generator (default: 0)"),

		OPTION_GROUP("Other Options"),
		OPTION_HELP,
		OPTION_END
	};

	struct Argparse argparse;
	argparse_create(&argparse, options, 0);

	argparse_describe(&argparse,
		EXECUTABLE " generate-lff [options]",
		"...",
		NULL);

	argc = argparse_parse(&argparse, argc, argv);
	if (argc > 0) {
		fprintf(stderr, TOO_MANY_ARGUMENTS_ERROR);
		//argparse_help(&argparse);
		return EXIT_FAILURE;
	}

	Error result = execute_generate_lff(&args);

	return IS_ERROR(result)
		? EXIT_FAILURE : EXIT_SUCCESS;
}