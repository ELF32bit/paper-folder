#include "from_obj.h"

int command_from_obj(int argc, const char* argv[]) {
	struct CommandFromOBJArgs args;
	command_from_obj_args_default(&args);

	const char* usage[] = {
		"\n" INDENT EXECUTABLE
			" from-obj [options]",
		NULL,
	};

	struct argparse_option options[] = {
		OPT_GROUP(ANSI_COLOR_BOLD "Options" ANSI_COLOR_RESET ":"),

		OPT_STRING('o', "output", &args.output,
			"path to the FOLD destination",
			NULL, 0, 0),

		OPT_FLOAT('s', "scale", &args.scale,
			"scale coordinates (default: 1.0)",
			NULL, 0, 0),

		OPT_BOOLEAN('S', "sort_objects", &args.sort_objects,
			"sort frames by title",
			NULL, 0, 0),

		OPT_GROUP(ANSI_COLOR_BOLD "Compatibility Options" ANSI_COLOR_RESET ":"),

		OPT_BOOLEAN(0, "disable_objects", &args.disable_objects,
			"omit frame objects",
			NULL, 0, 0),

		OPT_BOOLEAN(0, "disable_groups", &args.disable_groups,
			"omit frame groups",
			NULL, 0, 0),

		OPT_BOOLEAN(0, "disable_colors", &args.disable_colors,
			"omit vertex R|G|B (72 bit)",
			NULL, 0, 0),

		OPT_BOOLEAN(0, "enable_weights", &args.enable_weights,
			"read vertex RGB (24 bit)",
			NULL, 0, 0),

		OPT_BOOLEAN(0, "disable_textures", &args.disable_textures,
			"omit texture coordinates",
			NULL, 0, 0),

		OPT_BOOLEAN(0, "disable_normals", &args.disable_normals,
			"omit normals",
			NULL, 0, 0),

		OPT_BOOLEAN(0, "disable_materials", &args.disable_materials,
			"omit materials",
			NULL, 0, 0),

		OPT_BOOLEAN(0, "disable_lines", &args.disable_lines,
			"omit lines",
			NULL, 0, 0),

		OPT_BOOLEAN(0, "disable_faces", &args.disable_faces,
			"omit faces",
			NULL, 0, 0),

		OPT_BOOLEAN(0, "disable_comments", &args.disable_comments,
			"omit comments",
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
	Error result = execute_from_obj(&args);

	return IS_ERROR(result)
		? EXIT_FAILURE : EXIT_SUCCESS;
}