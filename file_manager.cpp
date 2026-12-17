#include <iostream>
#include <Windows.h>
#include "file_manager.h"
#include <cstring>

static bool createLogFile(const wchar_t* path) {
	HANDLE file = CreateFileW(
		path,
		GENERIC_WRITE,
		FILE_SHARE_READ,
		NULL,
		CREATE_ALWAYS,
		FILE_ATTRIBUTE_NORMAL,
		NULL
	);

	if (file == INVALID_HANDLE_VALUE) {
		std::cout << "File creation error: " << GetLastError() << std::endl;
		return false;
	}

	std::cout << "File created successfully!\n";
	CloseHandle(file);
	return true;
}

static bool writeToLogFile(const wchar_t* path) {
	HANDLE file = CreateFileW(
		path,
		GENERIC_WRITE,
		FILE_SHARE_READ,
		NULL,
		CREATE_ALWAYS,
		FILE_ATTRIBUTE_NORMAL,
		NULL
	);

	if (file == INVALID_HANDLE_VALUE) {
		std::cout << "File creation error: " << GetLastError() << std::endl;
		return false;
	}

	const char* text = "Windows System Monitor started!\r\n"
		"System information write.\r\n";
	
	DWORD bytesWritten = 0;
	BOOL result = WriteFile(
		file,
		text,
		static_cast<DWORD>(strlen(text)),
		&bytesWritten,
		NULL
	);

	if (!result) {
		std::cout << "Write error: " << GetLastError() << std::endl;
		CloseHandle(file);
		return false;
	}

	std::cout << "Bytes written: " << bytesWritten << std::endl;

	CloseHandle(file);
	return true;
}

static bool readLogFile(const wchar_t* path) {
	HANDLE file = CreateFileW(
		path,
		GENERIC_READ,
		FILE_SHARE_READ,
		NULL,
		OPEN_EXISTING,
		FILE_ATTRIBUTE_NORMAL,
		NULL
	);

	if (file == INVALID_HANDLE_VALUE) {
		std::cout << "File creation error: " << GetLastError() << std::endl;
		return false;
	}

	char buffer[1024]{};
	DWORD bytesRead = 0;

	BOOL result = ReadFile(
		file,
		buffer,
		sizeof(buffer) - 1,
		&bytesRead,
		NULL
	);

	if (!result) {
		std::cout << "Read error: " << GetLastError() << std::endl;
		CloseHandle(file);
		return false;
	}

	buffer[bytesRead] = '\0';
	std::cout << "File content:\n" << buffer << std::endl;

	CloseHandle(file);
	return true;
}

void runFile() {
	const wchar_t* path = L"logs.txt";

	std::cout << "--- 1. Creating file ---\n";
	if (!createLogFile(path)) return;

	std::cout << "--- 2. Writing to file ---\n";
	if (!writeToLogFile(path)) return;

	std::cout << "--- 3. Reading file ---\n";
	readLogFile(path);
}