/*
 * FixFel.asi - removes the ~330 deg/s camera turn clamp in memory.
 *
 * Target: game_scarlett_master.exe build 1.0.2.1, RVA 0x8752D4
 *   stock : 0F 87 26 03 00 00   ja  +326h
 *   patch : 90 90 90 90 90 90   nop x6
 */

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <stdio.h>
#include <stdarg.h>
#include <string.h>
#include <stdint.h>

static const unsigned char kPatA[6] = { 0x0F, 0x87, 0x26, 0x03, 0x00, 0x00 };
static const unsigned char kPatB[7] = { 0x4C, 0x8D, 0xBE, 0x30, 0x08, 0x00, 0x00 };

#define SIG_LEN      13
#define TARGET_RVA   0x8752D4u
#define TITLE_IMAGE  0xB06D000u
#define MAX_ATTEMPTS 240

static char             g_log[MAX_PATH];
static CRITICAL_SECTION g_cs;
static volatile LONG    g_patched = 0;

static void logf_(const char *fmt, ...)
{
    char buf[1024];
    va_list ap;
    int n;

    va_start(ap, fmt);
    n = vsnprintf(buf, sizeof buf, fmt, ap);
    va_end(ap);
    if (n < 0)
        return;

    EnterCriticalSection(&g_cs);
    {
        FILE *f = fopen(g_log, "a");
        if (f) {
            fprintf(f, "[%lu] ", GetCurrentThreadId());
            fputs(buf, f);
            fputc('\n', f);
            fclose(f);
        }
    }
    LeaveCriticalSection(&g_cs);
}

static int readable(DWORD p)
{
    if (p & PAGE_GUARD)
        return 0;
    switch (p & 0xFF) {
    case PAGE_READONLY:
    case PAGE_READWRITE:
    case PAGE_WRITECOPY:
    case PAGE_EXECUTE:
    case PAGE_EXECUTE_READ:
    case PAGE_EXECUTE_READWRITE:
    case PAGE_EXECUTE_WRITECOPY:
        return 1;
    default:
        return 0;
    }
}

static int executable(DWORD p)
{
    if (p & PAGE_GUARD)
        return 0;
    switch (p & 0xFF) {
    case PAGE_EXECUTE:
    case PAGE_EXECUTE_READ:
    case PAGE_EXECUTE_READWRITE:
    case PAGE_EXECUTE_WRITECOPY:
        return 1;
    default:
        return 0;
    }
}

static int is_title_base(const unsigned char *p)
{
    MEMORY_BASIC_INFORMATION mbi;
    const unsigned char *pe;
    unsigned size_image;
    int off;

    if (((uintptr_t)p & 0xFFFFu) != 0)
        return 0;
    if (VirtualQuery(p, &mbi, sizeof mbi) == 0 || mbi.State != MEM_COMMIT)
        return 0;
    if (!readable(mbi.Protect))
        return 0;
    if (p[0] != 'M' || p[1] != 'Z')
        return 0;
    off = *(const int *)(p + 0x3C);
    if (off <= 0 || off > 0x1000)
        return 0;
    pe = p + off;
    if (pe[0] != 'P' || pe[1] != 'E')
        return 0;
    size_image = *(const unsigned *)(pe + 24 + 56);
    return size_image == TITLE_IMAGE;
}

static int patch_six(unsigned char *at, const char *why)
{
    DWORD old = 0, tmp = 0;
    static const unsigned char nops[6] = { 0x90, 0x90, 0x90, 0x90, 0x90, 0x90 };

    if (memcmp(at, nops, sizeof nops) == 0) {
        logf_("fixfel: already nops at %p (%s)", (void *)at, why);
        g_patched = 1;
        return 1;
    }
    if (!VirtualProtect(at, sizeof nops, PAGE_EXECUTE_READWRITE, &old)) {
        logf_("fixfel: VirtualProtect failed (%lu)", GetLastError());
        return 0;
    }
    memcpy(at, nops, sizeof nops);
    FlushInstructionCache(GetCurrentProcess(), at, sizeof nops);
    VirtualProtect(at, sizeof nops, old, &tmp);
    logf_("fixfel: six bytes written at %p (%s)", (void *)at, why);
    g_patched = 1;
    return 1;
}

