#include "from_json.h"

int command_from_json(int argc, const char* argv[]) {
	struct CommandFromJSONArgs args;
	command_from_json_args_default(&args);

	const char* usage[] = {
		USAGE_PREFIX "from-json <input> [options]",
		NULL,
	};

	int _argparse_bool = 0;
	struct argparse_option options[] = {
		OPTION_GROUP("Options"),

		OPTION_STRING('o', "output", &args.output,
			"path to the FOLD destination"),

		OPTION_BOOL('p', "pretty", &args.pretty,
			"beautify the FOLD output"),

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
	Error result = execute_from_json(&args);

	return IS_ERROR(result)
		? EXIT_FAILURE : EXIT_SUCCESS;
}