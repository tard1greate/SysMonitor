#pragma once
#include <string>
#include <Windows.h>

void runChildProcessDemo();
bool launchChildProcess(const wchar_t* exePath,//полный путь к файлу
    const wchar_t* args,//аргумент ком. строки
    DWORD& outPid,
    HANDLE& outProcess,
    HANDLE& outThread);

void writeChildLog(const std::wstring& text);