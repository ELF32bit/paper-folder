#include "validate.h"

int command_validate(int argc, const char* argv[]) {
	struct CommandValidateArgs args;
	command_validate_args_default(&args);

	const char* usage[] = {
		"\n" INDENT EXECUTABLE
			" validate [-i] [-p] <input>",
		NULL,
	};

	struct argparse_option options[] = {
		OPT_GROUP(ANSI_COLOR_BOLD "Options" ANSI_COLOR_RESET ":"),

		OPT_BOOLEAN('i', "inherit", &args.inherit,
			"inherit frames",
			NULL, 0, 0),

		OPT_BOOLEAN('p', "pipeable", &args.pipeable,
			"continue processing",
			NULL, 0, 0),

		OPT_GROUP(ANSI_COLOR_BOLD "Help Options" ANSI_COLOR_RESET ":"),
		OPT_HELP(),
		OPT_END()
	};

	struct argparse argparse;
	argparse_init(&argparse, options, usage, 0);

	argparse_describe(&argparse, "\n"
		ANSI_COLOR_BOLD "Description" ANSI_COLOR_RESET ":\n"
			INDENT "validate FOLD file", NULL);

	argc = argparse_parse(&argparse, argc, argv);
	if (argc > 1) {
		fprintf(stderr, TOO_MANY_ARGUMENTS_ERROR);
		argparse_usage(&argparse);
		return EXIT_FAILURE;
	}

	args.input = (argc == 1) ? argv[0] : NULL;
	Error result = execute_validate(&args);

	return IS_ERROR(result)
		? EXIT_FAILURE : EXIT_SUCCESS;
}