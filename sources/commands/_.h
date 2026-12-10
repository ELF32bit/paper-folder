#ifndef ARGPARSE_EXTENSIONS_H
#define ARGPARSE_EXTENSIONS_H

/* TODO: move into thirdparty */
#include "argparse.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <errno.h>
#include <inttypes.h>
#include <math.h>

#include "definitions/types.h"
#include "definitions/colors.h"

#include "collections/array.h"
#include "collections/string.h"

#define OPTION_GROUP(name) \
	OPT_GROUP(ANSI_COLOR_BOLD name ANSI_COLOR_RESET ":")

#define OPTION_STRING(short_name, long_name, target, help) \
	OPT_STRING(short_name, long_name, target, help, NULL, 0, 0)

#define OPTION_HELP OPT_HELP
#define OPTION_END OPT_END

/* ========================================================================= */
/* Bool                                                                      */
/* ========================================================================= */

#define OPTION_BOOL(short_name, long_name, target, help) \
	OPT_BOOLEAN(short_name, long_name, &_argparse_bool, help, \
		_argparse_parse_bool, ISIZE(target), 0)

static inline
int _argparse_parse_bool(struct argparse* self,
	const struct argparse_option* option)
{
	(void)self;
	if (option->data != 0) {
		*(bool*)option->data =
			BOOL(*(int*)option->value);
	}
	return OK;
}

/* ========================================================================= */
/* Integer                                                                   */
/* ========================================================================= */

#define OPTION_ISIZE(short_name, long_name, target, help) \
	OPT_STRING(short_name, long_name, &_argparse_string, help, \
		_argparse_parse_isize, ISIZE(target), 0)

#define OPTION_USIZE(short_name, long_name, target, help) \
	OPT_STRING(short_name, long_name, &_argparse_string, help, \
		_argparse_parse_usize, ISIZE(target), 0)

static inline
void _argparse_exit_with_integer_error(
	const struct argparse_option* option)
{
	if (option->long_name) {
		fprintf(stderr,
			"error: option `--%s` expects an integer value\n",
				option->long_name);
	} else if (option->short_name) {
		fprintf(stderr,
			"error: option `-%c` expects an integer value\n",
				option->short_name);
	}
	exit(EXIT_FAILURE);
}

static inline
void _argparse_exit_with_positive_integer_error(
	const struct argparse_option* option)
{
	if (option->long_name) {
		fprintf(stderr,
			"error: option `--%s` expects a positive integer value\n",
				option->long_name);
	} else if (option->short_name) {
		fprintf(stderr,
			"error: option `-%c` expects a positive integer value\n",
				option->short_name);
	}
	exit(EXIT_FAILURE);
}

static inline
int _argparse_parse_isize(struct argparse* self,
	const struct argparse_option* option)
{
	const char* string = *(const char**)option->value;
	if (string == NULL) return OK;
	(void)self;

	errno = 0;
	char* ending = NULL;
	intmax_t number = strtoimax(string, &ending, 10);
	bool is_valid = NOT(ending == string || *ending != '\0');
	bool is_within_range = is_valid && NOT(errno != 0 ||
		number < ISIZE_MIN || number > ISIZE_MAX);

	if NOT(is_within_range) {
		_argparse_exit_with_integer_error(option);
	}

	*(isize*)option->data = ISIZE(number);
	return OK;
}

static inline
int _argparse_parse_usize(struct argparse* self,
	const struct argparse_option* option)
{
	const char* string = *(const char**)option->value;
	if (string == NULL) return OK;
	(void)self;

	errno = 0;
	char* ending = NULL;
	uintmax_t number = strtoumax(string, &ending, 10);
	bool is_valid = NOT(ending == string || *ending != '\0');
	bool is_within_range = is_valid && NOT(errno != 0 ||
		number > USIZE_MAX);

	if NOT(is_within_range) {
		_argparse_exit_with_positive_integer_error(option);
	}

	*(usize*)option->data = USIZE(number);
	return OK;
}

/* ========================================================================= */
/* Float                                                                     */
/* ========================================================================= */

#define OPTION_F32(short_name, long_name, target, help) \
	OPT_STRING(short_name, long_name, &_argparse_string, help, \
		_argparse_parse_float, ISIZE(target), 0)

#define OPTION_F64(short_name, long_name, target, help) \
	OPT_STRING(short_name, long_name, &_argparse_string, help, \
		_argparse_parse_double, ISIZE(target), 0)

