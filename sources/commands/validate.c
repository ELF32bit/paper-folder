#include "validate.h"

int command_validate(int argc, const char* argv[]) {
	struct CommandValidateArgs args;
	command_validate_args_default(&args);

	const char* usage[] = {
		USAGE_PREFIX "validate <input> [-i] [-p]",
		NULL,
	};

	int _argparse_bool = 0;
	struct argparse_option options[] = {
		OPTION_GROUP("Options"),

		OPTION_BOOL('i', "inherit", &args.inherit,
			"inherit frames"),

		OPTION_BOOL('p', "pipeable", &args.pipeable,
			"continue processing"),

		OPTION_GROUP("Help Options"),
		OPTION_HELP(),
		OPTION_END()
	};

	struct argparse argparse;
	argparse_init(&argparse, options, usage, 0);

	argparse_describe(&argparse, DESCRIPTION_PREFIX
		"validate FOLD file", NULL);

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