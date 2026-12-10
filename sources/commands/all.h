#ifndef COMMANDS_ALL_H
#define COMMANDS_ALL_H

#include <stdio.h>
#include "_.h"

#define INDENT "    "
#define EXECUTABLE "paper-folder"

#define USAGE_PREFIX "\n" \
	INDENT EXECUTABLE " "

#define DESCRIPTION_PREFIX "\n" \
	ANSI_COLOR_BOLD "Description" ANSI_COLOR_RESET ":\n" \
		INDENT

#define HELP_DESCRIPTION_MARGIN \
	((int)(25 - (sizeof(INDENT) - 1)))

#define TOO_MANY_ARGUMENTS_ERROR \
	"error: too many arguments\n"

typedef int CommandFunction(int argc, const char* argv[]);

struct Command {
	const char* group;
	const char* name;
	const char* description;
	CommandFunction* execute;
};

int execute(int argc, const char* argv[]);

static inline
void _command_all_print_error(const char* error) {
	fprintf(stderr,
		ANSI_COLOR_BOLD ANSI_COLOR_FUCHSIA "ERROR" ANSI_COLOR_RESET ":"
		" " ANSI_COLOR_FUCHSIA "%s" ANSI_COLOR_RESET "\n", error);
}

/* Inspection Commands */
CommandFunction command_describe;
CommandFunction command_validate;
CommandFunction command_annotate;

/* Graph Commands */
CommandFunction command_transform;
CommandFunction command_triangulate;
CommandFunction command_clear;

/* Convert From */
CommandFunction command_from;
CommandFunction command_from_json;
CommandFunction command_from_svg;
CommandFunction command_from_obj;

/* Convert To */
CommandFunction command_to;
CommandFunction command_to_json;
CommandFunction command_to_svg;
CommandFunction command_to_obj;

/* Experimental */
CommandFunction command_generate;

static const struct Command commands[] = {
	{
		"Inspection Commands",
			"describe", "describe file properties",
				command_describe
	},
	{
		"Inspection Commands",
			"validate", "validate file frames",
				command_validate
	},
	{
		"Inspection Commands",
			"annotate", "annotate file",
				command_annotate
	},
	{
		"Graph Commands",
			"transform", "transform coordinates",
				command_transform
	},
	{
		"Graph Commands",
			"triangulate", "triangulate faces",
				command_triangulate
	},
	{
		"Graph Commands",
			"clear", "clear arrays",
				command_clear
	},
	{
		"Conversion From",
			"from", "from FOLD file (pipeable)",
				command_from
	},
	{
		"Conversion From",
			"from-json", "from JSON file to FOLD file",
				command_from_json
	},
	{
		"Conversion From",
			"from-svg", "from SVG file to FOLD file",
				command_from_svg
	},
	{
		"Conversion From",
			"from-obj", "from OBJ file to FOLD file",
				command_from_obj
	},
	{
		"Conversion To",
			"to", "to FOLD file (pipeable)",
				command_to
	},
	{
		"Conversion To",
			"to-json", "from FOLD file to JSON file",
				command_to_json
	},
	{
		"Conversion To",
			"to-svg", "from FOLD file to SVG file",
				command_to_svg
	},
	{
		"Conversion To",
			"to-obj", "from FOLD file to OBJ file",
				command_to_obj
	},
	{
		"Experimental",
			"generate", "locally flat-foldable crease pattern",
				command_generate
	},
};

#endif /* COMMANDS_ALL_H */