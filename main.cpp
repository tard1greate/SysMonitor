#include <iostream>
#include <Windows.h>
#include <limits>
#include "system_info.h"
#include "process_monitor.h"
#include "thread_manager.h"
#include "file_manager.h"
#include "sync_demo.h"

void printMenu() {
	std::cout << "\n===== Windows System Monitor =====\n";
	std::cout << "1. System Information\n";
	std::cout << "2. Process Monitor\n";
	std::cout << "3. Thread demo\n";
	std::cout << "4. File manager (create/write/read)\n";
	std::cout << "5. Sync: No Lock\n";
	std::cout << "6. Sync: CriticalSection\n";
	std::cout << "7. Sync: Mutex\n";
	std::cout << "8. Sync: Event (monitoring)\n";
	std::cout << "9. Sync: Log file\n";
	std::cout << "10. Child Process monitor\n";
	std::cout << "0. Exit\n";
	std::cout << "Select: ";
}

void processMonitorMenu() {
	int choice = -1;
	while (choice != 0) {
		std::cout << "\n--- Process Monitor ---\n";
		std::cout << "1. List all processes\n";
		std::cout << "2. Find process by name\n";
		std::cout << "0. Back\n";
		std::cout << "Select: ";

		if (!(std::cin >> choice)) {
			std::cin.clear();
			std::cin.ignore((std::numeric_limits<std::streamsize>::max)(), '\n');
			continue;
		}
		std::cin.ignore((std::numeric_limits<std::streamsize>::max)(), '\n');

		switch (choice) {
		case 1:
			listProcesses();
			break;
		case 2: {
			std::cout << "Enter process name (e.g. notepad.exe): ";
			std::string name;
			std::getline(std::cin, name);
			findProcess(name);
			break;
		}
		case 0:
			break;
		default:
			std::cout << "Invalid choice\n";
		}
	}
}

int main() {
	int choice = -1;
	while (choice != 0) {
		printMenu();

		if (!(std::cin >> choice)) {
			std::cin.clear();
			std::cin.ignore((std::numeric_limits<std::streamsize>::max)(), '\n');
			std::cout << "Invalid input\n";
			continue;
		}

		switch (choice) {
		case 1:
			showSystemInformation();
			break;
		case 2:
			processMonitorMenu();
			break;
		case 3:
			createThred();
			break;
		case 4:
			runFile();
			break;
		case 5: 
			runSync_NoLock();             
			break;
		case 6: 
			runSync_CriticalSection();    
			break;
		case 7: 
			runSync_Mutex();              
			break;
		case 8: 
			runSync_Event();              
			break;
		case 9: 
			runSync_Log();                
			break;
		case 0:
			std::cout << "Bye!\n";
			break;
		default:
			std::cout << "Invalid choice\n";
		}

		int counter = 0;
		counter++;
	}

	return 0;
}