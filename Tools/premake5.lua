group "Tools"

if os.target() ~= "emscripten" then

group "VkICD"
    include "VkICD"
group ""
group "VkLayer"
    include "VkLayer"
group ""

end

group ""