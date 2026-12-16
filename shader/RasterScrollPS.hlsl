#include "common.hlsl"

SamplerState    g_SamplerState : register(s0);  //テクスチャサンプラー０番
Texture2D   g_Texture : register(t0);           //テクスチャ０番
Texture2D g_TextureFur : register(t1);          //ファーテクスチャ

void main(in PS_IN In, out float4 outDiffuse : SV_Target)
{
    #define     SCREEN_WIDTH (1280.0f)
    #define     SCREEN_HEIGHT (720.0f)

    float   LineNo = In.TexCoord.y / (1.0f / SCREEN_HEIGHT); //このピクセルは何ライン目か
    float   Kakudo = Parameter.z + (LineNo * Parameter.y);   //先頭ラインの角度＋角度の増分
    float Scroll = cos(Kakudo) * Parameter.w;                //cos(Θ)*ずらし幅

    //本来よりScrollだけずれた位置からテクスチャを取得する
    outDiffuse = g_Texture.Sample(g_SamplerState, float2(In.TexCoord.x + Scroll, In.TexCoord.y));

}
