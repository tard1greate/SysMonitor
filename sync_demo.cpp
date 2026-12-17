#include "sync_demo.h"
#include <iostream>
#include <Windows.h>

//Без синхронизации
static int g_counterNoLock = 0;

static DWORD WINAPI IncrementNoLock(LPVOID) {
	for (int i = 0; i < 1000000; ++i) {
		++g_counterNoLock;
	}
	return 0;
}

void runSync_NoLock() {
	g_counterNoLock = 0;
	
	HANDLE threads[2]{};
	threads[0] = CreateThread(NULL, 0, IncrementNoLock, NULL, 0, NULL);
	threads[1] = CreateThread(NULL, 0, IncrementNoLock, NULL, 0, NULL);

	if (threads[0] == NULL || threads[1] == NULL) {
		std::cout << "Thread creation error: " << GetLastError() << std::endl;
		for (int i = 0; i < 2; ++i) {
			if (threads[i]) { WaitForSingleObject(threads[i], INFINITE); CloseHandle(threads[i]); }
		}
		return;
	}

	WaitForMultipleObjects(2, threads, TRUE, INFINITE);
	std::cout << "Counter (no lock):      " << g_counterNoLock << "    (ожидалось 2000000)\n";
	CloseHandle(threads[0]);
	CloseHandle(threads[1]);
}

//С критической секцией
static int g_counterCS = 0;
static CRITICAL_SECTION g_cs;

static DWORD WINAPI IncrementCS(LPVOID) {
	for (int i = 0; i < 1000000; ++i) {
		EnterCriticalSection(&g_cs);
		++g_counterCS;
		LeaveCriticalSection(&g_cs);
	}
	return 0;
}

void runSync_CriticalSection() {
	g_counterCS = 0;
	InitializeCriticalSection(&g_cs);

	HANDLE threads[2]{};
	threads[0] = CreateThread(NULL, 0, IncrementCS, NULL, 0, NULL);
	threads[1] = CreateThread(NULL, 0, IncrementCS, NULL, 0, NULL);

	if (threads[0] == NULL || threads[1] == NULL) {
		std::cout << "Thread creation error: " << GetLastError() << std::endl;
		for (int i = 0; i < 2; ++i) {
			if (threads[i]) { WaitForSingleObject(threads[i], INFINITE); CloseHandle(threads[i]); }
		}
		DeleteCriticalSection(&g_cs);
		return;
	}

	WaitForMultipleObjects(2, threads, TRUE, INFINITE);
	std::cout << "Counter (critical):      " << g_counterCS << "    (ожидалось 2000000)\n";
	CloseHandle(threads[0]);
	CloseHandle(threads[1]);
	DeleteCriticalSection(&g_cs);
}

//С mutex
static int g_counterMutex = 0;
static HANDLE g_mutex = NULL;

static DWORD WINAPI IncrementMutex(LPVOID) {
	for (int i = 0; i < 1000000; ++i) {
		DWORD r = WaitForSingleObject(g_mutex, INFINITE);
		if (r != WAIT_OBJECT_0) return 1;
		++g_counterMutex;
		ReleaseMutex(g_mutex);
	}
	return 0;
}

void runSync_Mutex() {
	g_counterMutex = 0;
	g_mutex = CreateMutexW(NULL, FALSE, NULL);
	if (g_mutex == NULL) {
		std::cout << "Mutex creation error: " << GetLastError() << std::endl;
		return;
	}

	HANDLE threads[2]{};
	threads[0] = CreateThread(NULL, 0, IncrementMutex, NULL, 0, NULL);
	threads[1] = CreateThread(NULL, 0, IncrementMutex, NULL, 0, NULL);

	if (threads[0] == NULL || threads[1] == NULL) {
		std::cout << "Thread creation error: " << GetLastError() << std::endl;
		for (int i = 0; i < 2; ++i) {
			if (threads[i]) { WaitForSingleObject(threads[i], INFINITE); CloseHandle(threads[i]); }
		}
		CloseHandle(g_mutex);
		return;
	}

	WaitForMultipleObjects(2, threads, TRUE, INFINITE);
	std::cout << "Counter (mutex):      " << g_counterMutex << "    (ожидалось 2000000)\n";
	CloseHandle(threads[0]);
	CloseHandle(threads[1]);
	CloseHandle(g_mutex);
}

//Event - мониторинг с остановкой по Enter
static HANDLE g_stopEvent = NULL;

static DWORD WINAPI monitoringThread(LPVOID) {
	std::cout << "Monitoring started!\n";

	while (true) {
		DWORD r = WaitForSingleObject(g_stopEvent, 1000);
		if (r == WAIT_OBJECT_0) break;
		if (r == WAIT_TIMEOUT) {
			std::cout << "Collection system information...\n";
		}
		else {
			std::cout << "Wait error: " << GetLastError() << std::endl;
			return 1;
		}
	}

	std::cout << "Monitoring stopped!\n";
	return 0;
}

void runSync_Event() {
	g_stopEvent = CreateEventW(NULL, TRUE, FALSE, NULL);
	if (g_stopEvent == NULL) {
		std::cout << "Event creation error: " << GetLastError() << std::endl;
		return;
	}

	HANDLE thread = CreateThread(NULL, 0, monitoringThread, NULL, 0, NULL);
	if (thread == NULL) {
		std::cout << "Thread creation error: " << GetLastError() << std::endl;
		CloseHandle(g_stopEvent);
		return;
	}

	std::cout << "Press ENTER to stop..." << std::endl;
	std::cin.get();

	SetEvent(g_stopEvent);
	WaitForSingleObject(thread, INFINITE);

	CloseHandle(thread);
	CloseHandle(g_stopEvent);
}

// Логирование под критической секцией
static CRITICAL_SECTION g_logSection;
static bool g_logInit = false;

static void SaveLog(const char* message) {
	EnterCriticalSection(&g_logSection);

	CreateDirectoryW(L"Logs", NULL);

	HANDLE file = CreateFileW(
		L"Logs\\logs.txt",
		FILE_APPEND_DATA,
		FILE_SHARE_READ,
		NULL,
		OPEN_ALWAYS,
		FILE_ATTRIBUTE_NORMAL,
		NULL
	);

	if (file == INVALID_HANDLE_VALUE) {
		std::cout << "Log error: " << GetLastError() << std::endl;
		LeaveCriticalSection(&g_logSection);
		return;
	}

	DWORD written = 0;
	BOOL ok = WriteFile(
		file,
		message,
		static_cast<DWORD>(strlen(message)),
		&written,
		NULL
	);

	if (!ok) {
		std::cout << "Write error: " << GetLastError() << std::endl;
	}

	CloseHandle(file);
	LeaveCriticalSection(&g_logSection);
}

void runSync_Log() {
	if (!g_logInit) {
		InitializeCriticalSection(&g_logSection);
		g_logInit = true;
	}

	SaveLog("=== Log demo started ===\r\n");
	SaveLog("Line 1: System information collected.\r\n");
	SaveLog("Line 2: Process list checked.\r\n");
	SaveLog("=== Log demo finished ===\r\n");

	std::cout << "Log written to Logs\\logs.txt" << std::endl;
}