#pragma once

#include "main.h"
#include "renderer.h"
#include "model.h"

class Fur
{
protected:
    XMFLOAT3 Position;
    XMFLOAT3 Scale;
    XMFLOAT3 Rotate;
    int      TexID;

    ID3D11VertexShader* VertexShader;   // 頂点シェーダーオブジェクト
    ID3D11PixelShader* PixelShader;    // ピクセルシェーダーオブジェクト
    ID3D11InputLayout* VertexLayout;   // 頂点レイアウトオブジェクト

    XMFLOAT4 Parameter;  // x 現在の繰り返し最大数 y 拡大率 z 繰り返し最大数 w 現在の描画数

    MODEL* Model;

public:
    HRESULT Init(void);
    void Finalize(void);
    void Update(void);
    void Draw(void);
};

