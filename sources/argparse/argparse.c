#include "argparse.h"

#include "definitions/colors.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct ArgparseContext {
	struct Argparse* argparse;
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
			case ARGPARSE_OPTION_HELP:
			case ARGPARSE_OPTION_GROUP:
			case ARGPARSE_OPTION_CUSTOM:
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

static inline
void _argparse_parse_option_value(struct ArgparseContext* context,
	const struct ArgparseOption* option)
{
	if (option->type == ARGPARSE_OPTION_HELP) {
		argparse_help(context->argparse);
		exit(EXIT_SUCCESS);
	}

	const char* value = NULL;
	if (option->value == NULL) goto skipped;
	if (option->type == ARGPARSE_OPTION_BOOL) {
		*(bool*)option->value = true;
		goto skipped;
	}

	if (context->value != NULL) {
		value = context->value;
		context->value = NULL;
	} else if (context->argc > 1) {
		value = *(++(context->argv));
		context->argc--;
	}

	if (value == NULL) {
		argparse_error(option, "requires a value");
	}

	switch (option->type) {
		case ARGPARSE_OPTION_STRING:
			*(const char**)option->value = value;
			break;
		case ARGPARSE_OPTION_I8:
			argparse_parse_i8(option, value);
			break;
		case ARGPARSE_OPTION_I16:
			argparse_parse_i16(option, value);
			break;
		case ARGPARSE_OPTION_I32:
			argparse_parse_i32(option, value);
			break;
		case ARGPARSE_OPTION_I64:
			argparse_parse_i64(option, value);
			break;
		case ARGPARSE_OPTION_ISIZE:
			argparse_parse_isize(option, value);
			break;
		case ARGPARSE_OPTION_U8:
			argparse_parse_u8(option, value);
			break;
		case ARGPARSE_OPTION_U16:
			argparse_parse_u16(option, value);
			break;
		case ARGPARSE_OPTION_U32:
			argparse_parse_u32(option, value);
			break;
		case ARGPARSE_OPTION_U64:
			argparse_parse_u64(option, value);
			break;
		case ARGPARSE_OPTION_USIZE:
			argparse_parse_usize(option, value);
			break;
		case ARGPARSE_OPTION_F32:
			argparse_parse_f32(option, value);
			break;
		case ARGPARSE_OPTION_F64:
			argparse_parse_f64(option, value);
			break;
		case ARGPARSE_OPTION_REAL:
			argparse_parse_real(option, value);
			break;
		default: break;
	}

skipped:
	if (option->callback != NULL) {
		option->callback(option, value);
	}
}

static inline
bool _argparse_parse_short_option(struct ArgparseContext* context) {
	const struct ArgparseOption* options = context->argparse->options;
	for (; options->type != ARGPARSE_OPTION_END; options++) {
		if (options->type == ARGPARSE_OPTION_GROUP) continue;
		if (options->short_name != *context->value) continue;
		context->value = (context->value[1] != '\0')
			? context->value + 1 : NULL;

		_argparse_parse_option_value(context, options);
		return true;
	}
	return false;
}

static inline
bool _argparse_parse_long_option(struct ArgparseContext* context) {
	const struct ArgparseOption* options = context->argparse->options;
	for (; options->type != ARGPARSE_OPTION_END; options++) {
		if (options->type == ARGPARSE_OPTION_GROUP) continue;
		if (options->long_name == NULL) continue;

		const char* name = context->argv[0] + 2;
		const char* prefix = options->long_name;
		while (*prefix != '\0' && *name == *prefix) {
			name++; prefix++;
		}

		if (*prefix != '\0') continue;
		if (*name != '\0' && *name != '=') continue;

		if (*name != '\0' && (options->value == NULL
			|| options->type == ARGPARSE_OPTION_BOOL
		 	|| options->type == ARGPARSE_OPTION_HELP)) {
			argparse_error(options, "takes no value");
		}

		if (*name != '\0') context->value = name + 1;
		else context->value = NULL;

		_argparse_parse_option_value(context, options);
		return true;
	}
	return false;
}

int argparse_parse(struct Argparse* argparse,
	int argc, const char* argv[])
{
	struct ArgparseContext context;
	memset(&context, 0, sizeof(context));
	context.argparse = argparse;
	context.argc = argc - 1;
	context.argv = argv + 1;
	context.output = argv;

	_argparse_validate_options(argparse->options);
	if (context.argc < 0) return 0;

	for (; context.argc != 0; context.argc--, context.argv++) {
		const char* arg = context.argv[0];

		if (arg[0] != '-' || arg[1] == '\0') {
			if (argparse->flags & ARGPARSE_STOP_AT_NON_OPTION)
				goto end;

			context.output[context.index++] = context.argv[0];
			continue;
		}

		if (arg[1] != '-') {
			context.value = arg + 1;
			while (context.value != NULL) {
				if NOT(_argparse_parse_short_option(&context))
					goto unknown;
			}
			continue;
		}

		if (arg[2] == '\0') {
			context.argc--;
			context.argv++;
			break;
		}

		if NOT(_argparse_parse_long_option(&context))
			goto unknown;
		continue;

unknown:
		if (argparse->flags & ARGPARSE_IGNORE_UNKNOWN_ARGS) {
			context.output[context.index++] = context.argv[0];
			continue;
		}

		fprintf(stderr, "Error: unknown option `%s`\n",
			context.argv[0]);

		argparse_help(argparse);
		exit(EXIT_FAILURE);
	}

end:
	memmove(context.output + context.index, context.argv,
		context.argc * sizeof(*context.output));

	context.output[context.index + context.argc] = NULL;
	return context.index + context.argc;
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
			case ARGPARSE_OPTION_CUSTOM:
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
			case ARGPARSE_OPTION_CUSTOM:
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

		fprintf(stdout, "%*s%s\n", MAX((int)padding + 2, 2), "",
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