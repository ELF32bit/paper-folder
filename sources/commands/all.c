#include "all.h"

#include <string.h>

static inline
void _write_epilog(char* buffer, usize size) {
	usize offset = 0;
	const char* current_group = NULL;
	FOR_EACH(index, BUFFER_SIZE(commands)) {
		if (offset >= size) break;
		if (current_group != commands[index].group) {
			current_group = commands[index].group;
			int written = snprintf(buffer + offset, size - offset,
				"\n" ANSI_COLOR_BOLD "%s" ANSI_COLOR_RESET ":\n",
					current_group);

			if (written < 0) return;
			offset += USIZE(written);
		}
		if (offset < size) {
			int written = snprintf(buffer + offset, size - offset,
				INDENT "%-*s%s%s", HELP_DESCRIPTION_MARGIN,
					commands[index].name, commands[index].description,
					(index + 1 != BUFFER_SIZE(commands)) ? "\n" : "");

			if (written < 0) return;
			offset += USIZE(written);
		}
	}
}

int execute(int argc, const char* argv[]) {
	struct argparse_option options[] = {
		OPT_GROUP(ANSI_COLOR_BOLD "Options" ANSI_COLOR_RESET ":"),
		OPT_HELP(),
		OPT_END()
	};

	const char* usage[] = {
		"\n" INDENT EXECUTABLE
			" <command> [options]",
		NULL,
	};

	struct argparse argparse;
	argparse_init(&argparse, options, usage,
		ARGPARSE_STOP_AT_NON_OPTION);

	const char description[] = "\n"
		ANSI_COLOR_BOLD "Description" ANSI_COLOR_RESET ":\n"
			INDENT "powerful origami toolbox";

	char epilog[2048] = "";
	_write_epilog(epilog, sizeof(epilog));
	argparse_describe(&argparse, description, epilog);

	argc = argparse_parse(&argparse, argc, argv);
	if (argc < 1) {
		argparse_usage(&argparse);
		return EXIT_SUCCESS;
	}

	FOR_EACH(index, BUFFER_SIZE(commands)) {
		if (strcmp(commands[index].name, argv[0]) == 0) {
			return commands[index].execute(argc, argv);
		}
	}

	fprintf(stderr,
		"Unknown " EXECUTABLE " command \"%s\"\n"
		"Add \"--help\" for more information\n", argv[0]);

	return EXIT_FAILURE;
}