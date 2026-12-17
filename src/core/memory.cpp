#include "core/memory.h"
#include <psapi.h>
#include <sstream>
#include <vector>

Memory::~Memory() { detach(); }

bool Memory::attach(DWORD pid) {
    detach();
    process_ = OpenProcess(PROCESS_VM_READ | PROCESS_VM_WRITE | PROCESS_VM_OPERATION | PROCESS_QUERY_INFORMATION, FALSE, pid);
    if (!process_) return false;
    pid_ = pid;
    return true;
}

void Memory::detach() {
    if (process_) {
        CloseHandle(process_);
        process_ = nullptr;
    }
    pid_ = 0;
}

bool Memory::readBuffer(uintptr_t addr, void* buffer, size_t size) const {
    if (!process_ || !addr || !buffer || !size) return false;
    SIZE_T read = 0;
    return ReadProcessMemory(process_, reinterpret_cast<LPCVOID>(addr), buffer, size, &read) && read == size;
}

bool Memory::writeBuffer(uintptr_t addr, const void* buffer, size_t size) const {
    if (!process_ || !addr || !buffer || !size) return false;
    SIZE_T written = 0;
    return WriteProcessMemory(process_, reinterpret_cast<LPVOID>(addr), buffer, size, &written) && written == size;
}

std::string Memory::readString(uintptr_t addr, size_t maxLen) const {
    std::string out;
    if (!addr) return out;
    out.resize(maxLen);
    SIZE_T read = 0;
    if (!ReadProcessMemory(process_, reinterpret_cast<LPCVOID>(addr), out.data(), maxLen, &read) || read == 0) return {};
    auto pos = out.find('\0');
    if (pos != std::string::npos) out.resize(pos);
    else out.resize(static_cast<size_t>(read));
    // filtra chars não imprimíveis
    for (char& c : out) { if ((unsigned char)c < 32 || (unsigned char)c > 126) { c = '\0'; break; } }
    pos = out.find('\0');
    if (pos != std::string::npos) out.resize(pos);
    return out;
}

uintptr_t Memory::resolvePointer(uintptr_t baseAddr, const std::vector<uintptr_t>& offsets) const {
    uintptr_t addr = baseAddr;
    for (size_t i = 0; i < offsets.size(); ++i) {
        if (!addr) return 0;
        addr = read<uintptr_t>(addr);
        if (!addr) return 0;
        addr += offsets[i];
    }
    return addr;
}

std::vector<int> Memory::parsePattern(const std::string& signature) {
    std::vector<int> bytes;
    std::istringstream iss(signature);
    std::string token;
    while (iss >> token) {
        if (token == "?" || token == "??") bytes.push_back(-1);
        else bytes.push_back(std::stoi(token, nullptr, 16));
    }
    return bytes;
}

uintptr_t Memory::patternScan(uintptr_t moduleBase, size_t moduleSize, const std::string& signature) const {
    if (!process_ || !moduleBase || !moduleSize) return 0;
    auto pattern = parsePattern(signature);
    if (pattern.empty()) return 0;

    std::vector<unsigned char> buffer(moduleSize);
    SIZE_T read = 0;
    if (!ReadProcessMemory(process_, reinterpret_cast<LPCVOID>(moduleBase), buffer.data(), moduleSize, &read) || read == 0) return 0;

    size_t scanSize = read - pattern.size();
    for (size_t i = 0; i < scanSize; ++i) {
        bool found = true;
        for (size_t j = 0; j < pattern.size(); ++j) {
            if (pattern[j] != -1 && buffer[i + j] != (unsigned char)pattern[j]) { found = false; break; }
        }
        if (found) return moduleBase + i;
    }
    return 0;
}
