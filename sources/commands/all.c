#include "all.h"

#include <string.h>

static inline
void _write_epilog(char* buffer, usize size) {
	const char* current_group = NULL;
	bool is_empty = true;

	usize offset = 0;
	FOR_EACH(index, BUFFER_SIZE(commands)) {
		if (offset >= size) break;

		if (current_group != commands[index].group) {
			current_group = commands[index].group;
			offset += snprintf(buffer + offset, size - offset,
				"%s" ANSI_COLOR_BOLD "%s" ANSI_COLOR_RESET ":\n",
					NOT(is_empty) ? "\n" : "", current_group);
			is_empty = false;
		}

		if (offset < size) {
			offset += snprintf(buffer + offset, size - offset,
				ARGPARSE_INDENT "%-*s%s%s", HELP_DESCRIPTION_MARGIN,
					commands[index].name, commands[index].description,
					(index + 1 != BUFFER_SIZE(commands)) ? "\n" : "");
			is_empty = false;
		}
	}
}

int execute(int argc, const char* argv[]) {
	struct ArgparseOption options[] = {
		OPTION_GROUP("Options"),
		OPTION_HELP,
		OPTION_END
	};

	struct Argparse argparse;
	argparse_create(&argparse, options,
		ARGPARSE_STOP_AT_NON_OPTION);

	char epilog[2048] = "";
	_write_epilog(epilog, sizeof(epilog));
	argparse_describe(&argparse,
		EXECUTABLE " <command> [options]",
		"Paper-Folder is a program for processing FOLD files.\n"
		ARGPARSE_INDENT "Flexible Origami List Datastructure is a mesh format.\n"
		ARGPARSE_INDENT "Create, manipulate, and simulate crease patterns.",
		epilog);

	argc = argparse_parse(&argparse, argc, argv);
	if (argc < 1) {
		argparse_help(&argparse);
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