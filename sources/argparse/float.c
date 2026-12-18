#include "argparse.h"

#include <stdlib.h>
#include <errno.h>
#include <math.h>

static inline
float _argparse_parse_float(
	const struct ArgparseOption* option, const char* value)
{
	errno = 0;
	char* ending = NULL;
	float number = strtof(value, &ending);
	bool is_valid = NOT(ending == value || *ending != '\0');
	bool is_within_range = is_valid && NOT(errno == ERANGE ||
		NOT(isfinite(number)));

	if NOT(is_within_range) {
		argparse_error(option, "expects a numerical value");
	}

	return number;
}

static inline
double _argparse_parse_double(
	const struct ArgparseOption* option, const char* value)
{
	errno = 0;
	char* ending = NULL;
	double number = strtod(value, &ending);
	bool is_valid = NOT(ending == value || *ending != '\0');
	bool is_within_range = is_valid && NOT(errno == ERANGE ||
		NOT(isfinite(number)));

	if NOT(is_within_range) {
		argparse_error(option, "expects a numerical value");
	}

	return number;
}

static inline
long double _argparse_parse_long_double(
	const struct ArgparseOption* option, const char* value)
{
	errno = 0;
	char* ending = NULL;
	long double number = strtold(value, &ending);
	bool is_valid = NOT(ending == value || *ending != '\0');
	bool is_within_range = is_valid && NOT(errno == ERANGE ||
		NOT(isfinite(number)));

	if NOT(is_within_range) {
		argparse_error(option, "expects a numerical value");
	}

	return number;
}

void argparse_parse_f32(
	const struct ArgparseOption* option, const char* value)
{
	*(f32*)option->value = F32(_argparse_parse_float(option, value));
}

void argparse_parse_f64(
	const struct ArgparseOption* option, const char* value)
{
	*(f64*)option->value = F64(_argparse_parse_double(option, value));
}

void argparse_parse_real(
	const struct ArgparseOption* option, const char* value)
{
	if (sizeof(real) == sizeof(f32)) {
		*(real*)option->value = REAL(_argparse_parse_float(option, value));
	} else if (sizeof(real) == sizeof(f64)) {
		*(real*)option->value = REAL(_argparse_parse_double(option, value));
	} else if (sizeof(real) == sizeof(long double)) {
		*(real*)option->value = REAL(_argparse_parse_long_double(option, value));
	} else *(real*)option->value = REAL(0.0);
}