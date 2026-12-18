#ifndef COMMANDS_FROM_FOLD_H
#define COMMANDS_FROM_FOLD_H

#include "../all.h"
#include "json.h"

struct CommandFromFOLDArgs {
	const char* input;

	/* Options */
	const char* output;
	bool pretty;
};

static inline
void command_from_fold_args_default(struct CommandFromFOLDArgs* args) {
	memset(args, 0, sizeof(*args));
}

static inline
Error execute_from_fold(const struct CommandFromFOLDArgs* args) {
	const struct CommandFromJSONArgs json_args = {
		.input = args->input,
		.output = args->output,
		.pretty = args->pretty
	};
	return execute_from_json(&json_args);
}

#endif /* COMMANDS_FROM_FOLD_H */
