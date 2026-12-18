#include "properties.h"
#include "attributes.h"

#include "math/vector2.h"

usize fold_graph_get_abstract_size(const FoldGraph* graph) {
	usize size = 0;
	bool has_size = false;
	ARRAY_FOR_EACH(&graph->EV, _, FoldGraphEdge*, ev) {
		size = MAX(size, ev->a);
		size = MAX(size, ev->b);
		has_size = true;
	}
	ARRAY2_FOR_EACH(&graph->FV, __, _, usize*, fvi) {
		size = MAX(size, *fvi);
		has_size = true;
	}
	return has_size ?
		TRY_SAFE(size + 1) : 0;
}

bool fold_graph_is_vertex_maekawa_compliant(
	const FoldGraph* graph, usize index)
{
	ASSERT(graph->VE.size != 0);
	ASSERT(graph->EA.size != 0);

	bool is_boundary = false;
	usize M_edges = 0, V_edges = 0;
	usize ve_start = array2_start_offset_at(&graph->VE, index);
	usize ve_end = array2_end_offset_at(&graph->VE, index);

	ARRAY_FOR_EACH_IN_RANGE(&graph->VE.data,
		_, usize*, vei, ve_start, ve_end)
	{
		FoldGraphEdgeAssignment* ea = array_get(&graph->EA, *vei);
		if (*ea == FOLD_GRAPH_EDGE_ASSIGNMENT_BOUNDARY ||
			*ea == FOLD_GRAPH_EDGE_ASSIGNMENT_CUT) {
			is_boundary = true;
			break;
		} else if (*ea == FOLD_GRAPH_EDGE_ASSIGNMENT_MOUNTAIN) {
			M_edges++;
		} else if (*ea == FOLD_GRAPH_EDGE_ASSIGNMENT_VALLEY) {
			V_edges++;
		}
	}

	if (is_boundary) return true;
	if (M_edges == 0 && V_edges == 0) return true;
	if (MAX(M_edges, V_edges) - MIN(M_edges, V_edges) != 2) {
		return false;
	}

	return true;
}

bool fold_graph_is_edge_maekawa_compliant(
	const FoldGraph* graph, usize index)
{
	FoldGraphEdge* ev = array_get(&graph->EV, index);
	return fold_graph_is_vertex_maekawa_compliant(graph, ev->a)
		&& fold_graph_is_vertex_maekawa_compliant(graph, ev->b);
}

bool fold_graph_is_maekawa_compliant(const FoldGraph* graph) {
	ASSERT(graph->VE.size != 0);
	ARRAY2_ITERATE(&graph->VE, ve) {
		if NOT(fold_graph_is_vertex_maekawa_compliant(
			graph, ve.index)) {
			return false;
		}
	}
	return true;
}

bool fold_graph_is_dual_maekawa_compliant(const FoldGraph* graph) {
	ASSERT(graph->FE.size != 0);
	ASSERT(graph->EA.size != 0);

	ARRAY2_ITERATE(&graph->FE, fe) {
		bool is_boundary = false;
		usize M_edges = 0, V_edges = 0;

		ARRAY_FOR_EACH_IN_RANGE(&graph->FE.data,
			_, usize*, fei, fe.start, fe.end)
		{
			FoldGraphEdgeAssignment* ea = array_get(&graph->EA, *fei);
			if (*ea == FOLD_GRAPH_EDGE_ASSIGNMENT_BOUNDARY ||
				*ea == FOLD_GRAPH_EDGE_ASSIGNMENT_CUT) {
				is_boundary = true;
				break;
			} else if (*ea == FOLD_GRAPH_EDGE_ASSIGNMENT_MOUNTAIN) {
				M_edges++;
			} else if (*ea == FOLD_GRAPH_EDGE_ASSIGNMENT_VALLEY) {
				V_edges++;
			}
		}

		if (is_boundary) continue;
		if (M_edges == 0 && V_edges == 0) continue;
		if (MAX(M_edges, V_edges) - MIN(M_edges, V_edges) != 2) {
			return false;
		}
	}

	return true;
}

