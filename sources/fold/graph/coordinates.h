#ifndef FOLD_GRAPH_COORDINATES_H
#define FOLD_GRAPH_COORDINATES_H

#include "fold/specification/graph.h"

#include "math/aabb2.h"
#include "math/aabb3.h"

#include "math/matrix3x2.h"
#include "math/matrix4x3.h"

/** Copies VC coordinates converted to 2D */
Error fold_graph_convert2(FoldGraph* graph);

/** Copies VC coordinates converted to 3D */
Error fold_graph_convert3(FoldGraph* graph);

/** Computes the 2D bounding box of the graph */
AABB2 fold_graph_get_aabb2(const FoldGraph* graph);

/** Computes the 3D bounding box of the graph */
AABB3 fold_graph_get_aabb3(const FoldGraph* graph);

/** Transforms VC and NC coordinates without copying source */
void fold_graph_transform2(FoldGraph* graph, Matrix3x2 transform);

/** Transforms VC and NC coordinates without copying source */
void fold_graph_transform3(FoldGraph* graph, Matrix4x3 transform);

#endif /* FOLD_GRAPH_COORDINATES_H */