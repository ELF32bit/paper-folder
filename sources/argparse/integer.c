#include "argparse.h"

#include <errno.h>
#include <inttypes.h>

static inline
intmax_t _argparse_parse_signed(
	const struct ArgparseOption* option, const char* value,
		intmax_t min, intmax_t max)
{
	errno = 0;
	char* ending = NULL;
	intmax_t number = strtoimax(value, &ending, 10);
	bool is_valid = NOT(ending == value || *ending != '\0');
	bool is_within_range = is_valid && NOT(errno != 0 ||
		number < min || number > max);

	if NOT(is_within_range) {
		argparse_error(option, "expects an integer value");
	}

	return number;
}

static inline
uintmax_t _argparse_parse_unsigned(
	const struct ArgparseOption* option, const char* value,
		uintmax_t max)
{
	const char* cursor = value;
	while (*cursor == ' ' || *cursor == '\t') {
		cursor++;
	}
	if (*cursor == '-') {
		argparse_error(option, "expects a positive integer value");
	}

	errno = 0;
	char* ending = NULL;
	uintmax_t number = strtoumax(value, &ending, 10);
	bool is_valid = NOT(ending == value || *ending != '\0');
	bool is_within_range = is_valid && NOT(errno != 0 ||
		number > max);

	if NOT(is_within_range) {
		argparse_error(option, "expects a positive integer value");
	}

	return number;
}

#define GENERATE(type, TYPE, suffix, ...) \
void argparse_parse_##type( \
	const struct ArgparseOption* option, const char* value) \
{ \
	*(type*)option->value = TYPE(_argparse_parse_##suffix( \
		option, value, __VA_ARGS__)); \
}

GENERATE(i8, I8, signed, I8_MIN, I8_MAX)
GENERATE(i16, I16, signed, I16_MIN, I16_MAX)
GENERATE(i32, I32, signed, I32_MIN, I32_MAX)
GENERATE(i64, I64, signed, I64_MIN, I64_MAX)
GENERATE(isize, ISIZE, signed, ISIZE_MIN, ISIZE_MAX)

GENERATE(u8, U8, unsigned, U8_MAX)
GENERATE(u16, U16, unsigned, U16_MAX)
GENERATE(u32, U32, unsigned, U32_MAX)
GENERATE(u64, U64, unsigned, U64_MAX)
GENERATE(usize, USIZE, unsigned, USIZE_MAX)