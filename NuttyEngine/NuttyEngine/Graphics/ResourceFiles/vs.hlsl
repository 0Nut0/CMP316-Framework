

cbuffer MatBuffer : register(b0)
{
    matrix worldMat;
    matrix viewMat;
    matrix projectionMat;
};


struct Input
{
    float4 position : POSITION;
    float2 texture : TEXCOORD0;
    float3 normal : NORMAL;
};


struct Output
{
    float4 position : SV_POSITION;
    float2 texture : TEXCOORD0;
    float3 normal : NORMAL;
    float3 worldPos : TEXCOORD1;
    
};



Output main(Input input)
{
    Output output;
    output.position = mul(input.position, worldMat);
    output.position = mul(output.position, viewMat);
    output.position = mul(output.position, projectionMat);
    
    output.texture = input.texture;
    output.normal = normalize(mul(input.normal, (float3x3) worldMat));
    
    output.worldPos = mul(input.position, worldMat).xyz;
    
    
    
    return output;
}