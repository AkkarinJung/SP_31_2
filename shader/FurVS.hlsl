#include "common.hlsl"

//エントリー関数
void    main(in VS_IN In, out PS_IN Out)
{

    //頂点座標を「法線方向」に「回数」*「拡大率」分だけ移動
    In.Position.xyz += (In.Normal.xyz * (Parameter.w * Parameter.y));

    //頂点変換処理
    matrix  wvp;    //ワールドビュープロジェクション行列
    wvp = mul(World, View);     //wvp = World行列 * View行列
    wvp = mul(wvp, Projection); //wvp = wvp + Projection行列
    Out.Position = mul(In.Position, wvp); //頂点座標を変換して出力

    //頂点の色を出力
    Out.Diffuse = In.Diffuse;

    //テクスチャ座標を出力
    Out.TexCoord = In.TexCoord;

    Out.WorldPosition = float4(0.0, 0.0, 0.0, 0.0);
    Out.Normal = float4(0.0, 0.0, 0.0, 0.0);
    Out.LightPosition = float4(0.0, 0.0, 0.0, 0.0);
}
