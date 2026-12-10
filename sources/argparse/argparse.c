#include "argparse.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "integer.h"
#include "float.h"

#include "definitions/types.h"
#include "definitions/colors.h"

struct ArgparseContext {
	int argc, index;
	const char** argv;
	const char** output;
	const char* value;
};

void argparse_create(struct Argparse* argparse,
	const struct ArgparseOption* options, int flags)
{
	memset(argparse, 0, sizeof(*argparse));
	argparse->options = options;
	argparse->flags = flags;
}

static inline
void _argparse_validate_options(const struct ArgparseOption* options) {
	for (; options->type != ARGPARSE_OPTION_END; options++) {
		switch (options->type) {
			case ARGPARSE_OPTION_GROUP:
			case ARGPARSE_OPTION_STRING:
			case ARGPARSE_OPTION_BOOL:
			case ARGPARSE_OPTION_I8:
			case ARGPARSE_OPTION_I16:
			case ARGPARSE_OPTION_I32:
			case ARGPARSE_OPTION_I64:
			case ARGPARSE_OPTION_ISIZE:
			case ARGPARSE_OPTION_U8:
			case ARGPARSE_OPTION_U16:
			case ARGPARSE_OPTION_U32:
			case ARGPARSE_OPTION_U64:
			case ARGPARSE_OPTION_USIZE:
			case ARGPARSE_OPTION_F32:
			case ARGPARSE_OPTION_F64:
			case ARGPARSE_OPTION_REAL:
				continue;
			default:
				fprintf(stderr, "Unknown option type: %d\n",
					options->type);
				break;
		}
	}
}

void argparse_help(const struct Argparse* argparse) {
	bool is_empty = true;
	if (argparse->usage != NULL) {
		fprintf(stdout, ANSI_COLOR_BOLD "Usage" ANSI_COLOR_RESET ":\n");
		fprintf(stdout, ARGPARSE_INDENT "%s\n", argparse->usage);
		is_empty = false;
	}

	if (argparse->description != NULL) {
		if NOT(is_empty) fprintf(stdout, "\n");
		fprintf(stdout, ANSI_COLOR_BOLD "Description" ANSI_COLOR_RESET ":\n");
		fprintf(stdout, ARGPARSE_INDENT "%s\n", argparse->description);
		is_empty = false;
	}

	const struct ArgparseOption* options;
	usize help_margin = 0;

	options = argparse->options;
	for (; options->type != ARGPARSE_OPTION_END; options++) {
		if (options->type == ARGPARSE_OPTION_GROUP) continue;

		bool has_short_name = BOOL(options->short_name != 0);
		bool has_long_name = BOOL(options->long_name != NULL);
		usize length = 0;

		if (has_short_name) length += 2;
		if (has_short_name && has_long_name) length += strlen(", ");
		if (has_long_name) length += 2 + strlen(options->long_name);

		switch (options->type) {
			case ARGPARSE_OPTION_STRING:
				length += strlen("=<str>");
				break;

			case ARGPARSE_OPTION_I8:
			case ARGPARSE_OPTION_I16:
			case ARGPARSE_OPTION_I32:
			case ARGPARSE_OPTION_I64:
			case ARGPARSE_OPTION_ISIZE:
			case ARGPARSE_OPTION_U8:
			case ARGPARSE_OPTION_U16:
			case ARGPARSE_OPTION_U32:
			case ARGPARSE_OPTION_U64:
			case ARGPARSE_OPTION_USIZE:
				length += strlen("=<int>");
				break;

			case ARGPARSE_OPTION_F32:
			case ARGPARSE_OPTION_F64:
			case ARGPARSE_OPTION_REAL:
				length += strlen("=<flt>");
				break;
			default: break;
		}

		length = (length + 3) - ((length + 3) & 3);
		if (help_margin < length) {
			help_margin = length;
		}
	}
	help_margin += sizeof(ARGPARSE_INDENT) - 1;

	options = argparse->options;
	if (options->type != ARGPARSE_OPTION_END &&
		options->type != ARGPARSE_OPTION_GROUP)
	{
		if NOT(is_empty) fprintf(stdout, "\n");
		fprintf(stdout, ANSI_COLOR_BOLD "Options" ANSI_COLOR_RESET ":\n");
		is_empty = false;
	}

	for (; options->type != ARGPARSE_OPTION_END; options++) {
		if (options->type == ARGPARSE_OPTION_GROUP) {
			if NOT(is_empty) fprintf(stdout, "\n");
			fprintf(stdout, ANSI_COLOR_BOLD "%s" ANSI_COLOR_RESET ":\n",
				(options->help != NULL) ? options->help : "");
			is_empty = false;
			continue;
		}

		bool has_short_name = BOOL(options->short_name != 0);
		bool has_long_name = BOOL(options->long_name != NULL);
		usize position = fprintf(stdout, ARGPARSE_INDENT);

		if (has_short_name) {
			position += fprintf(stdout, "-%c", options->short_name);
		}
		if (has_short_name && has_long_name) {
			position += fprintf(stdout, ", ");
		}
		if (has_long_name) {
			position += fprintf(stdout, "--%s", options->long_name);
		}

		switch (options->type) {
			case ARGPARSE_OPTION_STRING:
				position += fprintf(stdout, "=<str>");
				break;

			case ARGPARSE_OPTION_I8:
			case ARGPARSE_OPTION_I16:
			case ARGPARSE_OPTION_I32:
			case ARGPARSE_OPTION_I64:
			case ARGPARSE_OPTION_ISIZE:
			case ARGPARSE_OPTION_U8:
			case ARGPARSE_OPTION_U16:
			case ARGPARSE_OPTION_U32:
			case ARGPARSE_OPTION_U64:
			case ARGPARSE_OPTION_USIZE:
				position += fprintf(stdout, "=<int>");
				break;

			case ARGPARSE_OPTION_F32:
			case ARGPARSE_OPTION_F64:
			case ARGPARSE_OPTION_REAL:
				position += fprintf(stdout, "=<flt>");
				break;
			default: break;
		}

		usize padding = 0;
		if (position <= help_margin) {
			padding = help_margin - position;
		} else {
			fprintf(stdout, "\n");
			padding = help_margin;
		}

		fprintf(stdout, "%*s%s\n", (int)padding + 2, "",
			(options->help != NULL) ? options->help : "");
	}

	if (argparse->epilog != NULL) {
		if NOT(is_empty) fprintf(stdout, "\n");
		fprintf(stdout, "%s\n", argparse->epilog);
		is_empty = false;
	}
}

void argparse_error(const struct ArgparseOption* option,
	const char* reason)
{
	if (option->long_name != NULL) {
		fprintf(stderr, "Error: option `--%s` %s\n",
			option->long_name, reason);
	} else if (option->short_name != 0) {
		fprintf(stderr, "Error: option `-%c` %s\n",
			option->short_name, reason);
	}
	exit(EXIT_FAILURE);
}