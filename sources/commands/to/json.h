#ifndef COMMANDS_TO_JSON_H
#define COMMANDS_TO_JSON_H

#include "../all.h"
#include "../from/json.h"

struct CommandToJSONArgs {
	const char* input;

	/* Options */
	const char* output;
	bool pretty;
};

static inline
void command_to_json_args_default(struct CommandToJSONArgs* args) {
	memset(args, 0, sizeof(*args));
}

static inline
Error execute_to_json(const struct CommandToJSONArgs* args) {
	const struct CommandFromJSONArgs json_args = {
		.input = args->input,
		.output = args->output,
		.pretty = args->pretty
	};
	return execute_from_json(&json_args);
}

#endif /* COMMANDS_TO_JSON_H */