#include <iostream>
#include <Windows.h>
#include "system_info.h"

void showSystemInformation() {
	SetConsoleOutputCP(CP_UTF8);
	SetConsoleCP(CP_UTF8);

	std::cout << "Windows System Monitor" << std::endl;

	DWORD processId = GetCurrentProcessId();

	std::cout << "ID current process: " << processId << std::endl;

	SYSTEM_INFO sysInfo{};

	GetSystemInfo(&sysInfo);

	std::cout << "===== SYSTEM INFORMATION =====" << std::endl;
	std::cout << "Processors: " << sysInfo.dwNumberOfProcessors << std::endl;
	std::cout << "Page size: " << sysInfo.dwPageSize << " bytes" << std::endl;
	std::cout << "Processor architecture: " << sysInfo.wProcessorArchitecture << std::endl;
	std::cout << "Minimum application address: " << sysInfo.lpMinimumApplicationAddress << std::endl;
	std::cout << "Maximum application address: " << sysInfo.lpMaximumApplicationAddress << std::endl;

	MEMORYSTATUSEX memInfo{};
	memInfo.dwLength = sizeof(memInfo);

	if (!GlobalMemoryStatusEx(&memInfo)) {
		DWORD error = GetLastError();
		std::cout << "Error: " << error << std::endl;
	}

	GlobalMemoryStatusEx(&memInfo);

	double totalRAMMB = memInfo.ullTotalPhys / (1024.0 * 1024.0);
	double totalRAMGB = memInfo.ullTotalPhys / (1024.0 * 1024.0 * 1024.0);

	std::cout << totalRAMMB << std::endl;
	std::cout << totalRAMGB << std::endl;

	std::cout << "% Use memory: " << memInfo.dwMemoryLoad << std::endl;
	std::cout << "Virtual memory: " << memInfo.ullAvailPhys << " bytes" << std::endl;

	//DWORD processId = GetCurrentProcessId();
	//HANDLE process = OpenProcess(
	//	PROCESS_QUERY_LIMITED_INFORMATION,
	//	FALSE,
	//	processId
	//);
}