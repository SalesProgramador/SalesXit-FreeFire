#pragma once
#include <windows.h>
#include <tlhelp32.h>
#include <string>
#include <cstdint>
#include <vector>

struct ProcessInfo {
    DWORD pid = 0;
    std::string name;
    uintptr_t base = 0;
    HWND hwnd = nullptr;
};

class Process {
public:
    static DWORD findPidByName(const std::string& name);
    static uintptr_t getModuleBase(DWORD pid, const std::string& moduleName);
    static HWND findWindowByPid(DWORD pid);
    static HWND findWindowByTitleContains(const std::string& part);
    static std::vector<ProcessInfo> listProcesses();
    static bool isProcessRunning(DWORD pid);
};
