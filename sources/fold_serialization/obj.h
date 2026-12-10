#ifndef FOLD_SERIALIZATION_OBJ_H
#define FOLD_SERIALIZATION_OBJ_H

#include "fold_specification/file.h"

struct FoldFileToOBJParameters {
	real scale;
	usize abstract_seed;
	bool enable_groups;
	bool disable_colors;
	bool enable_weights;
	bool disable_textures;
	bool disable_normals;
	bool disable_materials;
	bool disable_lines;
	bool disable_faces;
	bool disable_comments;
};

static inline
void fold_file_to_obj_parameters_default(
	struct FoldFileToOBJParameters* parameters)
{
	parameters->scale = 1.0;
	parameters->abstract_seed = 0;
	parameters->enable_groups = false;
	parameters->disable_colors = false;
	parameters->enable_weights = false;
	parameters->disable_textures = false;
	parameters->disable_normals = false;
	parameters->disable_materials = false;
	parameters->disable_lines = false;
	parameters->disable_faces = false;
	parameters->disable_comments = false;
}

Error fold_file_to_obj(FoldFile* file, void* NULLABLE(OBJ),
	const struct FoldFileToOBJParameters* parameters);

#endif /* FOLD_SERIALIZATION_OBJ_H */