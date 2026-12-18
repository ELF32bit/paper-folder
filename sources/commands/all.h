#ifndef COMMANDS_ALL_H
#define COMMANDS_ALL_H

#include <stdio.h>
#include <stdlib.h>

#include "argparse/argparse.h"
#include "argparse/extensions.h"
#include "definitions/colors.h"

#define EXECUTABLE "paper-folder"
#define HELP_DESCRIPTION_MARGIN \
	((int)(25 - (sizeof(ARGPARSE_INDENT) - 1)))

#define TOO_MANY_ARGUMENTS_ERROR \
	"Error: too many arguments\n"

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
		ANSI_COLOR_BOLD ANSI_COLOR_FUCHSIA
		"ERROR" ANSI_COLOR_RESET ": "
		ANSI_COLOR_FUCHSIA
		"%s" ANSI_COLOR_RESET "\n",
			error);
}

/* Inspection Commands */
CommandFunction command_describe;
CommandFunction command_validate;
CommandFunction command_annotate;

/* Graph Commands */
CommandFunction command_transform;
CommandFunction command_triangulate;
CommandFunction command_clear;

/* Generation Commands */
CommandFunction command_generate_lff;
CommandFunction command_generate_lff4;
CommandFunction command_generate_lff6;
CommandFunction command_generate_lff8;

/* Convert From */
CommandFunction command_from_fold;
CommandFunction command_from_json;
CommandFunction command_from_svg;
CommandFunction command_from_obj;

/* Convert To */
CommandFunction command_to_fold;
CommandFunction command_to_json;
CommandFunction command_to_svg;
CommandFunction command_to_obj;

static const struct Command commands[] = {
	{
		"Inspection Commands",
			"describe", "describe properties",
				command_describe
	},
	{
		"Inspection Commands",
			"validate", "validate frames",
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
		"Generation Commands",
			"generate-lff", "flat-foldable crease pattern",
				command_generate_lff
	},
	{
		"Generation Commands",
			"generate-lff4", "flat-foldable square grid patterns",
				command_generate_lff4
	},
	/* TODO: remove or keep
	{
		"Generation Commands",
			"generate-lff6", "flat-foldable hexagonal grid patterns",
				command_generate_lff6
	},
	{
		"Generation Commands",
			"generate-lff8", "flat-foldable octogonal grid patterns",
				command_generate_lff8
	},
	*/
	{
		"Conversion From",
			"from", "from FOLD file (pipeable)",
				command_from_fold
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
				command_to_fold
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
};

#endif /* COMMANDS_ALL_H */