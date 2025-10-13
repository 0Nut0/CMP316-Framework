

Texture2D texture0 : register(t0);
SamplerState sampler0 : register(s0);

cbuffer LightBuffer
{
    float4 ambient;
    float4 diffuse;
    float3 position;
    float padding;
    
};

struct Input
{
    float4 position : POSITION;
    float2 texture : TEXCOORD0;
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
	// Sample the texture. Calculate light intensity and colour, return light*texture for final pixel colour.
    float4 textureColour = texture0.Sample(sampler0, input.texture);
    float3 lightVector = normalize(position - input.worldPos);
    float4 lightColour = ambient + calculateLighting(lightVector, input.normal, diffuse);
	
    return lightColour * textureColour;
}
