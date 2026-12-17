#include "core/process.h"
#include <psapi.h>
#include <algorithm>
#include <cctype>

static std::string lower(std::string s) {
    std::transform(s.begin(), s.end(), s.begin(), [](unsigned char c){ return (char)std::tolower(c); });
    return s;
}

DWORD Process::findPidByName(const std::string& name) {
    DWORD pid = 0;
    HANDLE snap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    if (snap == INVALID_HANDLE_VALUE) return 0;
    PROCESSENTRY32 pe{};
    pe.dwSize = sizeof(pe);
    std::string needle = lower(name);
    if (Process32First(snap, &pe)) {
        do {
            std::string exe = lower(pe.szExeFile);
            if (exe == needle) { pid = pe.th32ProcessID; break; }
        } while (Process32Next(snap, &pe));
    }
    CloseHandle(snap);
    return pid;
}

uintptr_t Process::getModuleBase(DWORD pid, const std::string& moduleName) {
    uintptr_t base = 0;
    HANDLE snap = CreateToolhelp32Snapshot(TH32CS_SNAPMODULE | TH32CS_SNAPMODULE32, pid);
    if (snap == INVALID_HANDLE_VALUE) return 0;
    MODULEENTRY32 me{};
    me.dwSize = sizeof(me);
    std::string needle = lower(moduleName);
    if (Module32First(snap, &me)) {
        do {
            std::string mod = lower(me.szModule);
            if (mod == needle) { base = (uintptr_t)me.modBaseAddr; break; }
        } while (Module32Next(snap, &me));
    }
    CloseHandle(snap);
    return base;
}

struct EnumData { DWORD pid; HWND hwnd; };

static BOOL CALLBACK enumWndProc(HWND hwnd, LPARAM lparam) {
    auto* data = reinterpret_cast<EnumData*>(lparam);
    DWORD wpid = 0;
    GetWindowThreadProcessId(hwnd, &wpid);
    if (wpid == data->pid && IsWindowVisible(hwnd) && GetWindow(hwnd, GW_OWNER) == nullptr) {
        data->hwnd = hwnd;
        return FALSE;
    }
    return TRUE;
}

HWND Process::findWindowByPid(DWORD pid) {
    EnumData data{ pid, nullptr };
    EnumWindows(enumWndProc, reinterpret_cast<LPARAM>(&data));
    return data.hwnd;
}

struct TitleEnum { std::string needle; HWND hwnd; };
static BOOL CALLBACK enumTitleProc(HWND hwnd, LPARAM lp) {
    auto* d = reinterpret_cast<TitleEnum*>(lp);
    if (!IsWindowVisible(hwnd)) return TRUE;
    char buf[256] = {};
    GetWindowTextA(hwnd, buf, sizeof(buf));
    std::string t = lower(buf);
    if (t.find(d->needle) != std::string::npos) { d->hwnd = hwnd; return FALSE; }
    return TRUE;
}

HWND Process::findWindowByTitleContains(const std::string& part) {
    TitleEnum d{ lower(part), nullptr };
    EnumWindows(enumTitleProc, reinterpret_cast<LPARAM>(&d));
    return d.hwnd;
}

std::vector<ProcessInfo> Process::listProcesses() {
    std::vector<ProcessInfo> out;
    HANDLE snap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    if (snap == INVALID_HANDLE_VALUE) return out;
    PROCESSENTRY32 pe{}; pe.dwSize = sizeof(pe);
    if (Process32First(snap, &pe)) {
        do {
            ProcessInfo p; p.pid = pe.th32ProcessID; p.name = pe.szExeFile; out.push_back(p);
        } while (Process32Next(snap, &pe));
    }
    CloseHandle(snap);
    return out;
}

bool Process::isProcessRunning(DWORD pid) {
    if (!pid) return false;
    HANDLE h = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
    if (!h) return false;
    DWORD code = 0;
    bool running = GetExitCodeProcess(h, &code) && code == STILL_ACTIVE;
    CloseHandle(h);
    return running;
}
