#ifndef COMMANDS_TO_H
#define COMMANDS_TO_H

#include "all.h"
#include "to_json.h"

struct CommandToArgs {
	const char* input;

	/* Options */
	const char* output;
	bool pretty;
};

static inline
void command_to_args_default(struct CommandToArgs* args) {
	memset(args, 0, sizeof(*args));
}

static inline
Error execute_to(const struct CommandToArgs* args) {
	const struct CommandToJSONArgs json_args = {
		.input = args->input,
		.output = args->output,
		.pretty = args->pretty
	};
	return execute_to_json(&json_args);
}

#endif /* COMMANDS_TO_H */
