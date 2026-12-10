#ifndef COMMANDS_ALL_H
#define COMMANDS_ALL_H

#include <stdlib.h>
#include "_.h"

#include "definitions/types.h"
#include "definitions/colors.h"

#include "fold_specification/file.h"

#define EXECUTABLE "paper-folder"

#define INDENT "    "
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

/* Experimental */
CommandFunction command_generate;

/* Graph Commands */
CommandFunction command_convert2D;
CommandFunction command_convert3D;
CommandFunction command_transform2D;
CommandFunction command_transform3D;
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

/* Inspection Commands */
CommandFunction command_describe;
CommandFunction command_validate;
CommandFunction command_annotate;

static const struct Command commands[] = {
	{
		"Experimental",
			"generate", "locally flat-foldable crease pattern",
				command_generate
	},
	{
		"Graph Commands",
			"convert2D", "WORK IN PROGRESS",
				NULL
	},
	{
		"Graph Commands",
			"convert3D", "WORK IN PROGRESS",
				NULL
	},
	{
		"Graph Commands",
			"transform2D", "WORK IN PROGRESS",
				NULL
	},
	{
		"Graph Commands",
			"transform3D", "WORK IN PROGRESS",
				NULL
	},
	{
		"Graph Commands",
			"triangulate", "WORK IN PROGRESS",
				NULL
	},
	{
		"Graph Commands",
			"clear", "clear graph arrays",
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
		"Inspection Commands",
			"describe", "describe FOLD file",
				command_describe
	},
	{
		"Inspection Commands",
			"validate", "validate FOLD file",
				command_validate
	},
	{
		"Inspection Commands",
			"annotate", "annotate FOLD file",
				command_annotate
	},
};

#endif /* COMMANDS_ALL_H */