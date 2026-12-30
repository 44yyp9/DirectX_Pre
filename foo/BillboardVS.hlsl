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
    float4 pos : SV_POSITION;
    float2 uv : TEXCOORD;
};

VS_OUTPUT main(float4 pos : POSITION, float3 nor : NORMAL, float3 tangent : TANGENT, float2 uv : TEXCOORD)
{
    VS_OUTPUT output = (VS_OUTPUT) 0;
    float4 worldCenter = mul(float4(0.0f, 0.0f, 0.0f, 1.0f), world);
    float4 viewPos = mul(worldCenter, view);
    viewPos.xy += pos.xy;
    output.pos = mul(viewPos, projection);    
    output.uv = uv;
    return output;
}
