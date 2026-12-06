-- @file VK_ICD_NEPTUNE_software Premake.
-- @brief Defines details of the VK_ICD_NEPTUNE_software Solution Building.
-- @author Spices.

local icdName = "VK_ICD_NEPTUNE_software"

solution.DefineCppSharedLibrary(icdName, function()

 	-- Building Output Folder.
	targetdir("%{wks.location}/bin/" .. solution.OutputDirectory .. "/Tools/VkICD")

	-- The Solution Target Name.
	targetname(icdName)

	-- The Solution Files.
	files
	{
		-- Source Files.
		"src/**.h",
		"src/**.cpp",

		-- Core Source Files.
		"../src/**.h",
		"../src/**.cpp",
	}

	-- The Solution Additional Include Folder.
	includedirs
	{
		"src",                                                     -- Library: Source Folder.
		"../src",                                                  -- Library: Core Source Folder.
	}

	-- The Solution Additional External Include Folder.
	externalincludedirs
	{
		vendor.Vulkan_Headers.includes,                           -- Library: VulkanSDK Source Folder.
		vendor.Vulkan_Utility_Libraries.includes,                 -- Library: Vulkan Utility Libraries Source Folder.
	}

	-- The Solution Dependency.
	links
	{
		"Vulkan-Utility-Libraries",                                -- Dependency: Vulkan-Utility-Libraries.
	}

end)