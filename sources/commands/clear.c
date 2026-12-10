#include "clear.h"

int command_clear(int argc, const char* argv[]) {
	struct CommandClearArgs args;
	command_clear_args_default(&args);
	array_create(&args.frames, sizeof(int));

	const char* usage[] = {
		"\n" INDENT EXECUTABLE
			" clear [options]",
		NULL,
	};

	int _;
	struct argparse_option options[] = {
		OPT_GROUP(ANSI_COLOR_BOLD "Options" ANSI_COLOR_RESET ":"),

		OPT_STRING('o', "output", &args.output,
			"path to the FOLD destination",
			NULL, 0, 0),

		OPT_INTEGER('f', "frame", &_,
			"FOLD frames (multiple)",
			_argparse_append_int, ISIZE(&args.frames), 0),

		OPT_GROUP(ANSI_COLOR_BOLD "Vertices Arrays" ANSI_COLOR_RESET ":"),

		OPT_BOOLEAN(0, "VC", &args.VC,
			"clear vertices coordinates",
			NULL, 0, 0),

		OPT_BOOLEAN(0, "VE", &args.VE,
			"clear vertices edges",
			NULL, 0, 0),

		OPT_BOOLEAN(0, "VF", &args.VF,
			"clear vertices faces",
			NULL, 0, 0),

		OPT_GROUP(ANSI_COLOR_BOLD "Vertices Extensions" ANSI_COLOR_RESET ":"),

		OPT_BOOLEAN(0, "VP", &args.VP,
			"clear vertices paint",
			NULL, 0, 0),

		OPT_GROUP(ANSI_COLOR_BOLD "Edges Arrays" ANSI_COLOR_RESET ":"),

		OPT_BOOLEAN(0, "EV", &args.EV,
			"clear edges vertices",
			NULL, 0, 0),
		OPT_BOOLEAN(0, "EF", &args.EF,
			"clear edges faces",
			NULL, 0, 0),

		OPT_BOOLEAN(0, "EA", &args.EA,
			"clear edges assignments",
			NULL, 0, 0),

		OPT_BOOLEAN(0, "EFA", &args.EFA,
			"clear edges fold angles",
			NULL, 0, 0),

		OPT_BOOLEAN(0, "EL", &args.EL,
			"clear edges lengths",
			NULL, 0, 0),

		OPT_BOOLEAN(0, "EO", &args.EO,
			"clear edges orders",
			NULL, 0, 0),

		OPT_GROUP(ANSI_COLOR_BOLD "Faces Arrays" ANSI_COLOR_RESET ":"),

		OPT_BOOLEAN(0, "FV", &args.FV,
			"clear faces vertices",
			NULL, 0, 0),

		OPT_BOOLEAN(0, "FE", &args.FE,
			"clear faces edges",
			NULL, 0, 0),

		OPT_BOOLEAN(0, "FF", &args.FF,
			"clear faces faces",
			NULL, 0, 0),

		OPT_BOOLEAN(0, "FO", &args.FO,
			"clear faces orders",
			NULL, 0, 0),

		OPT_GROUP(ANSI_COLOR_BOLD "Faces Extensions" ANSI_COLOR_RESET ":"),

		OPT_BOOLEAN(0, "FT", &args.FT,
			"clear faces texture",
			NULL, 0, 0),

		OPT_BOOLEAN(0, "FT2", &args.FT2,
			"clear faces second texture",
			NULL, 0, 0),

		OPT_BOOLEAN(0, "FN", &args.FN,
			"clear faces normals",
			NULL, 0, 0),

		OPT_BOOLEAN(0, "FM", &args.FM,
			"clear faces materials",
			NULL, 0, 0),

		OPT_GROUP(ANSI_COLOR_BOLD "Extensions Arrays" ANSI_COLOR_RESET ":"),

		OPT_BOOLEAN(0, "PC", &args.PC,
			"clear paints colors",
			NULL, 0, 0),

		OPT_BOOLEAN(0, "TC", &args.TC,
			"clear uvs coordinates",
			NULL, 0, 0),

		OPT_BOOLEAN(0, "T2C", &args.T2C,
			"clear uv2s coordinates",
			NULL, 0, 0),

		OPT_BOOLEAN(0, "NC", &args.NC,
			"clear normals coordinates",
			NULL, 0, 0),

		OPT_BOOLEAN(0, "MN", &args.MN,
			"clear materials name",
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

		array_destroy(&args.frames);
		return EXIT_FAILURE;
	}

	args.input = (argc == 1) ? argv[0] : NULL;
	Error result = execute_clear(&args);

	array_destroy(&args.frames);
	return IS_ERROR(result)
		? EXIT_FAILURE : EXIT_SUCCESS;
}