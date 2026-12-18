#include "lff.h"

int command_generate_lff(int argc, const char* argv[]) {
	struct CommandGenerateLFFArgs args;
	command_generate_lff_args_default(&args);

	struct ArgparseOption options[] = {
		OPTION_GROUP("Options"),

		OPTION_USIZE('b', "min-boundary-vertices",
			&args.parameters.min_boundary_vertices,
			"min number of boundary vertices (default: 4)"),

		OPTION_USIZE('B', "max-boundary-vertices",
			&args.parameters.max_boundary_vertices,
			"max number of boundary vertices (default: 4)"),

		OPTION_USIZE('i', "min-interior-vertices",
			&args.parameters.min_interior_vertices,
			"min number of interior vertices (default: 0)"),

		OPTION_USIZE('I', "max-interior-vertices",
			&args.parameters.max_interior_vertices,
			"max number of interior vertices (default: 0)"),

		OPTION_REAL('o', "boundary-offset",
			&args.parameters.boundary_offset,
			"min boundary offset distance (default: 0.015625)"),

		OPTION_REAL('c', "cell-size",
			&args.parameters.cell_size,
			"cell size for 3x3 vertex merging (default: 0.015625)"),

		OPTION_REAL('e', "kawasaki-error",
			&args.parameters.kawasaki_error,
			"max Kawasaki theorem deviation (default: 10.0)"),

		OPTION_BOOL('d', "dual-maekawa",
			&args.parameters.dual_maekawa,
			"enforce Maekawa theorem for a dual graph"),

		OPTION_USIZE('m', "min-frames",
			&args.parameters.min_frames,
			"min Maekawa frames to skip (default: 0)"),

		OPTION_USIZE('M', "max-frames",
			&args.parameters.max_frames,
			"max Maekawa frames to generate (default: 0)"),

		OPTION_ISIZE('s', "graph-seed",
			&args.parameters.graph_seed,
			"seed for graph generator (default: 0)"),

		OPTION_ISIZE('S', "seed",
			&args.parameters.seed,
			"seed for Maekawa generator (default: 0)"),

		OPTION_GROUP("Other Options"),
		OPTION_HELP,
		OPTION_END
	};

	struct Argparse argparse;
	argparse_create(&argparse, options, 0);

	argparse_describe(&argparse,
		EXECUTABLE " generate-lff [options]",
		"Generates a flat-foldable crease pattern from a random set of points.\n"
		ARGPARSE_INDENT "If the seed is 0 (default), classifies all Maekawa variants of a graph.\n"
		ARGPARSE_INDENT "Otherwise, rolls a random variant that satisfies Kawasaki's theorem.",
		NULL);

	argc = argparse_parse(&argparse, argc, argv);
	if (argc > 0) {
		fprintf(stderr, TOO_MANY_ARGUMENTS_ERROR);
		return EXIT_FAILURE;
	}

	Error result = execute_generate_lff(&args);

	return IS_ERROR(result)
		? EXIT_FAILURE : EXIT_SUCCESS;
}