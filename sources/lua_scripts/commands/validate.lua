local command = { name = "validate", group = "Inspection Commands" }
local from_fold = require("commands.from.fold")

local COLORS = require("colors")
local BOLD = COLORS.BOLD
local RED = COLORS.RED
local GREEN = COLORS.GREEN
local YELLOW = COLORS.YELLOW
local WHITE = COLORS.WHITE
local GRAY = COLORS.GRAY
local RESET = COLORS.RESET

function command.register(parser)
	local validate = parser:command(command.name)
		:description("validate FOLD file")

	validate:argument("input"):args("?")
		:description("path to the FOLD source")

	validate:group("Options",
		validate:flag("-i --inherit")
		:description("inherit frames")
	)

	return validate
end

function command.print_fold_validation_success(file)
	print(('%s%sVALID%s: %s%s"%s"%s'):format(
		BOLD, GREEN, RESET, BOLD,
		WHITE, file or "STDIN", RESET))
end

function command.print_fold_validation_failure(file)
	print(('%s%sINVALID%s: %s%s"%s"%s'):format(
		BOLD, RED, RESET, BOLD,
		WHITE, file or "STDIN", RESET))
end

function command.print_fold_validation_errors(errors)
	local frame = 0
	for line in errors:gmatch("[^\n]+") do
		if line:sub(1, 7) == "FRAME: " then
			frame = line:sub(8)
		elseif line:sub(1, 7) == "ERROR: " then
			print(("%s%sframe:%d%s: %s%s%s"):format(
				BOLD, GRAY, frame, RESET,
				RED, line:sub(8), RESET))
		elseif line:sub(1, 9) == "WARNING: " then
			print(("%s%sframe:%d%s: %s%s%s"):format(
				BOLD, GRAY, frame, RESET,
				YELLOW, line:sub(10), RESET))
		end
	end
end

function command.validate_fold_file_inherit(fold, silent)
	return fold:validate_inherit(silent)
end

function command.validate_fold_file(fold, silent)
	return fold:validate(silent)
end

function command.validate_fold_file_inherited(fold, silent)
	return fold:validate_inherited(silent)
end

function command.execute(args)
	local fold, fold_error =
		from_fold.fold_from_input_args(args)

	local is_valid, errors
	if not args.inherit then
		is_valid, errors =
			command.validate_fold_file(fold, false)
	else
		is_valid, errors =
			command.validate_fold_file_inherited(fold, false)
	end

	if is_valid then
		command.print_fold_validation_success(args.input)
	else
		command.print_fold_validation_failure(args.input)
		command.print_fold_validation_errors(errors)
	end

	return fold, fold_error
end

return command