static int scan_once(int include_plain)
{
    unsigned long long addr = 0x10000ULL;
    MEMORY_BASIC_INFORMATION mbi;
    int matches = 0;
    unsigned char *first = NULL;

    while (addr < 0x00007FFFFFFEFFFFULL) {
        size_t i, size;
        unsigned char *base;
        int usable;

        if (!VirtualQuery((void *)(uintptr_t)addr, &mbi, sizeof mbi))
            break;

        base = (unsigned char *)mbi.BaseAddress;
        size = mbi.RegionSize;
        usable = mbi.State == MEM_COMMIT && readable(mbi.Protect) &&
                 (executable(mbi.Protect) || (include_plain && size <= (512u << 20)));

        if (usable && size >= SIG_LEN) {
            for (i = 0; i + SIG_LEN <= size; i++) {
                unsigned char *p = base + i;
                unsigned char *image;

                if (p[0] != kPatA[0] || p[1] != kPatA[1] || p[2] != kPatA[2] || p[3] != kPatA[3])
                    continue;
                if (memcmp(p, kPatA, sizeof kPatA) != 0 ||
                    memcmp(p + 6, kPatB, sizeof kPatB) != 0)
                    continue;

                matches++;
                if (!first)
                    first = p;

                if ((uintptr_t)p > TARGET_RVA) {
                    image = p - TARGET_RVA;
                    if (is_title_base(image)) {
                        logf_("fixfel: signature at %p, image %p", (void *)p, (void *)image);
                        return patch_six(p, "image header checked");
                    }
                    logf_("fixfel: signature at %p, image %p does not check out",
                          (void *)p, (void *)image);
                }
            }
        }

        if (size == 0)
            break;
        addr = (unsigned long long)mbi.BaseAddress + mbi.RegionSize;
    }

    if (matches == 1 && first) {
        logf_("fixfel: one match only at %p, no usable image header; patching it", (void *)first);
        return patch_six(first, "single match");
    }
    if (matches > 1)
        logf_("fixfel: %d signatures found, none with the title's header", matches);

    return 0;
}

static DWORD WINAPI worker(LPVOID unused)
{
    int attempt;

    (void)unused;
    logf_("fixfel: watching pid %lu", (unsigned long)GetCurrentProcessId());

    for (attempt = 1; attempt <= MAX_ATTEMPTS; attempt++) {
        if (scan_once(attempt > 10)) {
            logf_("fixfel: done on attempt %d", attempt);
            return 0;
        }
        if (attempt == 1 || attempt % 20 == 0)
            logf_("fixfel: attempt %d, target not there yet", attempt);
        Sleep(500);
    }

    logf_("fixfel: gave up after %d attempts", MAX_ATTEMPTS);
    return 0;
}

BOOL WINAPI DllMain(HINSTANCE self, DWORD reason, LPVOID reserved)
{
    (void)reserved;

    if (reason == DLL_PROCESS_ATTACH) {
        char *slash;
        HANDLE thread;

        DisableThreadLibraryCalls(self);
        if (GetModuleFileNameA(self, g_log, MAX_PATH) == 0)
            return TRUE;
        slash = strrchr(g_log, '\\');
        if (slash)
            strcpy(slash + 1, "FixFel.log");
        else
            strcpy(g_log, "FixFel.log");

        InitializeCriticalSection(&g_cs);
        logf_("fixfel: plugin loaded, build %s %s", __DATE__, __TIME__);

        thread = CreateThread(NULL, 0, worker, NULL, 0, NULL);
        if (thread)
            CloseHandle(thread);
        else
            logf_("fixfel: CreateThread failed (%lu)", GetLastError());
    }
    return TRUE;
}
