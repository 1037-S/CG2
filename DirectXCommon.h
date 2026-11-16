#pragma once
#include "Logger.h"
#include "WinApp.h"


#include <dxgidebug.h>
#include <dxcapi.h>
#include <d3d12.h>
#include <dxgi1_6.h>
#include <wrl.h>
#include <array>
#include <thread>
#include "externals/DirectXTex/DirectXTex.h"
#include "externals/DirectXTex/d3dx12.h"
#ifdef USE_IMGUI
// Imgui
#include "externals/imgui/imgui.h"
#include "externals/imgui/imgui_impl_dx12.h"
#include "externals/imgui/imgui_impl_win32.h"
extern IMGUI_IMPL_API LRESULT ImGui_ImplWin32_WndProcHandler(
	HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam);
#endif // USE_IMGUI
// ファイルやシステムに関する操作を行うライブラリ
#include <filesystem>
// ファイルに書いたり読んだりするライブラリ
#include <fstream>
// 時間を扱うライブラリ
#include <chrono>

// DirectXの基盤
class DirectXCommon
{
public: 
	// namespaceを省略
	template <class T> using ComPtr = Microsoft::WRL::ComPtr<T>;

public:// メンバ関数
	[[nodiscard]]


	//// ゲッター
	//uint32_t GetDescriptorSizeSRV() const { return descriptorSizeSRV; }
	//uint32_t GetDescriptorSizeRTV() const { return descriptorSizeRTV; }
	//uint32_t GetDescriptorSizeDSV() const { return descriptorSizeDSV; }


	ComPtr<ID3D12DescriptorHeap> CreateDescriptorHeap(
		D3D12_DESCRIPTOR_HEAP_TYPE heaptype,
		UINT numDescriptors, bool shaderVisible
	);

	static D3D12_CPU_DESCRIPTOR_HANDLE GetCPUDescriptorHandle(
		ComPtr<ID3D12DescriptorHeap>& descriptorHeap, uint32_t descriptorSize, uint32_t index);
	static D3D12_GPU_DESCRIPTOR_HANDLE GetGPUDescriptorHandle(
		ComPtr<ID3D12DescriptorHeap>& descriptorHeap, uint32_t descriptorSize, uint32_t index);

	/// <summary>
	/// SRVの指定番号のCPUデスクリプタハンドルを取得
	/// </summary>
	D3D12_CPU_DESCRIPTOR_HANDLE GetSRVCPUDescriptorHandle(uint32_t index);

	/// <summary>
	/// SRVの指定番号のGPUデスクリプタハンドルを取得
	/// </summary>
	D3D12_GPU_DESCRIPTOR_HANDLE GetSRVGPUDescriptorHandle(uint32_t index);

	/// <summary>
	/// RTVの指定番号のCPUデスクリプタハンドルを取得
	/// </summary>
	D3D12_CPU_DESCRIPTOR_HANDLE GetRTVCPUDescriptorHandle(uint32_t index);

	/// <summary>
	/// RTVの指定番号のGPUデスクリプタハンドルを取得
	/// </summary>
	D3D12_GPU_DESCRIPTOR_HANDLE GetRTVGPUDescriptorHandle(uint32_t index);

	/// <summary>
	/// DSVの指定番号のCPUデスクリプタハンドルを取得
	/// </summary>
	D3D12_CPU_DESCRIPTOR_HANDLE GetDSVCPUDescriptorHandle(uint32_t index);

	/// <summary>
	/// DSVの指定番号のGPUデスクリプタハンドルを取得
	/// </summary>
	D3D12_GPU_DESCRIPTOR_HANDLE GetDSVGPUDescriptorHandle(uint32_t index);

	ComPtr<IDxcBlob> CompileShader(
		// compilerするShaderファイルへのパス
		const std::wstring& filePath,
		// Compilerに使用するProfile
		const wchar_t* profile
	);

	// 頂点関数
	ComPtr<ID3D12Resource>CreateBufferResouce(size_t sizeInBytes);

	ComPtr<ID3D12Resource> CreateTextureResource(const DirectX::TexMetadata& metdata);

	ComPtr<ID3D12Resource>UploadTextureData(const ComPtr<ID3D12Resource> texture, const DirectX::ScratchImage& mipImages);

