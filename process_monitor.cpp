#include <iostream>
#include <Windows.h>
#include <TlHelp32.h>
#include "process_monitor.h"

void findProcess(const std::string& processName) {
	HANDLE snapshot = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);

	if (snapshot == INVALID_HANDLE_VALUE) {
		std::cout << "Snapshot error: " << GetLastError() << std::endl;
		return;
	}

	std::wstring wname(processName.begin(), processName.end());

	PROCESSENTRY32 entry{};
	entry.dwSize = sizeof(entry);

	bool found = false;

	if (Process32First(snapshot, &entry)) {
		do {
			if (_wcsicmp(
				entry.szExeFile,
				wname.c_str()
			) == 0) {
				std::wcout << L"Found: " << entry.szExeFile << L" | PID: " << entry.th32ProcessID 
					<< " | Threads: " << entry.cntThreads << std::endl;

				found = true;
			}
		} while (Process32Next(snapshot, &entry));
	}

	if (!found) {
		std::wcout << L"Process not found" << std::endl;
	}

	CloseHandle(snapshot);
}

void listProcesses() {
	HANDLE snapshot = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);

	if (snapshot == INVALID_HANDLE_VALUE) {
		std::cout << "Snapshot error: " << GetLastError() << std::endl;
		return;
	}

	PROCESSENTRY32 entry{};
	entry.dwSize = sizeof(entry);

	if (Process32First(snapshot, &entry)) {
		do {
			std::cout << "PID: " << entry.th32ProcessID << " | Name: ";
			std::wcout << entry.szExeFile << std::endl;
		} while (Process32Next(snapshot, &entry));
	}

	CloseHandle(snapshot);
}