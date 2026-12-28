-- @file lavapipe.lua.
-- @brief Defines lavapipe Third Party.
-- @author Spices.

-- Current Folder Directory
local current_dir = debug.getinfo(1, "S").source:sub(2):match("(.*/)") or "./"

-- Define module
local module = loadfile(current_dir .. "vender_base.lua")().NewModule("lavapipe")

-- Solution Root
local solution_root = _MAIN_SCRIPT_DIR

if os.target() == "windows" then

    -- Includes
    module.includes = {}

    -- Library Directories
    module.library_dirs = {}

    -- Library Dependencies
    module.libraries = {}

    -- Pre Build Commands
    module.prebuild_commands = {
        '{COPYFILE} "' .. solution_root .. '/Neptune/vendor/lavapipe/lib/x64/vulkan_lvp.dll" "%{cfg.targetdir}"',              -- Library: vulkan_lvp
        '{COPYFILE} "' .. solution_root .. '/Neptune/vendor/lavapipe/lib/x64/lvp_icd.x86_64.json" "%{cfg.targetdir}"',         -- Config: vulkan_lvp json
    }

end

return module