#ifndef FOLD_VALIDATION_FILE_H
#define FOLD_VALIDATION_FILE_H

#include "fold_specification/file.h"

/** Validates and updates frames inheritance */
Error fold_file_validate_inherit(FoldFile* file, bool* is,
	String* NULLABLE(errors));

/** Updates frames inheritance and performs shallow validation */
Error fold_file_validate(FoldFile* file, bool* is,
	String* NULLABLE(errors));

/** Updates frames inheritance and performs deep validation */
Error fold_file_validate_inherited(FoldFile* file, bool* is,
	String* NULLABLE(errors));

#endif /* FOLD_VALIDATION_FILE_H */