bool fold_graph_is_vertex_kawasaki_compliant(
	const FoldGraph* graph, usize index, real error)
{
	ASSERT(graph->VC.element_size == sizeof(Vector2));
	ASSERT(graph->VC.size == graph->VE.size);
	ASSERT(error >= VECTOR2_EPSILON);
	ASSERT(graph->VE.size != 0);
	ASSERT(graph->EA.size != 0);

	bool is_boundary = false;
	usize M_edges = 0, V_edges = 0;
	usize MV_start = USIZE_MAX, MV_end = USIZE_MAX;
	usize ve_start = array2_start_offset_at(&graph->VE, index);
	usize ve_end = array2_end_offset_at(&graph->VE, index);

	ARRAY_FOR_EACH_IN_RANGE(&graph->VE.data,
		i, usize*, vei, ve_start, ve_end)
	{
		FoldGraphEdgeAssignment* ea = array_get(&graph->EA, *vei);
		if (*ea == FOLD_GRAPH_EDGE_ASSIGNMENT_BOUNDARY ||
			*ea == FOLD_GRAPH_EDGE_ASSIGNMENT_CUT) {
			is_boundary = true;
			break;
		} else if (*ea == FOLD_GRAPH_EDGE_ASSIGNMENT_MOUNTAIN) {
			if (MV_start == USIZE_MAX) MV_start = i;
			MV_end = i; M_edges++;
		} else if (*ea == FOLD_GRAPH_EDGE_ASSIGNMENT_VALLEY) {
			if (MV_start == USIZE_MAX) MV_start = i;
			MV_end = i; V_edges++;
		}
	}

	if (is_boundary) return true;
	if (M_edges == 0 && V_edges == 0) return true;
	if ((M_edges + V_edges) % 2 != 0) return false;
	if (error > (2.0 * REAL_PI)) return true;

	real kawasaki_sum = 0.0, sign = 1.0;
	Vector2* C = array_get(&graph->VC, index);
	Vector2 CA_start = vector2_zero();
	Vector2 CA = vector2_zero();

	ARRAY_FOR_EACH_IN_RANGE(&graph->VE.data,
		i, usize*, vei, MV_start, TRY_SAFE(MV_end + 1))
	{
		if (MV_start == i) {
			FoldGraphEdge* e1 = array_get(&graph->EV, *vei);
			usize a = (index != e1->a) ? e1->a : e1->b;
			Vector2* A = array_get(&graph->VC, a);
			CA = vector2_direction(*C, *A);
			CA_start = CA;
			continue;
		}

		else if (MV_end != i) {
			FoldGraphEdgeAssignment* ea = array_get(&graph->EA, *vei);
			if NOT(*ea == FOLD_GRAPH_EDGE_ASSIGNMENT_MOUNTAIN ||
				*ea == FOLD_GRAPH_EDGE_ASSIGNMENT_VALLEY) {
				continue;
			}
		}

		FoldGraphEdge* e2 = array_get(&graph->EV, *vei);
		usize b = (index != e2->a) ? e2->a : e2->b;
		Vector2* B = array_get(&graph->VC, b);
		Vector2 CB = vector2_direction(*C, *B);

		real angle = vector2_angle_to(CA, CB);
		if (angle < 0.0) angle += (2.0 * REAL_PI);
		kawasaki_sum += angle * sign;
		sign *= -1.0;
		CA = CB;

		if (MV_end == i) {
			real wrap_angle = vector2_angle_to(CB, CA_start);
			if (wrap_angle < 0.0) wrap_angle += (2.0 * REAL_PI);
			kawasaki_sum += wrap_angle * sign;
		}
	}

	if (ABS(kawasaki_sum) > error) {
		return false;
	}

	return true;
}

bool fold_graph_is_edge_kawasaki_compliant(
	const FoldGraph* graph, usize index, real error)
{
	FoldGraphEdge* ev = array_get(&graph->EV, index);
	return fold_graph_is_vertex_kawasaki_compliant(graph, ev->a, error)
		&& fold_graph_is_vertex_kawasaki_compliant(graph, ev->b, error);
}

bool fold_graph_is_kawasaki_compliant(const FoldGraph* graph, real error) {
	ASSERT(graph->VE.size != 0);
	ARRAY2_ITERATE(&graph->VE, ve) {
		if NOT(fold_graph_is_vertex_kawasaki_compliant(
			graph, ve.index, error)) {
			return false;
		}
	}
	return true;
}

bool fold_graph_is_triangulated(const FoldGraph* graph) {
	ARRAY2_ITERATE(&graph->FV, fv) {
		ASSERT(fv.size >= 3);
		if (fv.size != 3) {
			return false;
		}
	}
	return true;
}