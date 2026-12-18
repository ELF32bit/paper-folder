#include "validate.h"

int command_validate(int argc, const char* argv[]) {
	struct CommandValidateArgs args;
	command_validate_args_default(&args);

	struct ArgparseOption options[] = {
		OPTION_GROUP("Options"),

		OPTION_BOOL('i', "inherit", &args.inherit,
			"inherit frames"),

		OPTION_BOOL('p', "pipeable", &args.pipeable,
			"continue processing"),

		OPTION_GROUP("Other Options"),
		OPTION_HELP,
		OPTION_END
	};

	struct Argparse argparse;
	argparse_create(&argparse, options, 0);

	argparse_describe(&argparse,
		EXECUTABLE " validate <input> [-i] [-p]",
		"Validates FOLD file data with some limitations.\n"
		ARGPARSE_INDENT "Checks array sizes, values, references, and winding.\n"
		ARGPARSE_INDENT "Can miss errors in large arrays and circular references.",
		NULL);

	argc = argparse_parse(&argparse, argc, argv);
	if (argc > 1) {
		fprintf(stderr, TOO_MANY_ARGUMENTS_ERROR);
		return EXIT_FAILURE;
	}

	args.input = (argc == 1) ? argv[0] : NULL;
	Error result = execute_validate(&args);

	return IS_ERROR(result)
		? EXIT_FAILURE : EXIT_SUCCESS;
}