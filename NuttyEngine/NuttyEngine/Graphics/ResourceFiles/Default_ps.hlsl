

Texture2D texture0 : register(t0);
SamplerState sampler0 : register(s0);


struct Material
{
    Texture2D albedo;
    Texture2D metallic;
};






Material mat : register(t2);






cbuffer LightBuffer : register(b0)
{
    float4 ambient;
    float4 diffuse;
    float3 position;
    float padding;
    
};

struct Input
{
    float4 position : POSITION;
    float2 tex : TEXCOORD0;
    float3 normal : NORMAL;
    float3 worldPos : TEXCOORD1;
    
};

float4 calculateLighting(float3 lightDirection, float3 normal, float4 ldiffuse)
{
    float intensity = saturate(dot(normal, lightDirection));
    float4 colour = saturate(ldiffuse * intensity);
    return colour;
}

float4 main(Input input) : SV_TARGET
{
    return float4(1, 0, 1, 1);   
	// Sample the texture. Calculate light intensity and colour, return light*texture for final pixel colour.
 
}
