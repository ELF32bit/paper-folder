#include "coordinates.h"

#include "attributes.h"

Error fold_graph_convert2(FoldGraph* graph) {
	if (fold_graph_is_abstract(graph)) {
		array_recreate(&graph->VC);
		graph->VC.element_size = sizeof(Vector2);
	} else if (fold_graph_is_2D(graph)) {
		return OK;
	} else if (fold_graph_is_3D(graph)) {
		ARRAY_CREATE(new_VC, Vector2);
		TRY_OR_ELSE(array_resize(&new_VC, graph->VC.size),
			array_destroy(&new_VC));

		ARRAY_FOR_EACH(&graph->VC, vi, Vector3*, vc3) {
			Vector2 vc2 = vector2_from_components(vc3->x, vc3->y);
			array_set(&new_VC, vi, &vc2);
		}

		array_destroy(&graph->VC);
		graph->VC = new_VC;
	}
	return OK;
}

Error fold_graph_convert3(FoldGraph* graph) {
	if (fold_graph_is_abstract(graph)) {
		array_recreate(&graph->VC);
		graph->VC.element_size = sizeof(Vector3);
	} else if (fold_graph_is_2D(graph)) {
		ARRAY_CREATE(new_VC, Vector3);
		TRY_OR_ELSE(array_resize(&new_VC, graph->VC.size),
			array_destroy(&new_VC));

		ARRAY_FOR_EACH(&graph->VC, vi, Vector2*, vc2) {
			Vector3 vc3 = vector3_from_components(vc2->x, vc2->y, 0.0);
			array_set(&new_VC, vi, &vc3);
		}

		array_destroy(&graph->VC);
		graph->VC = new_VC;
	} else if (fold_graph_is_3D(graph)) {
		return OK;
	}
	return OK;
}

AABB2 fold_graph_get_aabb2(const FoldGraph* graph) {
	AABB2 aabb2 = aabb2_empty();
	if (fold_graph_is_2D(graph)) {
		ARRAY_FOR_EACH(&graph->VC, vi, Vector2*, vc2) {
			aabb2 = aabb2_expand(aabb2, *vc2);
		}
	} else if (fold_graph_is_3D(graph)) {
		ARRAY_FOR_EACH(&graph->VC, vi, Vector3*, vc3) {
			Vector2 vc2 = vector2_from_components(vc3->x, vc3->y);
			aabb2 = aabb2_expand(aabb2, vc2);
		}
	}
	return aabb2_is_degenerate(aabb2)
		? aabb2_from_point(vector2_zero())
		: aabb2;
}

AABB3 fold_graph_get_aabb3(const FoldGraph* graph) {
	AABB3 aabb3 = aabb3_empty();
	if (fold_graph_is_2D(graph)) {
		ARRAY_FOR_EACH(&graph->VC, vi, Vector2*, vc2) {
			Vector3 vc3 = vector3_from_components(vc2->x, vc2->y, 0.0);
			aabb3 = aabb3_expand(aabb3, vc3);
		}
	} else if (fold_graph_is_3D(graph)) {
		ARRAY_FOR_EACH(&graph->VC, vi, Vector3*, vc3) {
			aabb3 = aabb3_expand(aabb3, *vc3);
		}
	}
	return aabb3_is_degenerate(aabb3)
		? aabb3_from_point(vector3_zero())
		: aabb3;
}

void fold_graph_transform2(FoldGraph* graph, Matrix3x2 transform) {
	ASSERT(NOT(graph->VC.is_view) || graph->VC.size == 0);
	ASSERT(NOT(graph->NC.is_view) || graph->NC.size == 0);

	if (fold_graph_is_2D(graph)) {
		ARRAY_FOR_EACH(&graph->VC, vi, Vector2*, vc2) {
			Vector2 Tvc2 = matrix3x2_multiply_vector2(transform, *vc2);
			array_set(&graph->VC, vi, &Tvc2);
		}
	} else if (fold_graph_is_3D(graph)) {
		ARRAY_FOR_EACH(&graph->VC, vi, Vector3*, vc3) {
			Vector2 vc2 = vector2_from_components(vc3->x, vc3->y);
			Vector2 Tvc2 = matrix3x2_multiply_vector2(transform, vc2);
			Vector3 Tvc3 = vector3_from_components(Tvc2.x, Tvc2.y, vc3->z);
			array_set(&graph->VC, vi, &Tvc3);
		}
	}

	if (graph->NC.size > 0) {
		Matrix2x2 basis = matrix2x2_inverse(transform.basis);
		basis = matrix2x2_transpose(basis);

		ARRAY_FOR_EACH(&graph->NC, ni, Vector3*, nc3) {
			Vector2 nc2 = vector2_from_components(nc3->x, nc3->y);
			Vector2 Tnc2 = matrix2x2_multiply_vector2(basis, nc2);
			Vector3 Tnc3 = vector3_from_components(Tnc2.x, Tnc2.y, nc3->z);
			Tnc3 = vector3_normalize(Tnc3);
			array_set(&graph->NC, ni, &Tnc3);
		}
	}
}

void fold_graph_transform3(FoldGraph* graph, Matrix4x3 transform) {
	ASSERT(NOT(graph->VC.is_view) || graph->VC.size == 0);
	ASSERT(NOT(graph->NC.is_view) || graph->NC.size == 0);

	if (fold_graph_is_2D(graph)) {
		ARRAY_FOR_EACH(&graph->VC, vi, Vector2*, vc2) {
			Vector3 vc3 = vector3_from_components(vc2->x, vc2->y, 0.0);
			Vector3 Tvc3 = matrix4x3_multiply_vector3(transform, vc3);
			Vector2 Tvc2 = vector2_from_components(Tvc3.x, Tvc3.y);
			array_set(&graph->VC, vi, &Tvc2);
		}
	} else if (fold_graph_is_3D(graph)) {
		ARRAY_FOR_EACH(&graph->VC, vi, Vector3*, vc3) {
			Vector3 Tvc3 = matrix4x3_multiply_vector3(transform, *vc3);
			array_set(&graph->VC, vi, &Tvc3);
		}
	}

	if (graph->NC.size > 0) {
		Matrix3x3 basis = matrix3x3_inverse(transform.basis);
		basis = matrix3x3_transpose(basis);

		ARRAY_FOR_EACH(&graph->NC, ni, Vector3*, nc3) {
			Vector3 Tnc3 = matrix3x3_multiply_vector3(basis, *nc3);
			Tnc3 = vector3_normalize(Tnc3);
			array_set(&graph->NC, ni, &Tnc3);
		}
	}
}