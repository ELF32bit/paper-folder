#ifndef FOLD_GRAPH_PROPERTIES_H
#define FOLD_GRAPH_PROPERTIES_H

#include "fold/specification/graph.h"

/** Estimates vertices size without VC array (for abstract graphs) */
usize fold_graph_get_abstract_size(const FoldGraph* graph);

/** Requires unsorted VE and EA arrays */
bool fold_graph_is_vertex_maekawa_compliant(
	const FoldGraph* graph, usize index);

/** Requires unsorted VE and EA arrays */
bool fold_graph_is_edge_maekawa_compliant(
	const FoldGraph* graph, usize index);

/** Requires unsorted VE and EA arrays */
bool fold_graph_is_maekawa_compliant(const FoldGraph* graph);

/** Requires FE and EA arrays (for dual graphs) */
bool fold_graph_is_dual_maekawa_compliant(const FoldGraph* graph);

/** Requires strictly sorted VE and EA arrays (2D graphs only) */
bool fold_graph_is_vertex_kawasaki_compliant(
	const FoldGraph* graph, usize index, real error);

/** Requires strictly sorted VE and EA arrays (2D graphs only) */
bool fold_graph_is_edge_kawasaki_compliant(
	const FoldGraph* graph, usize index, real error);

/** Requires strictly sorted VE and EA arrays (2D graphs only) */
bool fold_graph_is_kawasaki_compliant(const FoldGraph* graph, real error);

static inline
bool fold_graph_is_locally_flat_foldable(const FoldGraph* graph, real error) {
	return fold_graph_is_maekawa_compliant(graph) &&
		fold_graph_is_kawasaki_compliant(graph, error);
}

bool fold_graph_is_triangulated(const FoldGraph* graph);

#endif /* FOLD_GRAPH_PROPERTIES_H */