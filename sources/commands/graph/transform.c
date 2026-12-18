#include "transform.h"

int command_transform(int argc, const char* argv[]) {
	struct CommandTransformArgs args;
	command_transform_args_default(&args);
	array_create(&args.frames, sizeof(usize));

	struct ArgparseOption options[] = {
		OPTION_GROUP("Options"),

		OPTION_STRING('o', "output", &args.output,
			"path to the FOLD destination"),

		OPTION_ARRAY_USIZE_RANGE('f', "frames", &args.frames,
			"frame range (dash-separated)"),

		OPTION_GROUP("Coordinates"),

		OPTION_BOOL(0, "two-dimensional", &args.two_dimensional,
			"project coordinates to 2D"),

		OPTION_BOOL(0, "three-dimensional", &args.three_dimensional,
			"embed coordinates in 3D"),

		OPTION_GROUP("Transform"),

		OPTION_REAL(0, "tx", &args.tx,
			"translate along x-axis (default: 0.0)"),

		OPTION_REAL(0, "ty", &args.ty,
			"translate along y-axis (default: 0.0)"),

		OPTION_REAL(0, "tz", &args.tz,
			"translate along z-axis (default: 0.0)"),

		OPTION_REAL(0, "rx", &args.rx,
			"rotate around x-axis (default: 0.0)"),

		OPTION_REAL(0, "ry", &args.ry,
			"rotate around y-axis (default: 0.0)"),

		OPTION_REAL(0, "rz", &args.rz,
			"rotate around z-axis (default: 0.0)"),

		OPTION_REAL(0, "sx", &args.sx,
			"scale along x-axis (default: 1.0)"),

		OPTION_REAL(0, "sy", &args.sy,
			"scale along y-axis (default: 1.0)"),

		OPTION_REAL(0, "sz", &args.sz,
			"scale along z-axis (default: 1.0)"),

		OPTION_GROUP("Other Options"),
		OPTION_HELP,
		OPTION_END
	};

	struct Argparse argparse;
	argparse_create(&argparse, options, 0);

	argparse_describe(&argparse,
		EXECUTABLE " transform <input> [options]",
		"Transforms FOLD frame graph coordinates.",
		NULL);

	argc = argparse_parse(&argparse, argc, argv);
	if (argc > 1) {
		fprintf(stderr, TOO_MANY_ARGUMENTS_ERROR);

		array_destroy(&args.frames);
		return EXIT_FAILURE;
	}

	args.input = (argc == 1) ? argv[0] : NULL;
	Error result = execute_triangulate(&args);

	array_destroy(&args.frames);
	return IS_ERROR(result)
		? EXIT_FAILURE : EXIT_SUCCESS;
}