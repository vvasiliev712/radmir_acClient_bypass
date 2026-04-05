#include <windows.h>

inline void PatchMemory(void* addr, const void* data, const size_t size) {
    if (addr == nullptr) return;
    DWORD oldProtect;
    if (VirtualProtect(addr, size, PAGE_EXECUTE_READWRITE, &oldProtect) != 0) {
        for (size_t i = 0; i < size; ++i) {
            static_cast<BYTE*>(addr)[i] = static_cast<const BYTE*>(data)[i];
        }
        VirtualProtect(addr, size, oldProtect, &oldProtect);
    }
}

inline BYTE* PatternScan(const HMODULE mod, const char* sig) {
    const auto base = reinterpret_cast<BYTE*>(mod);
    const auto nt = reinterpret_cast<PIMAGE_NT_HEADERS>(base + reinterpret_cast<PIMAGE_DOS_HEADER>(base)->e_lfanew);
    const auto size = nt->OptionalHeader.SizeOfImage;

    BYTE pat[128]{};
    bool mask[128]{};
    size_t len = 0;

    for (auto p = sig; *p; ++p) {
        if (*p == ' ') continue;
        if (*p == '?') {
            mask[len++] = false;
            if (*(p + 1) == '?') ++p;
        } else {
            pat[len] = static_cast<BYTE>(
                (p[0] >= 'A' ? (p[0] & 0xDF) - 'A' + 10 : p[0] - '0') << 4 |
                (p[1] >= 'A' ? (p[1] & 0xDF) - 'A' + 10 : p[1] - '0')
            );
            mask[len++] = true;
            ++p;
        }
    }

    for (DWORD i = 0; i < size - len; ++i) {
        bool found = true;
        for (size_t j = 0; j < len; ++j) {
            if (mask[j] && base[i + j] != pat[j]) {
                found = false;
                break;
            }
        }
        if (found) return base + i;
    }
    return nullptr;
}

DWORD WINAPI MainThread(LPVOID) {
    HMODULE clientMod = nullptr;

    while ((clientMod = GetModuleHandleA("clientside.dll")) == nullptr) {
        Sleep(100);
    }

    if (const auto addr = PatternScan(clientMod, "55 8B EC 6A FF 68 ? ? ? ? 64 A1 00 00 00 00 50 81 EC 04 02 00 00"); addr != nullptr) {
        PatchMemory(addr, "\xC3", 1);
    }
    return 0;
}

BOOL APIENTRY DllMain(const HMODULE hMod, const DWORD reason, LPVOID) {
    if (reason == DLL_PROCESS_ATTACH) {
        DisableThreadLibraryCalls(hMod);
        if (HANDLE h = CreateThread(nullptr, 0, MainThread, nullptr, 0, nullptr); h != nullptr) {
            CloseHandle(h);
        }
    }
    return TRUE;
}