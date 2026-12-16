#include "common.hlsl"

SamplerState    g_SamplerState : register(s0);  //テクスチャサンプラー0番
Texture2D   g_Texture : register(t0);           //テクスチャ0番
Texture2D g_TextureFur : register(t1);          //ファーテクスチャ

void main(in PS_IN In, out float4 outDiffuse : SV_Target)
{
    //このピクセルに使う通常のテクセルを取得
    outDiffuse = g_Texture.Sample(g_SamplerState, In.TexCoord);
    //テクセルの情報にピクセルのデフューズ色を乗算する
    outDiffuse *= In.Diffuse;

    if (Parameter.w != 0.0f)//最初の一個はそのまま表示
    { //ファーテクスチャのα値を乗算
        outDiffuse.a *= g_TextureFur.Sample(g_SamplerState, In.TexCoord).a;
    }

//----------------おまけ部分----------------------
    //シェルが増えるごとにα値を減らす
    outDiffuse.a *= 1.1f - (Parameter.w / Parameter.x);


}
