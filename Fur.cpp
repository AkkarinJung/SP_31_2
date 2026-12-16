#include "Fur.h"
#include "sprite.h"
#include "camera.h"
#include "texture.h"
#include "model.h"
#include "keyboard.h"

//************************************************************
// マクロ定義
//************************************************************
#define	FUR_MAX		(50.0f)		//シェルの数
#define	FUR_SCALE	(0.05f)		//シェルの最大拡大値

//************************************************************
// グローバル変数
//************************************************************

//************************************************************
// 初期化処理
//************************************************************
HRESULT Fur::Init(void)
{
    //シェーダー読み込み
    CreateVertexShader(&VertexShader, &VertexLayout, "FurVS.cso");
    CreatePixelShader(&PixelShader, "FurPS.cso");

    //3Dオブジェクト管理構造体の初期化
    Position = XMFLOAT3(0.0f, 0.2f, -0.5f);
    Rotate = XMFLOAT3(0.0f, 0.0f, 0.0f);
    Scale = XMFLOAT3(0.2f, 0.2f, 0.2f);
    //モデル読み込み
    Model = ModelLoad("asset\\model\\model.fbx");
    // x 現在の繰り返し最大数 y 拡大率 z 繰り返し最大数 w 現在の描画数

    //テクスチャ読み込み
    TexID = TextureLoad(L"asset\\texture\\fur.png");

    Parameter = XMFLOAT4(15.0f, 0.01f, FUR_MAX, 0);

    return S_OK;
}

//************************************************************
// 終了処理
//************************************************************
void Fur::Finalize(void)
{
    //作ったものを解放
    VertexLayout->Release();
    VertexShader->Release();
    PixelShader->Release();

    ModelRelease(Model);
}

//************************************************************
// 更新処理
//************************************************************
void Fur::Update(void)
{
    ImGui::Begin("Fur");
    {
        ImGui::SliderFloat("Shell LOOP", &Parameter.x, 0.0f, FUR_MAX, "%.4f");
        ImGui::SliderFloat("Shell SCALE", &Parameter.y, 0.01f, FUR_SCALE, "%.4f");
    }
    ImGui::End();

    //適当に回転
    if (Keyboard_IsKeyDown(KK_UP))
    {
        Position.z += 0.3f * (1.0f / 60.0f);
    }
    else if (Keyboard_IsKeyDown(KK_DOWN))
    {
        Position.z -= 0.3f * (1.0f / 60.0f);
    }
    if (Keyboard_IsKeyDown(KK_RIGHT))
    {
        Position.x += 0.3f * (1.0f / 60.0f);
    }
    else if (Keyboard_IsKeyDown(KK_LEFT))
    {
        Position.x -= 0.3f * (1.0f / 60.0f);
    }
    if (Keyboard_IsKeyDown(KK_Z))
    {
        Rotate.x += 60.0f * (1.0f / 60.0f);
    }
    else if (Keyboard_IsKeyDown(KK_X))
    {
        Rotate.x -= 60.0f * (1.0f / 60.0f);
    }
}

//************************************************************
// 描画処理
//************************************************************
void Fur::Draw(void)
{
    // 頂点レイアウト設定
    GetDeviceContext()->IASetInputLayout(VertexLayout);

    // 頂点シェーダーをセット
    GetDeviceContext()->VSSetShader(VertexShader, NULL, 0);

    // ピクセルシェーダーをセット
    GetDeviceContext()->PSSetShader(PixelShader, NULL, 0);

    SetDepthEnable(true);   //奥行き処理有効

    //ドーナッツをシェルとして重ねて表示する
    //Parameter.x:最大表示個数
    //Parameter.w:現在の表示個数
    for (Parameter.w = 0; Parameter.w < Parameter.x; Parameter.w += 1)
    {//3Dポリゴン１つずつの処理

        SetParameter(Parameter);

        // 3Dポリゴン1つずつの処理
        // テクスチャをセット
        ID3D11ShaderResourceView* tex = GetTexture(TexID);
        GetDeviceContext()->PSSetShaderResources(1, 1, &tex);//ファー用テクスチャを1番へセット

        // 平行移動行列作成
        XMMATRIX TranslationMatrix =
            XMMatrixTranslation(
                Position.x,
                Position.y,
                Position.z
            );

        // 回転行列作成
        XMMATRIX RotationMatrix =
            XMMatrixRotationRollPitchYaw(
                XMConvertToRadians(Rotate.x),
                XMConvertToRadians(Rotate.y),
                XMConvertToRadians(Rotate.z)
            );

        // スケーリング行列作成
        XMMATRIX ScalingMatrix =
            XMMatrixScaling(
                Scale.x,
                Scale.y,
                Scale.z
            );

        // ワールド行列作成 ※乗算の順番に注意
        XMMATRIX WorldMatrix =
            ScalingMatrix *
            RotationMatrix *
            TranslationMatrix;

        // DirectXへセット
        SetWorldMatrix(WorldMatrix);

        // プリミティブトポロジーの設定
        GetDeviceContext()->IASetPrimitiveTopology(
            D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST
        );

        // マテリアル設定
        MATERIAL material;
        ZeroMemory(&material, sizeof(MATERIAL));
        material.Diffuse = XMFLOAT4(1.0f, 1.0f, 1.0f, 1.0f);
        SetMaterial(material);

        // 描画
        ModelDraw(Model);
    }

}