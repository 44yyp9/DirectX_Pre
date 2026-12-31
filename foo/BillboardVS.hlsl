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
    float3 worldCenter = mul(float4(0.0f, 0.0f, 0.0f, 1.0f), world);
    float toCam = camera.xyz - worldCenter;
    float3 forward = normalize(toCam);
    float3 up = float3(0.0f, 1.0f, 0.0f);
    float3 right = normalize(cross(up, forward));
    float3 worldPos = worldCenter + right * pos.x + up * pos.y;
    float4 viewPos = mul(float4(worldPos,1.0f), view);
    viewPos.xy += pos.xy;
    output.pos = mul(viewPos, projection);    
    output.uv = uv;
    return output;
}
