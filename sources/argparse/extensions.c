#include "extensions.h"

#include <errno.h>
#include <inttypes.h>
#include <stdlib.h>

/* TODO: parse comma-separated strings */
void argparse_parse_array_strings(
	const struct ArgparseOption* option, const char* value)
{
	Array* array = (Array*)option->value;
	STRING_BUFFER_RAW(value, buffer, array->element_size);
	TRY_OR_ERROR(array_append(array, buffer),
		exit(EXIT_FAILURE));
}

/* TODO: parse optional ranges like 0-10 */
void argparse_parse_array_usize_range(
	const struct ArgparseOption* option, const char* value)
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
		number > USIZE_MAX);

	if NOT(is_within_range) {
		argparse_error(option, "expects a positive integer value");
	}

	usize element = USIZE(number);
	Array* array = (Array*)option->value;
	TRY_OR_ERROR(array_append(array, &element),
		exit(EXIT_FAILURE));
}