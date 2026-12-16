/*==============================================================================

   頂点管理 [RasterScroll.cpp]
														 Author :
														 Date   :
--------------------------------------------------------------------------------

==============================================================================*/
#include "RasterScroll.h"
#include "sprite.h"
#include "Camera.h"
#include "texture.h"

//*****************************************************************************
// マクロ定義
//*****************************************************************************

//*****************************************************************************
// プロトタイプ宣言
//*****************************************************************************


//*****************************************************************************
// グローバル変数
//*****************************************************************************

//=============================================================================
// 初期化処理
//=============================================================================
HRESULT RasterScroll::Init(void)
{
	// テクスチャ読み込み
	int Texture = TextureLoad(L"asset\\texture\\texture.jpg");

	//シェーダー読み込み
	//CreateVertexShader(&VertexShader, &VertexLayout, "ZukeiVS.cso");
	//CreatePixelShader(&PixelShader, "ZukeiPS.cso");
	CreateVertexShader(&VertexShader, &VertexLayout, "unlitTextureVS.cso");
	CreatePixelShader(&PixelShader, "RasterScrollPS.cso");

	//2Dオブジェクト初期化

	Position = XMFLOAT3(SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2, 0.0f);
	Color = XMFLOAT4(1.0f, 1.0f, 1.0f, 1.0f);
	Scale = XMFLOAT2(1.0f, 1.0f);
	Size = XMFLOAT2(SCREEN_WIDTH, SCREEN_HEIGHT);

	Rotate = 0.0f;
	TexID = Texture;

	Parameter = XMFLOAT4(0.05f, 0.02f, 0.0f, 0.02f);

	return S_OK;
}

//=============================================================================
// 終了処理
//=============================================================================
void RasterScroll::Finalize(void)
{
	VertexLayout->Release();
	VertexShader->Release();
	PixelShader->Release();

}

//=============================================================================
// 更新処理
//=============================================================================
void RasterScroll::Update(void)
{
	ImGui::SetNextWindowSize(ImVec2(300, 150), ImGuiCond_FirstUseEver);
	ImGui::Begin("RasterScroll");
	{
		ImGui::SliderFloat("Speed", &Parameter.x, 0.0f, 0.3f, "%.4f");		//先頭ラインの角度の進む速さ
		ImGui::SliderFloat("Line Step", &Parameter.y, 0.0f, 0.1f, "%.4f");	//1ラインごとの角度の増分
		ImGui::SliderFloat("Width", &Parameter.w, 0.0f, 0.1f, "%.4f");		//ずらし幅
	}
	ImGui::End();

	//先頭ラインの角度を毎フレーム進める
	Parameter.z += Parameter.x;
}

//=============================================================================
// 描画処理
//=============================================================================
void RasterScroll::Draw(void)
{

	// 頂点レイアウト設定
	GetDeviceContext()->IASetInputLayout(VertexLayout);
	//頂点シェーダーをセット
	GetDeviceContext()->VSSetShader(VertexShader, NULL, 0);
	//ピクセルシェーダーをセット
	GetDeviceContext()->PSSetShader(PixelShader, NULL, 0);

	//奥行き処理をOFF
	SetDepthEnable(false);

	SetParameter(Parameter);

	// マテリアル設定
	MATERIAL material;
	ZeroMemory(&material, sizeof(material));
	material.Diffuse = XMFLOAT4(1.0f, 1.0f, 1.0f, 1.0f);
	SetMaterial(material);

	{//2Dポリゴン1枚ずつで必要な処理

		//テクスチャをセット
		//ID3D11ShaderResourceView* tex = GetDepthStencil();
		//GetDeviceContext()->PSSetShaderResources(0, 1, &tex);

		//ID3D11ShaderResourceView* tex = GetPeTexture(0);
		//GetDeviceContext()->PSSetShaderResources(0, 1, &tex);

		ID3D11ShaderResourceView* tex = GetTexture(TexID);
		GetDeviceContext()->PSSetShaderResources(0, 1, &tex);

		//平行移動行列の作成（表示座標を決める）
		XMMATRIX	TranslationMatrix = XMMatrixTranslation(
			Position.x, Position.y, 0.0f);

		//回転行列（Z回転）行列の作成
		XMMATRIX	RotationMatrix = XMMatrixRotationZ(XMConvertToRadians(Rotate));

		//スケーリング行列作成（倍率1.0が等倍、0倍はダメ！）
		XMMATRIX	ScalingMatrix = XMMatrixScaling(Scale.x,Scale.y, 1.0f);

		//ワールド行列の作成（ポリゴンの表示の仕方を指定する最終的な行列
		XMMATRIX	WorldMatrix = ScalingMatrix * RotationMatrix * TranslationMatrix;

		//ワールド行列をDirectXへセット
		SetWorldMatrix(WorldMatrix);

		//texのMIPMAP作成
		//GetDeviceContext()->GenerateMips(tex);

		// ポリゴン描画
		DrawSprite(Size, Color);
	}

}
