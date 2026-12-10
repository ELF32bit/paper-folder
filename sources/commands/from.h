#ifndef COMMANDS_FROM_H
#define COMMANDS_FROM_H

#include "all.h"
#include "from_json.h"

struct CommandFromArgs {
	const char* input;

	/* Options */
	const char* output;
	bool pretty;
};

static inline
void command_from_args_default(struct CommandFromArgs* args) {
	memset(args, 0, sizeof(*args));
}

static inline
Error execute_from(const struct CommandFromArgs* args) {
	const struct CommandFromJSONArgs json_args = {
		.input = args->input,
		.output = args->output,
		.pretty = args->pretty
	};
	return execute_from_json(&json_args);
}

#endif /* COMMANDS_FROM_H */
