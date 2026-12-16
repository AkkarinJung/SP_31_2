#include "common.hlsl"
Texture2D g_TextureDiffuse : register(t0); //テクスチャ0番
Texture2D g_TextureNormal : register(t1); //テクスチャ1番
Texture2D g_TextureWorld : register(t2); //テクスチャ2番(ピクセルのワールド座標)
SamplerState g_SamplerState : register(s0); //サンプラー0番
void main(in PS_IN In, out float4 outDiffuse : SV_Target)
{
    //ピクセル色を取得
    float4 diffuse = g_TextureDiffuse.Sample(g_SamplerState, In.TexCoord);
    //ピクセル法線を取得
    float3 normal = g_TextureNormal.Sample(g_SamplerState, In.TexCoord).xyz;
    normal.xyz = normalize(normal.xyz);

    //平行光源として明るさを計算
    float light = saturate(-dot(normal.xyz, Light.Direction.xyz));
    //ライトの色とピクセルの色と明るさとライトの環境光を反映
    outDiffuse.rgb = Light.Diffuse.rgb * diffuse.rgb * light + Light.Ambient.rgb;
    //ピクセルのαを出力
    outDiffuse.a = diffuse.a;

    //スペキュラ（ブリンフォン）
    //ピクセルのワールド座標を取得
    float3 worldPos = g_TextureWorld.Sample(g_SamplerState, In.TexCoord).xyz;
    //視線ベクトル（カメラ→ピクセル）
    float3 eyev = normalize(worldPos - CameraPosition.xyz);
    //ハーフベクトル（視線ベクトル＋ライトベクトル）
    float3 halfv = normalize(eyev + Light.Direction.xyz);
    //法線とハーフベクトルの角度から鏡面反射の強さを計算
    float specular = saturate(-dot(normal.xyz, halfv));
    specular = pow(specular, 30.0f);
    //スペキュラを加算
    outDiffuse.rgb += specular;
}
