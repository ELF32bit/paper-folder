#include "clear.h"

int command_clear(int argc, const char* argv[]) {
	struct CommandClearArgs args;
	command_clear_args_default(&args);
	array_create(&args.frames, sizeof(usize));

	const char* usage[] = {
		USAGE_PREFIX "clear <input> [options]",
		NULL,
	};

	int _argparse_bool = 0;
	const char* _argparse_string = NULL;
	struct argparse_option options[] = {
		OPTION_GROUP("Options"),

		OPTION_STRING('o', "output", &args.output,
			"path to the FOLD destination"),

		OPTION_ARRAY_USIZE('f', "frame", &args.frames,
			"FOLD frames (multiple)"),

		OPTION_GROUP("Vertices Arrays"),

		OPTION_BOOL(0, "VC", &args.VC,
			"clear vertices coordinates"),

		OPTION_BOOL(0, "VV", &args.VV,
			"clear vertices vertices"),

		OPTION_BOOL(0, "VE", &args.VE,
			"clear vertices edges"),

		OPTION_BOOL(0, "VF", &args.VF,
			"clear vertices faces"),

		OPTION_GROUP("Vertices Extensions"),

		OPTION_BOOL(0, "VP", &args.VP,
			"clear vertices paint"),

		OPTION_GROUP("Edges Arrays"),

		OPTION_BOOL(0, "EV", &args.EV,
			"clear edges vertices"),

		OPTION_BOOL(0, "EF", &args.EF,
			"clear edges faces"),

		OPTION_BOOL(0, "EA", &args.EA,
			"clear edges assignments"),

		OPTION_BOOL(0, "EFA", &args.EFA,
			"clear edges fold angles"),

		OPTION_BOOL(0, "EL", &args.EL,
			"clear edges lengths"),

		OPTION_BOOL(0, "EO", &args.EO,
			"clear edges orders"),

		OPTION_GROUP("Faces Arrays"),

		OPTION_BOOL(0, "FV", &args.FV,
			"clear faces vertices"),

		OPTION_BOOL(0, "FE", &args.FE,
			"clear faces edges"),

		OPTION_BOOL(0, "FF", &args.FF,
			"clear faces faces"),

		OPTION_BOOL(0, "FO", &args.FO,
			"clear faces orders"),

		OPTION_GROUP("Faces Extensions"),

		OPTION_BOOL(0, "FT", &args.FT,
			"clear faces texture"),

		OPTION_BOOL(0, "FT2", &args.FT2,
			"clear faces second texture"),

		OPTION_BOOL(0, "FN", &args.FN,
			"clear faces normals"),

		OPTION_BOOL(0, "FM", &args.FM,
			"clear faces materials"),

		OPTION_GROUP("Extensions Arrays"),

		OPTION_BOOL(0, "PC", &args.PC,
			"clear paints colors"),

		OPTION_BOOL(0, "TC", &args.TC,
			"clear uvs coordinates"),

		OPTION_BOOL(0, "T2C", &args.T2C,
			"clear uv2s coordinates"),

		OPTION_BOOL(0, "NC", &args.NC,
			"clear normals coordinates"),

		OPTION_BOOL(0, "MN", &args.MN,
			"clear materials name"),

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

		array_destroy(&args.frames);
		return EXIT_FAILURE;
	}

	args.input = (argc == 1) ? argv[0] : NULL;
	Error result = execute_clear(&args);

	array_destroy(&args.frames);
	return IS_ERROR(result)
		? EXIT_FAILURE : EXIT_SUCCESS;
}