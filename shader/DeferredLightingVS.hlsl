#include "common.hlsl"

void main(in VS_IN In, out PS_IN Out)
{

    matrix wvp; //WVP行列作成
    wvp = mul(World, View);
    wvp = mul(wvp, Projection);
    Out.Position = mul(In.Position, wvp); //WVP変換済行列出力

    //頂点色とテクスチャ座標を出力
    Out.TexCoord = In.TexCoord;
    Out.Diffuse = In.Diffuse;

    Out.WorldPosition = float4(0.0, 0.0, 0.0, 0.0);
    Out.Normal = float4(0.0, 0.0, 0.0, 0.0);
    Out.LightPosition = float4(0.0, 0.0, 0.0, 0.0);
}
