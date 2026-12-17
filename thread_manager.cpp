#include "thread_manager.h"
#include <iostream>
#include <Windows.h>

// ---------- Функции потоков ----------
// static — видны только внутри этого файла

static DWORD WINAPI ThreadOne(LPVOID param)
{
    std::cout << "Thread 1: CPU information" << std::endl;

    SYSTEM_INFO info{};
    GetSystemInfo(&info);

    std::cout << "Processors: "
        << info.dwNumberOfProcessors
        << std::endl;

    return 0;
}

static DWORD WINAPI ThreadTwo(LPVOID param)
{
    std::cout << "Thread 2: Memory information" << std::endl;

    MEMORYSTATUSEX memory{};
    memory.dwLength = sizeof(memory);

    if (GlobalMemoryStatusEx(&memory))
    {
        std::cout << "RAM load: "
            << memory.dwMemoryLoad
            << "%" << std::endl;
    }

    return 0;
}

static DWORD WINAPI ThreadThree(LPVOID param)
{
    std::cout << "Thread 3: Process information" << std::endl;

    std::cout << "Current PID: "
        << GetCurrentProcessId()
        << std::endl;

    return 0;
}

// ---------- Запуск всех потоков ----------

void createThred()
{
    HANDLE threads[3]{};

    threads[0] = CreateThread(NULL, 0, ThreadOne, NULL, 0, NULL);
    threads[1] = CreateThread(NULL, 0, ThreadTwo, NULL, 0, NULL);
    threads[2] = CreateThread(NULL, 0, ThreadThree, NULL, 0, NULL);

    // Проверяем, что все три создались
    for (int i = 0; i < 3; ++i)
    {
        if (threads[i] == NULL)
        {
            std::cout << "Thread " << (i + 1)
                << " creation error: "
                << GetLastError()
                << std::endl;
        }
    }

    // Ждём все три сразу. WAIT_OBJECT_0 == 0 (все завершились)
    DWORD waitResult = WaitForMultipleObjects(
        3,
        threads,
        TRUE,       // bWaitAll = TRUE — ждать все
        INFINITE
    );

    if (waitResult == WAIT_FAILED)
    {
        std::cout << "WaitForMultipleObjects failed: "
            << GetLastError()
            << std::endl;
    }

    // Закрываем только те хэндлы, что были созданы
    for (int i = 0; i < 3; ++i)
    {
        if (threads[i] != NULL)
        {
            CloseHandle(threads[i]);
        }
    }

    std::cout << "All tasks completed!" << std::endl;
}