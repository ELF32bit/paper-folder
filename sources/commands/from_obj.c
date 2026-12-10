#include "from_obj.h"

int command_from_obj(int argc, const char* argv[]) {
	struct CommandFromOBJArgs args;
	command_from_obj_args_default(&args);

	const char* usage[] = {
		USAGE_PREFIX "from-obj <input> [options]",
		NULL,
	};

	int _argparse_bool = 0;
	const char* _argparse_string = NULL;
	struct argparse_option options[] = {
		OPTION_GROUP("Options"),

		OPTION_STRING('o', "output", &args.output,
			"path to the FOLD destination"),

		OPTION_REAL('s', "scale",
			&args.parameters.scale,
			"scale coordinates (default: 1.0)"),

		OPTION_BOOL('S', "sort_objects",
			&args.parameters.sort_objects,
			"sort frames by title"),

		OPTION_GROUP("Compatibility Options"),

		OPTION_BOOL(0, "disable_objects",
			&args.parameters.disable_objects,
			"omit frame objects"),

		OPTION_BOOL(0, "disable_groups",
			&args.parameters.disable_groups,
			"omit frame groups"),

		OPTION_BOOL(0, "disable_colors",
			&args.parameters.disable_colors,
			"omit vertex R|G|B (72 bit)"),

		OPTION_BOOL(0, "enable_weights",
			&args.parameters.enable_weights,
			"read vertex RGB (24 bit)"),

		OPTION_BOOL(0, "disable_textures",
			&args.parameters.disable_textures,
			"omit texture coordinates"),

		OPTION_BOOL(0, "disable_normals",
			&args.parameters.disable_normals,
			"omit normals"),

		OPTION_BOOL(0, "disable_materials",
			&args.parameters.disable_materials,
			"omit materials"),

		OPTION_BOOL(0, "disable_lines",
			&args.parameters.disable_lines,
			"omit lines"),

		OPTION_BOOL(0, "disable_faces",
			&args.parameters.disable_faces,
			"omit faces"),

		OPTION_BOOL(0, "disable_comments",
			&args.parameters.disable_comments,
			"omit comments"),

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
	Error result = execute_from_obj(&args);

	return IS_ERROR(result)
		? EXIT_FAILURE : EXIT_SUCCESS;
}