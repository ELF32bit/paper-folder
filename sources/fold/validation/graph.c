#include "graph/sizes.h"
#include "graph/references.h"
#include "graph/reflexive.h"
#include "graph/values.h"
#include "graph/winding.h"

#include "definitions/colors.h"

#define _E ANSI_COLOR_RED
#define _W ANSI_COLOR_YELLOW
#define R_ ANSI_COLOR_RESET "\n"

#define VALIDATE(method, error) do { \
	bool _is = true; \
	fold_graph_validate_##method(graph, &_is); \
	if NOT(_is) { \
		is_still = false; \
		if (errors != NULL) { \
			TRY(string_append_raw(errors, error)); \
		} \
	} \
} while(0)

static
Error fold_graph_extensions_validate(const FoldGraph* graph, bool* is,
	String* NULLABLE(errors))
{
	*is = false;
	bool is_still = true;

	VALIDATE(VP_VC_sizes, _E"vertices_paint and vertices_coords sizes are different"R_);
	VALIDATE(FT_FV_sizes, _E"faces_uvs and faces_vertices sizes are different"R_);
	VALIDATE(FT2_FV_sizes, _E"faces_uv2s and faces_vertices sizes are different"R_);
	VALIDATE(FN_FV_sizes, _E"faces_normals and faces_vertices sizes are different"R_);
	VALIDATE(FM_FV_sizes, _E"faces_material and faces_vertices sizes are different"R_);
	if NOT(is_still) return OK;

	VALIDATE(VP_PC_references, _E"vertices_paint references missing in paints_color"R_);
	VALIDATE(FT_TC_references, _E"faces_uvs references missing in uvs_coords"R_);
	VALIDATE(FT2_T2C_references, _E"faces_uv2s references missing in uv2s_coords"R_);
	VALIDATE(FN_NC_references, _E"faces_normals references missing in normals_coords"R_);
	VALIDATE(FM_MN_references, _E"faces_material references missing in materials_name"R_);
	if NOT(is_still) return OK;

	*is = is_still;
	return OK;
}

Error fold_graph_validate(const FoldGraph* graph, bool* is,
	String* NULLABLE(errors))
{
	*is = false;
	bool is_still = true;
	bool are_extensions = true;

	VALIDATE(VV_VC_sizes, _E"vertices_vertices and vertices_coords sizes are different"R_);
	VALIDATE(VE_VC_sizes, _E"vertices_edges and vertices_coords sizes are different"R_);
	VALIDATE(VF_VC_sizes, _E"vertices_faces and vertices_coords sizes are different"R_);
	VALIDATE(EF_EV_sizes, _E"edges_faces and edges_vertices sizes are different"R_);
	VALIDATE(EA_EV_sizes, _E"edges_assignment and edges_vertices sizes are different"R_);
	VALIDATE(EFA_EV_sizes, _E"edges_foldAngle and edges_vertices sizes are different"R_);
	VALIDATE(EL_EV_sizes, _E"edges_length and edges_vertices sizes are different"R_);
	VALIDATE(FE_FV_sizes, _E"faces_edges and faces_vertices sizes are different"R_);
	VALIDATE(FF_FV_sizes, _E"faces_faces and faces_vertices sizes are different"R_);
	VALIDATE(FV_sizes, _E"unexpected sizes found in faces_vertices"R_);
	if NOT(is_still) return OK;

	if (graph->VC.size > 0) {
	VALIDATE(VV_VC_references, _E"vertices_vertices references missing in vertices_coords"R_); }
	VALIDATE(VE_EV_references, _E"vertices_edges references missing in edges_vertices"R_);
	VALIDATE(VF_FV_references, _E"vertices_faces references missing in faces_vertices"R_);
	if (graph->VC.size > 0) {
	VALIDATE(EV_VC_references, _E"edges_vertices references missing in vertices_coords"R_); }
	VALIDATE(EF_FV_references, _E"edges_faces references missing in faces_vertices"R_);
	VALIDATE(EO_EV_references, _E"edgeOrders references missing in edges_vertices"R_);
	if (graph->VC.size > 0) {
	VALIDATE(FV_VC_references, _E"faces_vertices references missing in vertices_coords"R_); }
	VALIDATE(FE_EV_references, _E"faces_edges references missing in edges_vertices"R_);
	VALIDATE(FF_FV_references, _E"faces_faces references missing in faces_vertices"R_);
	VALIDATE(FO_FV_references, _E"faceOrders references missing in faces_vertices"R_);
	if NOT(is_still) return OK;

	VALIDATE(VV_VV_reflexive, _E"vertices_vertices and vertices_vertices mismatching"R_);
	VALIDATE(VE_EV_reflexive, _E"vertices_edges and edges_vertices mismatching"R_);
	VALIDATE(VF_FV_reflexive, _E"vertices_faces and faces_vertices mismatching"R_);
	VALIDATE(EF_FE_reflexive, _E"edges_faces and faces_edges mismatching"R_);
	VALIDATE(FF_FF_reflexive, _E"faces_faces and faces_faces mismatching"R_);
	if NOT(is_still) return OK;

	VALIDATE(EA_values, _W"unexpected values found in edges_assignment"R_);
	VALIDATE(EFA_values, _W"unexpected values found in edges_foldAngle"R_);
	VALIDATE(EA_EFA_values, _W"edges_assignment and edges_foldAngle mismatching"R_);
	VALIDATE(EL_values, _W"unexpected values found in edges_length"R_);

	VALIDATE(EO_pairs, _W"edgeOrders pairs mismatching"R_);
	VALIDATE(FO_pairs, _W"faceOrders pairs mismatching"R_);

	VALIDATE(VV_VE_winding, _W"vertices_vertices and vertices_edges mismatching winding"R_);
	VALIDATE(VV_VF_winding, _W"vertices_vertices and vertices_faces mismatching winding"R_);
	VALIDATE(VE_VF_winding, _W"vertices_edges and vertices_faces mismatching winding"R_);
	VALIDATE(FV_FE_winding, _W"faces_vertices and faces_edges mismatching winding"R_);
	VALIDATE(FV_FF_winding, _W"faces_vertices and faces_faces mismatching winding"R_);
	VALIDATE(FE_FF_winding, _W"faces_edges and faces_faces mismatching winding"R_);

	TRY(fold_graph_extensions_validate(graph, &are_extensions, errors));
	*is = (is_still && are_extensions);
	return OK;
}

