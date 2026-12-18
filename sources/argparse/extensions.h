#ifndef ARGPARSE_EXTENSIONS_H
#define ARGPARSE_EXTENSIONS_H

#include "argparse.h"

#include "collections/array.h"
#include "collections/string.h"

ArgparseOptionFunction argparse_parse_array_strings;
ArgparseOptionFunction argparse_parse_array_usize_range;

#define OPTION_ARRAY_STRINGS(short_name, long_name, target, help) \
	{ ARGPARSE_OPTION_CUSTOM, argparse_parse_array_strings, \
		short_name, long_name, help, target }

#define OPTION_ARRAY_USIZE_RANGE(short_name, long_name, target, help) \
	{ ARGPARSE_OPTION_CUSTOM, argparse_parse_array_usize_range, \
		short_name, long_name, help, target }

#endif /* ARGPARSE_EXTENSIONS_H */