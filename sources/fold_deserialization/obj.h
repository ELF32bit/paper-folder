#ifndef FOLD_DESERIALIZATION_OBJ_H
#define FOLD_DESERIALIZATION_OBJ_H

#include "fold_specification/file.h"

struct FoldFileFromOBJParameters {
	real scale;
	bool sort_objects;
	bool disable_objects;
	bool disable_groups;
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
void fold_file_from_obj_parameters_default(
	struct FoldFileFromOBJParameters* parameters)
{
	parameters->scale = 1.0;
	parameters->sort_objects = false;
	parameters->disable_objects = false;
	parameters->disable_groups = false;
	parameters->disable_colors = false;
	parameters->enable_weights = false;
	parameters->disable_textures = false;
	parameters->disable_normals = false;
	parameters->disable_materials = false;
	parameters->disable_lines = false;
	parameters->disable_faces = false;
	parameters->disable_comments = false;
}

Error fold_file_from_obj(FoldFile* file, void* OBJ,
	const struct FoldFileFromOBJParameters* parameters);

#endif /* FOLD_DESERIALIZATION_OBJ_H */