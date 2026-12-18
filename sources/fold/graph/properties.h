#ifndef FOLD_GRAPH_PROPERTIES_H
#define FOLD_GRAPH_PROPERTIES_H

#include "fold/specification/graph.h"

/** Estimate vertices size without VC array (for abstract graphs) */
usize fold_graph_get_abstract_size(const FoldGraph* graph);

/** Requires unsorted VE and EA arrays */
bool fold_graph_is_maekawa_compliant(const FoldGraph* graph);

/** Requires strictly sorted VE and EA arrays (2D graphs only) */
bool fold_graph_is_kawasaki_compliant(const FoldGraph* graph, real error);

static inline
bool fold_graph_is_locally_flat_foldable(const FoldGraph* graph, real error) {
	return fold_graph_is_maekawa_compliant(graph) &&
		fold_graph_is_kawasaki_compliant(graph, error);
}

/** Requires unsorted VE and EA arrays to find FUJ (colorless) vertices */
bool fold_graph_has_unassigned_vertices(const FoldGraph* graph);

bool fold_graph_is_triangulated(const FoldGraph* graph);

#endif /* FOLD_GRAPH_PROPERTIES_H */