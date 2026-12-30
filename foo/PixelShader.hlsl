Texture2D g_texture : register(t0);

Texture2D g_normalMap : register(t1);

Texture2D g_heightMap : register(t2);

SamplerState g_sampler : register(s0);

cbuffer ConstantBuffer : register(b0)
{
    matrix world;
    matrix view;
    matrix projection;
    float4 light;
    float4 camera;
};

struct VS_OUTPUT
{
    float4 pos : SV_Position;
    float3 lightDirSurface : TEXCOORD1;
    float3 viewDirSurface : TEXCOORD2;
    float2 uv : TEXCOORD;
};

float4 main(VS_OUTPUT input) : SV_TARGET
{
    float3 viewDirSurface = normalize(input.viewDirSurface);
    
    float height = g_heightMap.Sample(g_sampler, input.uv).r;
    float heightFactor = 0.1f;
    float2 offsetUV = viewDirSurface.xy * (height * heightFactor);
    float2 sampledUV = input.uv + offsetUV;
    
    float3 normalTex = g_normalMap.Sample(g_sampler, sampledUV).rgb;
    float3 localNormal = normalTex * 2.0f - 1.0f;
    
    float3 lightDirSurface = normalize(input.lightDirSurface);
        
    float3 lightDir = normalize(light.xyz);
    float lightAmount = saturate(dot(localNormal,lightDirSurface ));
    
    float ambient = 0.3f;
    lightAmount = saturate(lightAmount + ambient);

    float4 texColor = g_texture.Sample(g_sampler, sampledUV);
    return float4(texColor.rgb*lightAmount,texColor.a);
}