#include "from_json.h"

int command_from_json(int argc, const char* argv[]) {
	struct CommandFromJSONArgs args;
	command_from_json_args_default(&args);

	const char* usage[] = {
		"\n" INDENT EXECUTABLE
			" from-json [options]",
		NULL,
	};

	struct argparse_option options[] = {
		OPT_GROUP(ANSI_COLOR_BOLD "Options" ANSI_COLOR_RESET ":"),

		OPT_STRING('o', "output", &args.output,
			"path to the FOLD destination",
			NULL, 0, 0),

		OPT_BOOLEAN('p', "pretty", &args.pretty,
			"beautify the FOLD output",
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
	Error result = execute_from_json(&args);

	return IS_ERROR(result)
		? EXIT_FAILURE : EXIT_SUCCESS;
}