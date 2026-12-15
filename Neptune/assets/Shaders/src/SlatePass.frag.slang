/**
* @file SlatePass.frag.slang.
* @brief This Shader Defines SlatePass Fragment Shader Behaver.
* @author Spices.
*/

/************************************Pre Compile*******************************************/

#include "Header/PreRendererLayout.slangh"
#include "Header/SampleDigit.slangh"

/*****************************************************************************************/

/************************************Fragment Input***************************************/

/**
* @brief Fragment Shader Input From Vertex Shader.
*/
struct FSInput
{
    [[vk::location(0)]] float2 texCoord : TEXCOORD0;
};

/*****************************************************************************************/

/************************************Fragment Output**************************************/

/**
* @brief Fragment Shader Output to FrameBuffer.
*/
struct FSOutput
{
    [[vk::location(0)]] float4 outSceneColor : SV_Target0;
};

/*****************************************************************************************/
        
/********************************Descriptor List******************************************/

[[vk::push_constant]] ConstantBuffer<uint> push;

[[vk::binding(0, 1)]] Sampler2D bgImage;

/*****************************************************************************************/
        
/**
* @brief Convert sRGB to Linear.
* 
* @param[in] color sRGB Color.
*
* @retrun Returns Linear color.
*/
float3 SRGBToLinear(float3 color)
{
    float3 low  = color / 12.92f;
    float3 high = pow(max((color + 0.055f) / 1.055f, 0.0f), float3(2.4f));
    float3 mask = step(float3(0.04045f), color);

    return lerp(low, high, mask);
}
        
/**********************************Shader Entry*******************************************/
        
[shader("fragment")]
FSOutput main(FSInput input)
{
    float4 image = bgImage.Sample(input.texCoord);
    
    FSOutput output;
    output.outSceneColor = float4(push == TRANSFER_SRGB ? image.rgb : SRGBToLinear(image.rgb), image.a);
    return output;
}

/*****************************************************************************************/
