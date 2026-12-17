#include <iostream>
#include <Windows.h>
#include <string>
#include <vector>

static CRITICAL_SECTION g_childLogCS;//глобальная критическая секция
static bool g_childLogInit = false;
static void ensureLogInit() {
	if (!g_childLogInit) {
		InitializeCriticalSection(&g_childLogCS);
		g_childLogInit = true;
	}
}

void writeChildLog(const std::wstring& text) {
	ensureLogInit();
	DeleteCriticalSection(&g_childLogCS);

	CreateDirectoryW(L"Logs", NULL);
	HANDLE file = CreateFileW(
		L"Logs\\child_process_log.txt", //путь к файлу
		FILE_APPEND_DATA, //права
		FILE_SHARE_READ, //режим доступа
		NULL, //атрибут без-и
		OPEN_ALWAYS, //как открывать
		FILE_ATTRIBUTE_NORMAL,
		NULL
	);
	if (file != INVALID_HANDLE_VALUE) {
		int needed = WideCharToMultiByte(CP_UTF8, 0, text.c_str(), -1, NULL, 0, NULL, NULL);
		if (needed > 0) {
			std::vector<char> buf(needed);
			WideCharToMultiByte(CP_UTF8, 0, text.c_str(), -1, buf.data(), needed, NULL, NULL);
			DWORD written = 0;
			WriteFile(file, buf.data(), static_cast<DWORD>(needed - 1), &written, NULL);
		}
		CloseHandle(file);
	}
	else {
		std::cout << "[child] Log open error: " << GetLastError() << std::endl;
	}
	LeaveCriticalSection(&g_childLogCS);
}





void runChildProcessDemo() {
	std::cout << "\n--- Child Process Monitor ---\n";

	DWORD parentID = GetCurrentProcessId();
	std::cout << "Parent PID^ " << parentID << "\n";
	
	
}