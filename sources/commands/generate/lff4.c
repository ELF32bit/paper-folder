#include "lff4.h"

int command_generate_lff4(int argc, const char* argv[]) {
	struct CommandGenerateLFF4Args args;
	command_generate_lff4_args_default(&args);

	struct ArgparseOption options[] = {
		OPTION_GROUP("Options"),

		OPTION_ISIZE('x', "columns",
			&args.parameters.columns,
			"grid columns (default: 4)"),

		OPTION_ISIZE('y', "rows",
			&args.parameters.rows,
			"grid rows (default: 4)"),

		OPTION_USIZE('m', "max-frames",
			&args.parameters.max_frames,
			"max frames to generate (default: 0)"),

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
		EXECUTABLE " generate-lff4 [options]",
		"...",
		NULL);

	argc = argparse_parse(&argparse, argc, argv);
	if (argc > 0) {
		fprintf(stderr, TOO_MANY_ARGUMENTS_ERROR);
		//argparse_help(&argparse);
		return EXIT_FAILURE;
	}

	Error result = execute_generate_lff4(&args);

	return IS_ERROR(result)
		? EXIT_FAILURE : EXIT_SUCCESS;
}