#define OPTION_REAL(short_name, long_name, target, help) \
	OPT_STRING(short_name, long_name, &_argparse_string, help, \
		_argparse_parse_real, ISIZE(target), 0)

static inline
void _argparse_exit_with_numerical_error(
	const struct argparse_option* option)
{
	if (option->long_name) {
		fprintf(stderr,
			"error: option `--%s` expects a numerical value\n",
				option->long_name);
	} else if (option->short_name) {
		fprintf(stderr,
			"error: option `-%c` expects a numerical value\n",
				option->short_name);
	}
	exit(EXIT_FAILURE);
}

static inline
int _argparse_parse_float(struct argparse* self,
	const struct argparse_option* option)
{
	const char* string = *(const char**)option->value;
	if (string == NULL) return OK;
	(void)self;

	errno = 0;
	char* ending = NULL;
	float number = strtof(string, &ending);
	bool is_valid = NOT(ending == string || *ending != '\0');
	bool is_within_range = is_valid && NOT(errno == ERANGE ||
		NOT(isfinite(number)));

	if NOT(is_within_range) {
		_argparse_exit_with_numerical_error(option);
	}

	*(float*)option->data = number;
	return OK;
}

static inline
int _argparse_parse_double(struct argparse* self,
	const struct argparse_option* option)
{
	const char* string = *(const char**)option->value;
	if (string == NULL) return OK;
	(void)self;

	errno = 0;
	char* ending = NULL;
	double number = strtod(string, &ending);
	bool is_valid = NOT(ending == string || *ending != '\0');
	bool is_within_range = is_valid && NOT(errno == ERANGE ||
		NOT(isfinite(number)));

	if NOT(is_within_range) {
		_argparse_exit_with_numerical_error(option);
	}

	*(double*)option->data = number;
	return OK;
}

static inline
int _argparse_parse_long_double(struct argparse* self,
	const struct argparse_option* option)
{
	const char* string = *(const char**)option->value;
	if (string == NULL) return OK;
	(void)self;

	errno = 0;
	char* ending = NULL;
	long double number = strtold(string, &ending);
	bool is_valid = NOT(ending == string || *ending != '\0');
	bool is_within_range = is_valid && NOT(errno == ERANGE ||
		NOT(isfinite(number)));

	if NOT(is_within_range) {
		_argparse_exit_with_numerical_error(option);
	}

	*(long double*)option->data = number;
	return OK;
}

static inline
int _argparse_parse_real(struct argparse* self,
	const struct argparse_option* option)
{
	if (sizeof(real) == sizeof(float)) {
		return _argparse_parse_float(self, option);
	} else if (sizeof(real) == sizeof(double)) {
		return _argparse_parse_double(self, option);
	} else if (sizeof(real) == sizeof(long double)) {
		return _argparse_parse_long_double(self, option);
	} else return ERROR;
}

/* ========================================================================= */
/* Extensions                                                                */
/* ========================================================================= */

#define OPTION_ARRAY_STRING(short_name, long_name, target, help) \
	OPT_STRING(short_name, long_name, &_argparse_string, help, \
		_argparse_parse_array_string, ISIZE(target), 0)

#define OPTION_ARRAY_USIZE(short_name, long_name, target, help) \
	OPT_STRING(short_name, long_name, &_argparse_string, help, \
		_argparse_parse_array_usize, ISIZE(target), 0)

static inline
int _argparse_parse_array_string(struct argparse* self,
	const struct argparse_option* option)
{
	const char* string = *(const char**)option->value;
	if (string == NULL) return OK;
	(void)self;

	STRING_BUFFER_RAW(string, buffer,
		((Array*)option->data)->element_size);

	TRY_OR_ERROR(
		array_append((Array*)option->data, buffer),
			exit(EXIT_FAILURE));

	return OK;
}

static inline
int _argparse_parse_array_usize(struct argparse* self,
	const struct argparse_option* option)
{
	const char* string = *(const char**)option->value;
	if (string == NULL) return OK;
	(void)self;

	errno = 0;
	char* ending = NULL;
	uintmax_t number = strtoumax(string, &ending, 10);
	bool is_valid = NOT(ending == string || *ending != '\0');
	bool is_within_range = is_valid && NOT(errno != 0 ||
		number > USIZE_MAX);

	if NOT(is_within_range) {
		_argparse_exit_with_positive_integer_error(option);
	}

	usize element = USIZE(number);
	TRY_OR_ERROR(
		array_append((Array*)option->data, &element),
			exit(EXIT_FAILURE));

	return OK;
}

#endif /* ARGPARSE_EXTENSIONS_H */