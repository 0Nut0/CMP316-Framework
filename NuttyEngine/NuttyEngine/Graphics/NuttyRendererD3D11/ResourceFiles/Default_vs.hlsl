

cbuffer MatBuffer : register(b0)
{
    matrix worldMat;
    matrix viewMat;
    matrix projectionMat;
};


struct Input
{
    float4 position : POSITION;
    float2 tex : TEXCOORD0;
    float3 normal : NORMAL;
};


struct Output
{
    float4 position : SV_POSITION;
    float2 tex : TEXCOORD0;
    float3 normal : NORMAL;
    float3 worldPos : TEXCOORD1;
    
};



Output main(Input input)
{
    Output output;
    output.position = mul(input.position, worldMat);
    output.position = mul(output.position, viewMat);
    //output.position.z = 0.5f;
    output.position = mul(output.position, projectionMat);
    
    output.tex = input.tex;
    output.normal = normalize(mul(input.normal.xyz, (float3x3) worldMat));
    
    output.worldPos = input.position;
    
    
    
    return output;
}