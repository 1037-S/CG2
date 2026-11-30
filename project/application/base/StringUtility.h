#pragma once
#include <string>
#include <Windows.h>

// 文字コードユーティリティ
namespace StringUtility {

	std::wstring ConvertString(const std::string& str);

	std::string ConvertString(const std::wstring& str);
}
