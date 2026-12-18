#ifndef ARGPARSE_H
#define ARGPARSE_H

#include "definitions/types.h"

#define ARGPARSE_INDENT "  "

struct Argparse;
struct ArgparseOption;

typedef void ArgparseOptionFunction(
	const struct ArgparseOption* option,
		const char* value);

enum ArgparseFlag {
	ARGPARSE_STOP_AT_NON_OPTION = 1,
	ARGPARSE_IGNORE_UNKNOWN_ARGS = 2
};

enum ArgparseOptionType {
	ARGPARSE_OPTION_END = 0,

	ARGPARSE_OPTION_HELP,
	ARGPARSE_OPTION_GROUP,
	ARGPARSE_OPTION_CUSTOM,
	ARGPARSE_OPTION_STRING,
	ARGPARSE_OPTION_BOOL,

	ARGPARSE_OPTION_I8,
	ARGPARSE_OPTION_I16,
	ARGPARSE_OPTION_I32,
	ARGPARSE_OPTION_I64,
	ARGPARSE_OPTION_ISIZE,

	ARGPARSE_OPTION_U8,
	ARGPARSE_OPTION_U16,
	ARGPARSE_OPTION_U32,
	ARGPARSE_OPTION_U64,
	ARGPARSE_OPTION_USIZE,

	ARGPARSE_OPTION_F32,
	ARGPARSE_OPTION_F64,
	ARGPARSE_OPTION_REAL,
};

ArgparseOptionFunction argparse_parse_i8;
ArgparseOptionFunction argparse_parse_i16;
ArgparseOptionFunction argparse_parse_i32;
ArgparseOptionFunction argparse_parse_i64;
ArgparseOptionFunction argparse_parse_isize;

ArgparseOptionFunction argparse_parse_u8;
ArgparseOptionFunction argparse_parse_u16;
ArgparseOptionFunction argparse_parse_u32;
ArgparseOptionFunction argparse_parse_u64;
ArgparseOptionFunction argparse_parse_usize;

ArgparseOptionFunction argparse_parse_f32;
ArgparseOptionFunction argparse_parse_f64;
ArgparseOptionFunction argparse_parse_real;

struct ArgparseOption {
	enum ArgparseOptionType type;
	ArgparseOptionFunction* callback;
	char short_name;
	const char* long_name;
	const char* help;
	void* value;
};

struct Argparse {
	const struct ArgparseOption* options;
	const char* usage;
	const char* description;
	const char* epilog;
	int flags;
};

#define OPTION_END \
	{ ARGPARSE_OPTION_END, NULL, 0, NULL, NULL, NULL }

#define OPTION_HELP \
	{ ARGPARSE_OPTION_HELP, NULL, 'h', "help", \
		"show this help message and exit", NULL }

#define OPTION_GROUP(title) \
	{ ARGPARSE_OPTION_GROUP, NULL, 0, NULL, title, NULL }

#define OPTION_STRING(short_name, long_name, target, help) \
	{ ARGPARSE_OPTION_STRING, NULL, short_name, long_name, help, target }

#define OPTION_BOOL(short_name, long_name, target, help) \
	{ ARGPARSE_OPTION_BOOL, NULL, short_name, long_name, help, target }

#define OPTION_I8(short_name, long_name, target, help) \
	{ ARGPARSE_OPTION_I8, NULL, short_name, long_name, help, target }

#define OPTION_I16(short_name, long_name, target, help) \
	{ ARGPARSE_OPTION_I16, NULL, short_name, long_name, help, target }

#define OPTION_I32(short_name, long_name, target, help) \
	{ ARGPARSE_OPTION_I32, NULL, short_name, long_name, help, target }

#define OPTION_I64(short_name, long_name, target, help) \
	{ ARGPARSE_OPTION_I64, NULL, short_name, long_name, help, target }

#define OPTION_ISIZE(short_name, long_name, target, help) \
	{ ARGPARSE_OPTION_ISIZE, NULL, short_name, long_name, help, target }

#define OPTION_U8(short_name, long_name, target, help) \
	{ ARGPARSE_OPTION_U8, NULL, short_name, long_name, help, target }

#define OPTION_U16(short_name, long_name, target, help) \
	{ ARGPARSE_OPTION_U16, NULL, short_name, long_name, help, target }

#define OPTION_U32(short_name, long_name, target, help) \
	{ ARGPARSE_OPTION_U32, NULL, short_name, long_name, help, target }

#define OPTION_U64(short_name, long_name, target, help) \
	{ ARGPARSE_OPTION_U64, NULL, short_name, long_name, help, target }

#define OPTION_USIZE(short_name, long_name, target, help) \
	{ ARGPARSE_OPTION_USIZE, NULL, short_name, long_name, help, target }

#define OPTION_F32(short_name, long_name, target, help) \
	{ ARGPARSE_OPTION_F32, NULL, short_name, long_name, help, target }

#define OPTION_F64(short_name, long_name, target, help) \
	{ ARGPARSE_OPTION_F64, NULL, short_name, long_name, help, target }

#define OPTION_REAL(short_name, long_name, target, help) \
	{ ARGPARSE_OPTION_REAL, NULL, short_name, long_name, help, target }

void argparse_create(struct Argparse* argparse,
	const struct ArgparseOption* options, int flags);

static inline
void argparse_describe(struct Argparse* argparse,
	const char* usage, const char* description,
	const char* epilog)
{
	argparse->usage = usage;
	argparse->description = description;
	argparse->epilog = epilog;
}

int argparse_parse(struct Argparse* argparse,
	int argc, const char* argv[]);

void argparse_help(const struct Argparse* argparse);
void argparse_error(const struct ArgparseOption* option,
	const char* reason);

#endif /* ARGPARSE_H */