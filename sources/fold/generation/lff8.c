#include "lff8.h"

#include "fold/graph/vertices.h"
#include "fold/graph/properties.h"
#include "fold/graph/edges.h"
#include "fold/graph/faces.h"

#include "math/vector2.h"
#include "definitions/constants.h"

#include <math.h>

struct GenerationContext {
	union {
		struct FoldFileGenerateLFF8Parameters parameters;
		struct {
			usize columns, rows;
			bool dual_maekawa;
			usize min_frames;
			usize max_frames;
			usize seed;
		};
	};
	RNG* rng;
};

static inline
Error fold_file_generate_lff8_step2(FoldFile* file,
	struct GenerationContext* context)
{
	FoldFrame* key_frame = fold_file_get_key_frame(file);
	FoldGraph* graph = &key_frame->graph;
	/* TODO: port from lff4 */
	return OK;
}

static inline
Error fold_file_generate_lff8_step1(FoldFile* file,
	struct GenerationContext* context)
{
	FoldFrame* key_frame = fold_file_get_key_frame(file);
	FoldGraph* graph = &key_frame->graph;
	/* TODO: generate octagon grid with edges and faces */
	return fold_file_generate_lff8_step2(file, context);
}

Error fold_file_generate_lff8(FoldFile* file,
	const struct FoldFileGenerateLFF8Parameters* parameters)
{
	TRY(fold_file_recreate(file));
	FoldFrame* key_frame = fold_file_get_key_frame(file);

	FoldGraph* graph = &key_frame->graph;
	graph->VC.element_size = sizeof(Vector2);

	struct GenerationContext context;
	context.parameters = *parameters;
	context.rng = NULL;

	context.columns = MAX(context.columns, 1);
	context.rows = MAX(context.rows, 1);

	if (context.max_frames != 0) {
		context.min_frames = MIN(
			context.min_frames,
			context.max_frames);
	}

	random_set_seed(context.rng, context.seed);
	return fold_file_generate_lff8_step1(file, &context);
}