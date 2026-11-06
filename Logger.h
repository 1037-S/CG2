#pragma once
#include "StringUtility.h"
#include <string>
#include <format>
#include <Windows.h>
// ファイルやシステムに関する操作を行うライブラリ
#include <filesystem>

using namespace std;

// ログ出力
namespace Logger {

	void Log(const string& message);
	void Log(const wstring& message);
	void Log(ostream& os, const string& message);
};
//class Logger
//{
//public:
//private:
//};

