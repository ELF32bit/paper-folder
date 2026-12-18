#include "obj.h"

int command_to_obj(int argc, const char* argv[]) {
	struct CommandToOBJArgs args;
	command_to_obj_args_default(&args);

	struct ArgparseOption options[] = {
		OPTION_GROUP("Options"),

		OPTION_STRING('o', "output", &args.output,
			"path to the OBJ destination"),

		OPTION_REAL('s', "scale",
			&args.parameters.scale,
			"scale coordinates (default: 1.0)"),

		OPTION_ISIZE('S', "seed",
			&args.parameters.abstract_seed,
			"seed for abstract graphs (default: 0)"),

		OPTION_GROUP("Compatibility Options"),

		OPTION_BOOL(0, "enable-groups",
			&args.parameters.enable_groups,
			"write frame groups"),

		OPTION_BOOL(0, "disable-colors",
			&args.parameters.disable_colors,
			"omit vertex R,G,B (72 bit)"),

		OPTION_BOOL(0, "enable-weights",
			&args.parameters.enable_weights,
			"write vertex RGB (24 bit)"),

		OPTION_BOOL(0, "disable-textures",
			&args.parameters.disable_textures,
			"omit texture coordinates"),

		OPTION_BOOL(0, "disable-normals",
			&args.parameters.disable_normals,
			"omit normals"),

		OPTION_BOOL(0, "disable-materials",
			&args.parameters.disable_materials,
			"omit materials"),

		OPTION_BOOL(0, "disable-lines",
			&args.parameters.disable_lines,
			"omit lines"),

		OPTION_BOOL(0, "disable-faces",
			&args.parameters.disable_faces,
			"omit faces"),

		OPTION_BOOL(0, "disable-comments",
			&args.parameters.disable_comments,
			"omit comments"),

		OPTION_GROUP("Other Options"),
		OPTION_HELP,
		OPTION_END
	};

	struct Argparse argparse;
	argparse_create(&argparse, options, 0);

	argparse_describe(&argparse,
		EXECUTABLE " to-obj <input> [options]",
		"Renders FOLD frames as OBJ three-dimensional models.\n"
		ARGPARSE_INDENT "Supports vertex colors and fold angle comments.",
		NULL);

	argc = argparse_parse(&argparse, argc, argv);
	if (argc > 1) {
		fprintf(stderr, TOO_MANY_ARGUMENTS_ERROR);
		return EXIT_FAILURE;
	}

	args.input = (argc == 1) ? argv[0] : NULL;
	Error result = execute_to_obj(&args);

	return IS_ERROR(result)
		? EXIT_FAILURE : EXIT_SUCCESS;
}