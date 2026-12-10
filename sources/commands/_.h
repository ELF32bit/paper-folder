#ifndef COMMANDS_ARGPARSE_EXTENSIONS_H
#define COMMANDS_ARGPARSE_EXTENSIONS_H

#include "argparse.h"

#include "collections/array.h"
#include "collections/string.h"

#include <string.h>

static inline
int _argparse_parse_double(struct argparse* self,
	const struct argparse_option* option)
{
	const char* string = *(const char**)option->value;
	if (string == NULL) return OK;

	char* end = NULL;
	double number = strtod(string, &end);
	if (end == string || *end != '\0') {
		return ERROR;
	}

	*(double*)option->data = number;
	return OK;
}

static inline
int _argparse_parse_usize(struct argparse* self,
	const struct argparse_option* option)
{
	const char* string = *(const char**)option->value;
	if (string == NULL) return OK;

	if (string[0] == '-') {
		return ERROR;
	}

	char* end = NULL;
	unsigned long long number = strtoull(string, &end, 10);
	if (end == string || *end != '\0' || number > USIZE_MAX) {
		return ERROR;
	}

	*(usize*)option->data = (usize)number;
	return OK;
}

static inline
int _argparse_append_int(struct argparse* self,
	const struct argparse_option* option)
{
	(void)self;
	TRY(array_append((Array*)option->data, option->value));
	return OK;
}

static inline
int _argparse_append_string(struct argparse* self,
	const struct argparse_option* option)
{
	(void)self;
	STRING_CREATE_FROM_RAW(string, *(const char**)option->value);
	TRY(array_append((Array*)option->data, &string));
	return OK;
}

#endif /* COMMANDS_ARGPARSE_EXTENSIONS_H */