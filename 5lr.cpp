#include <windows.h>
#include <iostream>

int main() {
    STARTUPINFOA si;
    PROCESS_INFORMATION pi;

    ZeroMemory(&si, sizeof(si));
    si.cb = sizeof(si);
    ZeroMemory(&pi, sizeof(pi));

    char cmd[] = "notepad.exe";

    std::cout << "Starting process..." << std::endl;

    if (!CreateProcessA(NULL, cmd, NULL, NULL, FALSE, 0, NULL, NULL, &si, &pi)) {
        std::cout << "CreateProcess failed. Error: " << GetLastError() << std::endl;
        return 1;
    }

    std::cout << "Process started. PID: " << pi.dwProcessId << std::endl;
    std::cout << "Waiting for completion (timeout 10 seconds)..." << std::endl;

    // Очікуємо 10 000 мілісекунд (10 секунд)
    DWORD waitResult = WaitForSingleObject(pi.hProcess, 10000);

    if (waitResult == WAIT_TIMEOUT) {
        std::cout << "Time is up! Terminating process forcedly..." << std::endl;
        // Примусове завершення з кодом 999
        TerminateProcess(pi.hProcess, 999);
    } else {
        std::cout << "Process finished by itself." << std::endl;
    }

    // Отримуємо код завершення
    DWORD exitCode;
    if (GetExitCodeProcess(pi.hProcess, &exitCode)) {
        if (exitCode == STILL_ACTIVE) {
            std::cout << "Process is still active (error in logic)." << std::endl;
        } else {
            std::cout << "Exit Code: " << exitCode << std::endl;
            // У Windows код 0 зазвичай означає успіх
            if (exitCode == 0) std::cout << "Status: Success" << std::endl;
            else if (exitCode == 999) std::cout << "Status: Terminated by Timeout" << std::endl;
            else std::cout << "Status: Finished with error/manual close" << std::endl;
        }
    }

    CloseHandle(pi.hProcess);
    CloseHandle(pi.hThread);

    return 0;
}