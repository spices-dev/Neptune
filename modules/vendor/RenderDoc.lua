-- @file RenderDoc.lua.
-- @brief Defines RenderDoc Third Party.
-- @author Spices.

-- Current Folder Directory
local current_dir = debug.getinfo(1, "S").source:sub(2):match("(.*/)") or "./"

-- Define module
local module = loadfile(current_dir .. "vender_base.lua")().NewModule("RenderDoc")

-- Solution Root
local solution_root = _MAIN_SCRIPT_DIR

-- Includes
module.includes = {
    solution_root .. "/Neptune/vendor/RenderDoc/include",                                           -- Include: RenderDoc
}

if os.target() == "windows" then

    -- Pre Build Commands
    module.prebuild_commands = {
        '{COPYFILE} "' .. solution_root .. '/Neptune/vendor/RenderDoc/bin/x64/renderdoc.dll" "%{cfg.targetdir}"',          -- Library: RenderDoc
    }

end

if os.target() == "linux" then

    -- Pre Build Commands
    module.prebuild_commands = {
        '{COPYFILE} "' .. solution_root .. '/Neptune/vendor/RenderDoc/bin/linux/librenderdoc.so" "%{cfg.targetdir}"',      -- Library: RenderDoc
    }

end

if os.target() == "macosx" then

    -- Pre Build Commands
    module.prebuild_commands = {
        '{COPYFILE} "' .. solution_root .. '/Neptune/vendor/RenderDoc/bin/linux/librenderdoc.so" "%{cfg.targetdir}"',      -- Library: RenderDoc
    }

end

return module