Error fold_graph_validate_inherited(FoldGraph* graph, bool* is,
	String* NULLABLE(errors))
{
	bool is_VC_view = graph->VC.is_view;
	bool is_VV_view = graph->VV.is_view;
	bool is_VE_view = graph->VE.is_view;
	bool is_VF_view = graph->VF.is_view;
	bool is_EV_view = graph->EV.is_view;
	bool is_EF_view = graph->EF.is_view;
	bool is_EA_view = graph->EA.is_view;
	bool is_EFA_view = graph->EFA.is_view;
	bool is_EL_view = graph->EL.is_view;
	bool is_EO_view = graph->EO.is_view;
	bool is_FV_view = graph->FV.is_view;
	bool is_FE_view = graph->FE.is_view;
	bool is_FF_view = graph->FF.is_view;
	bool is_FO_view = graph->FO.is_view;
	bool is_PC_view = graph->extensions.PC.is_view;
	bool is_TC_view = graph->extensions.TC.is_view;
	bool is_T2C_view = graph->extensions.T2C.is_view;
	bool is_NC_view = graph->extensions.NC.is_view;
	bool is_MN_view = graph->extensions.MN.is_view;
	bool is_VP_view = graph->extensions.VP.is_view;
	bool is_FT_view = graph->extensions.FT.is_view;
	bool is_FT2_view = graph->extensions.FT2.is_view;
	bool is_FN_view = graph->extensions.FN.is_view;
	bool is_FM_view = graph->extensions.FM.is_view;

	graph->VC.is_view = false;
	graph->VV.is_view = false;
	graph->VE.is_view = false;
	graph->VF.is_view = false;
	graph->EV.is_view = false;
	graph->EF.is_view = false;
	graph->EA.is_view = false;
	graph->EFA.is_view = false;
	graph->EL.is_view = false;
	graph->EO.is_view = false;
	graph->FV.is_view = false;
	graph->FE.is_view = false;
	graph->FF.is_view = false;
	graph->FO.is_view = false;
	graph->extensions.PC.is_view = false;
	graph->extensions.TC.is_view = false;
	graph->extensions.T2C.is_view = false;
	graph->extensions.NC.is_view = false;
	graph->extensions.MN.is_view = false;
	graph->extensions.VP.is_view = false;
	graph->extensions.FT.is_view = false;
	graph->extensions.FT2.is_view = false;
	graph->extensions.FN.is_view = false;
	graph->extensions.FM.is_view = false;

	Error result = fold_graph_validate(graph, is, errors);

	graph->VC.is_view = is_VC_view;
	graph->VV.is_view = is_VV_view;
	graph->VE.is_view = is_VE_view;
	graph->VF.is_view = is_VF_view;
	graph->EV.is_view = is_EV_view;
	graph->EF.is_view = is_EF_view;
	graph->EA.is_view = is_EA_view;
	graph->EFA.is_view = is_EFA_view;
	graph->EL.is_view = is_EL_view;
	graph->EO.is_view = is_EO_view;
	graph->FV.is_view = is_FV_view;
	graph->FE.is_view = is_FE_view;
	graph->FF.is_view = is_FF_view;
	graph->FO.is_view = is_FO_view;
	graph->extensions.PC.is_view = is_PC_view;
	graph->extensions.TC.is_view = is_TC_view;
	graph->extensions.T2C.is_view = is_T2C_view;
	graph->extensions.NC.is_view = is_NC_view;
	graph->extensions.MN.is_view = is_MN_view;
	graph->extensions.VP.is_view = is_VP_view;
	graph->extensions.FT.is_view = is_FT_view;
	graph->extensions.FT2.is_view = is_FT2_view;
	graph->extensions.FN.is_view = is_FN_view;
	graph->extensions.FM.is_view = is_FM_view;

	return result;
}