	/// <summary>
	/// textureファイルの読み込み
	/// </summary>
	/// <param name="filePath">textureファイルへのパス</param>
	/// <returns>読み込まれたtextureデータ</returns>
	static DirectX::ScratchImage LoadTexture(const std::string& filePath);

	// 初期化関数

	void Initialize(WinApp* winApp);

	//void LogInitialize();
	void DeviceInitialize();
	void CommandInitialize();
	void SwapChainBuild();
	void DepthBufferBuild();
	void DescriptorHeapBuild();

	void RenderTargetViewInitialize();
	void DelimiterSeparatedValuesInitialize();
	void FenceInitialize();
	void ViewportInitialize();
	void ScissoringInitialize();
	void DXCCompilerInitialize();
	void ImguiInitialize();

	ID3D12Device* GetDevice() const { return device.Get(); }
	ID3D12GraphicsCommandList* GetCommandList() const { return commandList.Get(); }

	// 描画前処理
	void PreDraw();
	// 描画後処理
	void PostDraw();


private:
	// FPS固定初期化
	void InitializeFixFPS();
	// FPS固定更新
	void updateFixFPS();
	// 記録時間(FPS固定用)
	std::chrono::steady_clock::time_point reference_;

	// WindowsAPI
	WinApp* winApp_ = nullptr;

	HRESULT hr;

	std::ofstream logStream;

	// スワップチェーンを生成する
	DXGI_SWAP_CHAIN_DESC1 swapChainDesc{};

	// デバイスの生成
	ComPtr<ID3D12Device> device;
	// DXGIファクトリ
	ComPtr<IDXGIFactory7> dxgiFactory;
	ComPtr<IDXGIAdapter4> useAdapter;
	// コマンドキュー
	ComPtr<ID3D12CommandQueue> commandQueue;
	// コマンドアロケータ
	ComPtr<ID3D12CommandAllocator> commandAllocator;
	// コマンドリスト
	ComPtr<ID3D12GraphicsCommandList> commandList;
	// スワップチェイン
	ComPtr<IDXGISwapChain4> swapChain;

	ComPtr<ID3D12Resource> depthStencilResource;

	ComPtr<ID3D12DescriptorHeap> rtvDescriptorHeap;
	ComPtr<ID3D12DescriptorHeap> srvDescriptorHeap;
	ComPtr<ID3D12DescriptorHeap> dsvDescriptorHeap;

	static const uint32_t rtvElementSize = 2;

	std::array<ComPtr<ID3D12Resource>, rtvElementSize> swapChainResources;
	//ComPtr<ID3D12Resource> swapChainResources[2] = {nullptr};
	

#ifdef USE_IMGUI
	ImGuiIO* io = nullptr;
#endif // USE_IMGUI

	// RTV用のディスクリプタ
	//ComPtr<ID3D12DescriptorHeap> rtvDescriptorHeap;
	D3D12_RENDER_TARGET_VIEW_DESC rtvDesc{};
	// RTVを2つ作るのでディスクリプタを2つ用意
	D3D12_CPU_DESCRIPTOR_HANDLE rtvHandles[rtvElementSize];
	//// SRV用のディスクリプタの数は128。SRVはShader内で触るものなので、ShaderVisibleはtrueである
	//ComPtr<ID3D12DescriptorHeap> srvDescriptorHeap;
	//// DSV用のディスクリプタ
	//ComPtr<ID3D12DescriptorHeap> dsvDescriptorHeap;
	D3D12_DEPTH_STENCIL_VIEW_DESC dsvDesc{};
	ComPtr<ID3D12Fence> fence;
	UINT64 fenceValue = 0;

	HANDLE fenceEvent;

	uint32_t descriptorSizeRTV;
	uint32_t descriptorSizeSRV;
	uint32_t descriptorSizeDSV;

	// ビューポート矩形
	D3D12_VIEWPORT viewport{};
	// シザリング矩形
	D3D12_RECT scissorRect{};

	// dxcUtility
	IDxcUtils* dxcUtils = nullptr;
	// dxcCompiler
	IDxcCompiler3* dxcCompiler = nullptr;
	// デフォルトインクルードハンドラ
	IDxcIncludeHandler* includeHandler = nullptr;

	UINT backBufferIndex;
	//TransitionBarrerの設定
	D3D12_RESOURCE_BARRIER barrier{};

	D3D12_CPU_DESCRIPTOR_HANDLE dsvHandle;

};

