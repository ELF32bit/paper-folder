#ifndef COLLECTIONS_ARRAY_H
#define COLLECTIONS_ARRAY_H

#include "definitions/types.h"
#include "definitions/sort.h"

typedef void (*ArrayDestroyFunction)(void*);
typedef Error (*ArrayCopyFunction)(void*, const void*);
typedef int (*ArraySortFunction)(const void*, const void*);

typedef struct Array {
	usize size;
	/* ... */
	void* data;
	usize capacity;
	usize element_size;
	ArrayDestroyFunction destroy;
	ArrayCopyFunction copy;
	bool is_view;
} Array;

typedef struct ArrayIterator {
	const Array* array;
	usize index;
	void* element;
} ArrayIterator;

/* ========================================================================= */
/* Creation & Destruction                                                    */
/* ========================================================================= */

void array_create(Array* array, usize element_size);
void array_create_managed(Array* array, usize element_size,
	ArrayDestroyFunction destroy, ArrayCopyFunction copy);

#define ARRAY_CREATE(array, type) \
	Array array; \
	array_create(&array, sizeof(type))

#define ARRAY_CREATE_MANAGED(array, type) \
	Array array; \
	array_create_managed(&array, sizeof(type), \
		(ArrayDestroyFunction)type##_destroy, \
		(ArrayCopyFunction)type##_copy)

#define Array_destroy array_destroy
void array_destroy(Array* array);

void array_recreate(Array* array);

void array_view(Array* array, const Array* source);

/* ========================================================================= */
/* Get & Set                                                                 */
/* ========================================================================= */

void* array_get(const Array* array, usize index);
void array_set(Array* array, usize index, const void* element);

#define ARRAY_SET(array, index, type, ...) do { \
	type _element = (type){__VA_ARGS__}; \
	array_set((array), (index), &_element); \
} while (0)

static inline
void* array_get_start(const Array* array) {
	return array_get(array, 0);
}

static inline
void array_set_start(Array* array, const void* element) {
	array_set(array, 0, element);
}

#define ARRAY_SET_START(array, index, type, ...) do { \
	type _element = (type){__VA_ARGS__}; \
	array_set_start((array), (index), &_element); \
} while (0)

static inline
void* array_get_end(const Array* array) {
	return array_get(array, TRY_SAFE(array->size - 1));
}

static inline
void array_set_end(Array* array, const void* element) {
	array_set(array, TRY_SAFE(array->size - 1), element);
}

#define ARRAY_SET_END(array, index, type, ...) do { \
	type _element = (type){__VA_ARGS__}; \
	array_set_end((array), (index), &_element); \
} while (0)

/* ========================================================================= */
/* Methods                                                                   */
/* ========================================================================= */

Error array_align_capacity(Array* array);
Error array_resize(Array* array, usize size);

static inline
Error array_shrink_capacity(Array* array) {
	return array_resize(array, array->size);
}

#define Array_copy array_copy
Error array_copy(Array* array, const Array* source);
Error array_copy_view(Array* array);

Error array_append_array(Array* array, const Array* another);
Error array_insert(Array* array, usize index, const void* element);

static inline
Error array_append(Array* array, const void* element) {
	return array_insert(array, array->size, element);
}

#define ARRAY_APPEND(array, type, ...) do { \
	type _element = (type){__VA_ARGS__}; \
	TRY(array_append((array), &_element)); \
} while (0)

#define ARRAY_APPEND_OR_ELSE(array, type, element, execute) do { \
	type _element = (type)(element); \
	TRY_OR_ELSE(array_append((array), &_element), execute); \
} while (0)

#define ARRAY_APPEND_OR_ERROR(array, type, element, execute) do { \
	type _element = (type)(element); \
	TRY_OR_ERROR(array_append((array), &_element), execute); \
} while (0)

void array_remove_range(Array* array, usize start, usize end);
void array_reverse_range(Array* array, usize start, usize end);
void array_shift_range(Array* array, isize shift, usize start, usize end);

static inline
void array_remove(Array* array, usize index) {
	array_remove_range(array, index, TRY_SAFE(index + 1));
}

static inline
void array_reverse(Array* array) {
	return array_reverse_range(array, 0, array->size);
}

static inline
void array_shift(Array* array, isize shift) {
	return array_shift_range(array, shift, 0, array->size);
}

/* ========================================================================= */
/* Sorting                                                                   */
/* ========================================================================= */

void array_sort_range(Array* array, usize start, usize end,
	ArraySortFunction compare);

static inline
void array_sort(Array* array, ArraySortFunction compare) {
	array_sort_range(array, 0, array->size, compare);
}

/* ========================================================================= */
/* Iterators & Traversal                                                     */
/* ========================================================================= */

ArrayIterator array_iterator(const Array* array);
bool array_iterator_next(ArrayIterator* iterator);

#define ARRAY_ITERATE(array, iterator) \
	ArrayIterator iterator = array_iterator((array)); \
	while (array_iterator_next(&iterator))

#define ARRAY_FOR_EACH(array, index, type, element) \
	for (usize index = 0, _state_##index = 0; \
		(index) < (array)->size && _state_##index != 2; \
		_state_##index == 1 \
			? ((index)++, _state_##index = 0) \
			: (_state_##index = 2)) \
		for (type element = array_get((array), (index)); \
			_state_##index == 0; \
			_state_##index = 1)

#define ARRAY_FOR_EACH_FROM_END(array, index, type, element) \
	for (usize index = (array)->size, _state_##index = 0; \
		(index) > 0 && _state_##index != 2; \
		_state_##index == 1 \
			? (_state_##index = 0) \
			: (_state_##index = 2)) \
		for (type element = array_get((array), --(index)); \
			_state_##index == 0; \
			_state_##index = 1)

#define ARRAY_FOR_EACH_IN_RANGE(array, index, type, element, start, end) \
	for (usize index = (start), _state_##index = 0; \
		(index) < (end) && _state_##index != 2; \
		_state_##index == 1 \
			? ((index)++, _state_##index = 0) \
			: (_state_##index = 2)) \
		for (type element = array_get((array), (index)); \
			_state_##index == 0; \
			_state_##index = 1)

#define ARRAY_FOR_EACH_IN_RANGE_FROM_END(array, index, type, element, start, end) \
	for (usize index = (end), _state_##index = 0; \
		(index) > (start) && _state_##index != 2; \
		_state_##index == 1 \
			? (_state_##index = 0) \
			: (_state_##index = 2)) \
		for (type element = array_get((array), --(index)); \
			_state_##index == 0; \
			_state_##index = 1)

#endif /* COLLECTIONS_ARRAY_H */