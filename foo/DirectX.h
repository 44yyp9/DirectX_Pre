#pragma once

#pragma comment(lib,"d3d11.lib")
#pragma comment(lib,"d3dCompiler.lib")
#pragma comment(lib,"d2d1.lib")
#pragma comment(lib,"dwrite.lib")
#include <d3d11_1.h>
#include <d3dcompiler.h>
#include <directxmath.h>
#include <directxcolors.h>
#include <d2d1_1.h>
#include <dwrite.h>
#include <wchar.h>
#include <wrl/client.h>
#include <random>

//--------------------------------------------------------------------------------------
// 構造体
//--------------------------------------------------------------------------------------
struct SimpleVertex
{
    DirectX::XMFLOAT3 Pos;
    DirectX::XMFLOAT3 Normal;
    DirectX::XMFLOAT4 Color;
    DirectX::XMFLOAT2 UV;
    DirectX::XMFLOAT3 Tangent;
};

struct ConstantBuffer
{
    DirectX::XMMATRIX world;
    DirectX::XMMATRIX view;
    DirectX::XMMATRIX projection;
    DirectX::XMFLOAT4 light;
    DirectX::XMFLOAT4 camera;
};

//--------------------------------------------------------------------------------------
// DirectX11クラス：DirectX関係
//--------------------------------------------------------------------------------------
class DirectX11
{
public:
    DirectX11();
    ~DirectX11();
    HRESULT CompileShaderFromFile(const WCHAR* wcFileName, LPCSTR lpEntryPoint, LPCSTR lpShaderModel, ID3DBlob** D3DBlob);
    Microsoft::WRL::ComPtr<ID3D11ShaderResourceView> CreateTextureFromFile(const wchar_t* filename, ID3D11Device* device);
    HRESULT InitDevice();
    void Render();
private:
    DirectX::XMMATRIX CreateOrbitView(float angle, float radius, DirectX::FXMVECTOR target) const;
    //------------------------------------------------------------
    // DirectX11とDirect2D 1.1の初期化
    //------------------------------------------------------------
    Microsoft::WRL::ComPtr<ID3D11DeviceContext> m_D3DDeviceContext;
    Microsoft::WRL::ComPtr<ID2D1DeviceContext> m_D2DDeviceContext;
    Microsoft::WRL::ComPtr<IDXGISwapChain1> m_DXGISwapChain1;
    Microsoft::WRL::ComPtr<ID2D1Bitmap1> m_D2DBitmap1;
    Microsoft::WRL::ComPtr<ID3D11RenderTargetView> m_D3DRenderTargetView;
    Microsoft::WRL::ComPtr<ID3D11DepthStencilView> m_D3DDepthStencilView;
    Microsoft::WRL::ComPtr<ID3D11ShaderResourceView> m_D3DTextureResourceView;
    Microsoft::WRL::ComPtr<ID3D11ShaderResourceView> m_D3DGroundTextureResourceView;
    Microsoft::WRL::ComPtr<ID3D11ShaderResourceView> m_D3DNormalMapResourceView;
    Microsoft::WRL::ComPtr<ID3D11ShaderResourceView> m_D3DHeightMapResourceView;
    //ここにオブジェクトの情報あるの明らかにおかしい
    Microsoft::WRL::ComPtr<ID3D11VertexShader> m_D3DVertexShader;
    Microsoft::WRL::ComPtr<ID3D11PixelShader> m_D3DPixelShader;
    Microsoft::WRL::ComPtr<ID3D11VertexShader> m_D3DGroundVertexShader;
    Microsoft::WRL::ComPtr<ID3D11PixelShader> m_D3DGroundPixelShader;
    Microsoft::WRL::ComPtr<ID3D11InputLayout> m_D3DInputLayout;
    Microsoft::WRL::ComPtr<ID3D11Buffer> m_D3DVertexBuffer;
    Microsoft::WRL::ComPtr<ID3D11Buffer> m_D3DIndexBuffer;
    Microsoft::WRL::ComPtr<ID3D11Buffer> m_D3DGroundVertexBuffer;
    Microsoft::WRL::ComPtr<ID3D11Buffer> m_D3DGroundIndexBuffer;
    Microsoft::WRL::ComPtr<ID3D11Buffer> m_D3DConstantBuffer;
    DirectX::XMMATRIX m_matWorld;
    DirectX::XMMATRIX m_matView;
    DirectX::XMMATRIX m_matProjection;

    //------------------------------------------------------------
    // DirectWriteの初期化
    //------------------------------------------------------------
    Microsoft::WRL::ComPtr<IDWriteTextFormat> m_DWriteTextFormat;
    Microsoft::WRL::ComPtr<ID2D1SolidColorBrush> m_D2DSolidBrush;

    //------------------------------------------------------------
    // 定数
    //------------------------------------------------------------
    // 立方体は面ごとに法線とUVが異なるため、頂点を共有しない。
    const int m_iVertexNum = 6 * 4;
    const int m_iIndexNum = 6;
};
