-- @file ffmpeg.lua.
-- @brief Defines ffmpeg Third Party.
-- @author Spices.

-- Current Folder Directory
local current_dir = debug.getinfo(1, "S").source:sub(2):match("(.*/)") or "./"

-- Define module
local module = loadfile(current_dir .. "vender_base.lua")().NewModule("ffmpeg")

-- Solution Root
local solution_root = _MAIN_SCRIPT_DIR

if os.target() == "windows" then

    -- Includes
    module.includes = {
        solution_root .. "/Neptune/vendor/ffmpeg/win64/include",                              -- Include: ffmpeg
    }

    -- Library Directories
    module.library_dirs = {
        solution_root .. "/Neptune/vendor/ffmpeg/win64/lib",                                  -- Library: ffmpeg
    }

    -- Library Dependencies
    module.libraries = {
        "avcodec",                                                                            -- Library: avcodec
        "avdevice",                                                                           -- Library: avdevice
        "avfilter",                                                                           -- Library: avfilter
        "avformat",                                                                           -- Library: avformat
        "avutil",                                                                             -- Library: avutil
        "swresample",                                                                         -- Library: swresample
        "swscale",                                                                            -- Library: swscale
    }

    -- Pre Build Commands
    module.prebuild_commands = {
        '{COPYFILE} "' .. solution_root .. '/Neptune/vendor/ffmpeg/win64/bin/avcodec-62.dll" "%{cfg.targetdir}"',               -- Library: avcodec
        '{COPYFILE} "' .. solution_root .. '/Neptune/vendor/ffmpeg/win64/bin/avdevice-62.dll" "%{cfg.targetdir}"',              -- Library: avdevice
        '{COPYFILE} "' .. solution_root .. '/Neptune/vendor/ffmpeg/win64/bin/avfilter-11.dll" "%{cfg.targetdir}"',              -- Library: avfilter
        '{COPYFILE} "' .. solution_root .. '/Neptune/vendor/ffmpeg/win64/bin/avformat-62.dll" "%{cfg.targetdir}"',              -- Library: avformat
        '{COPYFILE} "' .. solution_root .. '/Neptune/vendor/ffmpeg/win64/bin/avutil-60.dll" "%{cfg.targetdir}"',                -- Library: avutil
        '{COPYFILE} "' .. solution_root .. '/Neptune/vendor/ffmpeg/win64/bin/swresample-6.dll" "%{cfg.targetdir}"',             -- Library: swresample
        '{COPYFILE} "' .. solution_root .. '/Neptune/vendor/ffmpeg/win64/bin/swscale-9.dll" "%{cfg.targetdir}"',                -- Library: swscale
    }

end

return module