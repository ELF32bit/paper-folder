#ifndef COMMANDS_TO_FOLD_H
#define COMMANDS_TO_FOLD_H

#include "../all.h"
#include "json.h"

struct CommandToFOLDArgs {
	const char* input;

	/* Options */
	const char* output;
	bool pretty;
};

static inline
void command_to_fold_args_default(struct CommandToFOLDArgs* args) {
	memset(args, 0, sizeof(*args));
}

static inline
Error execute_to_fold(const struct CommandToFOLDArgs* args) {
	const struct CommandToJSONArgs json_args = {
		.input = args->input,
		.output = args->output,
		.pretty = args->pretty
	};
	return execute_to_json(&json_args);
}

#endif /* COMMANDS_TO_FOLD_H */
