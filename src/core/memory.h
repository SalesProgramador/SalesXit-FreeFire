#pragma once
#include <windows.h>
#include <cstdint>
#include <string>
#include <vector>
#include <type_traits>

class Memory {
public:
    Memory() = default;
    ~Memory();

    bool attach(DWORD pid);
    void detach();
    bool attached() const { return process_ != nullptr; }
    DWORD pid() const { return pid_; }
    uintptr_t base() const { return base_; }
    void setBase(uintptr_t b) { base_ = b; }

    bool readBuffer(uintptr_t addr, void* buffer, size_t size) const;
    bool writeBuffer(uintptr_t addr, const void* buffer, size_t size) const;

    template<typename T>
    T read(uintptr_t addr) const {
        T value{};
        if (!addr) return value;
        readBuffer(addr, &value, sizeof(T));
        return value;
    }

    template<typename T>
    bool write(uintptr_t addr, const T& value) const {
        if (!addr) return false;
        return writeBuffer(addr, &value, sizeof(T));
    }

    std::string readString(uintptr_t addr, size_t maxLen = 64) const;

    uintptr_t resolvePointer(uintptr_t base, const std::vector<uintptr_t>& offsets) const;

    // Pattern scan (AOB) no módulo
    uintptr_t patternScan(uintptr_t moduleBase, size_t moduleSize, const std::string& signature) const;
    static std::vector<int> parsePattern(const std::string& signature);

private:
    HANDLE process_ = nullptr;
    DWORD pid_ = 0;
    uintptr_t base_ = 0;
};
