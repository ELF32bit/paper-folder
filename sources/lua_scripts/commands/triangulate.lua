local command = { name = "triangulate", group = "Graph Commands" }
local from_fold = require("commands.from.fold")
local annotate = require("commands.annotate")
local to_fold = require("commands.to.fold")
local _FoldFrame_ = require("fold.frame_C")
local _FoldGraph_ = require("fold.graph_C")

function command.register(parser)
	local triangulate = parser:command(command.name)
		:description("                            ")
		:help_description_margin(40)

	triangulate:argument("input"):args("?")
		:description("path to the FOLD source")

	triangulate:group("Options",
		triangulate:option("-o --output"):argname("<file>")
		:description("path to the FOLD destination"),

		triangulate:option("-f --frame"):argname("<int>")
		:description("FOLD frames (multiple)")
		:convert(tonumber)
		:count("*")
		:target("frames")
	)

	return triangulate
end

function command.validate_fold_frames_arguments(fold, args)
	return annotate.validate_fold_frames_arguments(fold, args)
end

function command.fold_graph_triangulate(graph, args)
	-- TODO: not implemented
end

function command.execute(args)
	local fold, fold_error =
		from_fold.fold_from_input_args(args)

	if type(args.frames) == "table" and (#args.frames > 0) then
		if not command.validate_fold_frames_arguments(fold, args) then
			return fold, fold_error
		end

		for _, index in ipairs(args.frames) do
			local frame = fold:get_frame(index)
			local graph = frame:get_graph()
			command.fold_graph_triangulate(graph, args)
		end
	else
		for index = 0, (fold:get_frames_size() - 1) do
			local frame = fold:get_frame(index)
			local graph = frame:get_graph()
			command.fold_graph_triangulate(graph, args)
		end
	end

	to_fold.fold_to_fold_file(fold, args)
	return fold, fold_error
end

return command
