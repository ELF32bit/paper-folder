#ifndef FOLD_SPECIFICATION_FILE_H
#define FOLD_SPECIFICATION_FILE_H

#include "frame.h"

#define FOLD_VERSION 1.2
#define FOLD_FILE_CREATOR "Paper Folder"
#define FOLD_EXTENSIONS_NAMESPACE "pf:"
#define FOLD_COMPATIBILITY_EFA_EL 1

#define FOLD_FILE_CLASS_SINGLE_MODEL "singleModel"
#define FOLD_FILE_CLASS_MULTI_MODEL "multiModel"
#define FOLD_FILE_CLASS_ANIMATION "animation"
#define FOLD_FILE_CLASS_DIAGRAMS "diagrams"

typedef struct FoldFile {
	double version;
	String creator;
	String author;
	String title;
	String description;
	Array classes;
	Array frames;
} FoldFile;

/* ========================================================================= */
/* Creation & Destruction                                                    */
/* ========================================================================= */

Error fold_file_create(FoldFile* file);

#define FOLD_FILE_CREATE(file) \
	FoldFile file; \
	TRY(fold_file_create(&file))

#define FOLD_FILE_CREATE_OR_ELSE(file, execute) \
	FoldFile file; \
	TRY_OR_ELSE(fold_file_create(&file), execute)

#define FOLD_FILE_CREATE_OR_ERROR(file, execute) \
	FoldFile file; \
	TRY_OR_ERROR(fold_file_create(&file), execute)

#define FoldFile_destroy fold_file_destroy
void fold_file_destroy(FoldFile* file);

static inline
Error fold_file_recreate(FoldFile* file) {
	fold_file_destroy(file);
	TRY(fold_file_create(file));
	return OK;
}

/* ========================================================================= */
/* Methods                                                                   */
/* ========================================================================= */

#define FoldFile_copy fold_file_copy
Error fold_file_copy(FoldFile* file, const FoldFile* source);

static inline
FoldFrame* fold_file_get_key_frame(const FoldFile* file) {
	ASSERT(file->frames.size > 0);
	return array_get(&file->frames, 0);
}

/** Inheritance is fragile and must be updated after changing parents */
FoldFrame* fold_file_frame_inherit(FoldFile* file, usize index);

/** Inheritance is fragile and must be updated after changing parents */
void fold_file_frames_inherit(FoldFile* file);

#endif /* FOLD_SPECIFICATION_FILE_H */