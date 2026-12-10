#ifndef ARGPARSE_H
#define ARGPARSE_H

#include "extensions.h"

#define ARGPARSE_INDENT "  "

struct Argparse;
struct ArgparseOption;

typedef int ArgparseCallback(struct Argparse* argparse,
	const struct ArgparseOption* option);

enum ArgparseFlag {
	ARGPARSE_STOP_AT_NON_OPTION = 1,
	ARGPARSE_IGNORE_UNKNOWN_ARGS = 2
};

enum ArgparseOptionType {
	ARGPARSE_OPTION_END = 0,

	ARGPARSE_OPTION_GROUP,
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

struct ArgparseOption {
	enum ArgparseOptionType type;
	ArgparseCallback* callback;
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
/*
int argparse_parse(struct Argparse* argparse,
	int argc, const char* argv[]);
*/
void argparse_help(const struct Argparse* argparse);
void argparse_error(const struct ArgparseOption* option,
	const char* reason);

#endif /* ARGPARSE_H */