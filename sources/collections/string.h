#ifndef COLLECTIONS_STRING_H
#define COLLECTIONS_STRING_H

#include "definitions/types.h"

typedef struct String {
	char* data;
	union {
		usize length;
		usize size;
	};
	bool is_view;
} String;

/* ========================================================================= */
/* Creation & Destruction                                                    */
/* ========================================================================= */

void string_create(String* string);

#define STRING_CREATE(string) \
	String string; \
	string_create(&string)

#define String_destroy string_destroy
void string_destroy(String* string);

static inline
void string_recreate(String* string) {
	string_destroy(string);
	string_create(string);
}

void string_view(String* string, const String* source);

/* ========================================================================= */
/* Methods                                                                   */
/* ========================================================================= */

#define String_copy string_copy
Error string_copy(String* string, const String* source);
Error string_copy_raw(String* string, const char* source);
Error string_copy_view(String* string);

#define STRING_CREATE_FROM_RAW(string, source) \
	STRING_CREATE(string); \
	TRY(string_copy_raw(&string, (source)))

#define STRING_CREATE_FROM_RAW_OR_ELSE(string, source, execute) \
	STRING_CREATE(string); \
	TRY_OR_ELSE(string_copy_raw(&string, (source)), execute)

#define STRING_CREATE_FROM_RAW_OR_ERROR(string, source, execute) \
	STRING_CREATE(string); \
	TRY_OR_ERROR(string_copy_raw(&string, (source)), execute)

/** Copies the entire contents of a file (or stdin if filename is NULL) */
Error string_from_file(String* string, const char* NULLABLE(filename));

#define STRING_CREATE_FROM_FILE(string, filename) \
	STRING_CREATE(string); \
	TRY(string_from_file(&string, (filename)))

#define STRING_CREATE_FROM_FILE_OR_ELSE(string, filename, execute) \
	STRING_CREATE(string); \
	TRY_OR_ELSE(string_from_file(&string, (filename)), execute)

#define STRING_CREATE_FROM_FILE_OR_ERROR(string, filename, execute) \
	STRING_CREATE(string); \
	TRY_OR_ERROR(string_from_file(&string, (filename)), execute)

char* string_buffer(const String* string, char* buffer, usize size);
char* string_buffer_raw(const char* string, char* buffer, usize size);
usize string_buffer_length(const char* buffer, usize size);

#define STRING_BUFFER(string, buffer, size) \
	char buffer[(size)]; \
	string_buffer((string), buffer, (size))

#define STRING_BUFFER_RAW(string, buffer, size) \
	char buffer[(size)]; \
	string_buffer_raw((string), buffer, (size))

Error string_append(String* string, const String* another);
Error string_append_raw(String* string, const char* another);

/* ========================================================================= */
/* Hashing                                                                   */
/* ========================================================================= */

usize hash_string(const String* string);
usize hash_string_raw(const char* string);

#define String_hash string_hash
static inline usize string_hash(const void* s) {
	return hash_string((const String*)s);
}

#define String_equals string_equals
bool string_equals(const String* string, const String* another);
bool string_equals_raw(const String* string, const char* another);

/* ========================================================================= */
/* Sorting                                                                   */
/* ========================================================================= */

int string_compare(const String* string, const String* another);
bool string_greater(const String* string, const String* another);
bool string_lesser(const String* string, const String* another);

#define String_sort_ascending string_sort_ascending
static inline int string_sort_ascending(const void* a, const void* b) {
	return string_compare((const String*)a, (const String*)b);
}

#define String_sort_descending string_sort_descending
static inline int string_sort_descending(const void* a, const void* b) {
	return string_compare((const String*)b, (const String*)a);
}

#endif /* COLLECTIONS_STRING_H */