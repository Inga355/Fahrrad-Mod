// Standalone x64 parking observer and opt-in bicycle filter for WRSR 1.2.0.9.
#include "BicycleRange.h"
#define NOMINMAX
#include <windows.h>
#include <wincrypt.h>
#include <cmath>
#include <cstdio>
#include <cerrno>
#include <cstring>
#include <map>
#include <set>
#include <string>
#include <tuple>

#pragma comment(lib, "crypt32.lib")
using Address = unsigned long long;
static_assert(sizeof(void *) == 8);
// The fourth breakpoint watches education prerequisites or downstream orders.
Address sites[] = {0x866967, 0x86a0f7, 0x86be77, 0x86a089};
bool education;
unsigned ageChecks, ageExits;
constexpr char expectedHash[] = "3eb4649c01c6a4e01f86ace3bd8135d6359ec3774cf93e17ab69c0f1b65e6d28";
bool enforce;
constexpr Address advance[] = {0x866d92, 0x86a453, 0x86c1e0};
unsigned redirected[3]{};
HANDLE game;
Address base;
volatile LONG stopping;
unsigned hits[3]{}, invalid[3]{};
unsigned gatePassed{}, gateSkipped{};
unsigned linkedVehicleChecks{};
bool failed;

BOOL WINAPI cancel(DWORD event)
{
    if (event != CTRL_C_EVENT && event != CTRL_BREAK_EVENT)
        return FALSE;
    InterlockedExchange(&stopping, 1);
    return TRUE;
}

bool supported(HANDLE file)
{
    if (!file || file == INVALID_HANDLE_VALUE || GetFileSize(file, nullptr) != 10616832)
        return false;
    HANDLE mapping = CreateFileMappingW(file, nullptr, PAGE_READONLY, 0, 0, nullptr);
    if (!mapping)
        return false;
    auto bytes = static_cast<const BYTE *>(MapViewOfFile(mapping, FILE_MAP_READ, 0, 0, 0));
    BYTE digest[32]{};
    DWORD length = sizeof digest;
    bool ok = bytes && CryptHashCertificate2(L"SHA256", 0, nullptr, bytes, 10616832, digest, &length);
    if (bytes)
        UnmapViewOfFile(bytes);
    CloseHandle(mapping);
    char hex[65]{};
    for (unsigned i = 0; i < sizeof digest; ++i)
        sprintf_s(hex + i * 2, 3, "%02x", digest[i]);
    return ok && strcmp(hex, expectedHash) == 0;
}

template <class T> bool read(Address address, T &result)
{
    SIZE_T count = 0;
    return address >= 65536 &&
           ReadProcessMemory(game, reinterpret_cast<void *>(address), &result, sizeof result, &count) &&
           count == sizeof result;
}

Address pointer(Address address)
{
    Address value{};
    return read(address, value) ? value : 0;
}

bool signaturesMatch()
{
    // In active mode stop at the game's first JB, after loading the candidate.
    // Require its existing rejection destination and the loop increment there.
    const BYTE increments[][5] = {{0xff, 0xc3, 0x89, 0x5d, 0xd0},
                                  {0x41, 0xff, 0xc2, 0x44, 0x89},
                                  {0x41, 0xff, 0xc2, 0x44, 0x89}};
    const BYTE instructions[][5] = {{0x4e, 0x8b, 0x6c, 0x10, 0x08},
                                    {0x4e, 0x8b, 0x6c, 0x08, 0x08},
                                    {0x4e, 0x8b, 0x74, 0x08, 0x08},
                                    {0x8d, 0x04, 0x11, 0x85, 0xc2}};
    const BYTE ageBranch[] = {0x0f, 0x83, 0x76, 0xff, 0xff, 0xff};
    for (int i = 0; i < 4; ++i)
    {
        BYTE bytes[6];
        if (enforce && i == 3)
        {
            const BYTE order[] = {0x48, 0x89, 0x54, 0x24, 0x10, 0x55};
            if (!read(base + sites[i], bytes) || memcmp(bytes, order, sizeof order))
                return false;
            continue;
        }
        if (enforce && i < 3)
        {
            unsigned displacement{};
            if (!read(base + sites[i], bytes) || bytes[0] != 0x0f || bytes[1] != 0x82 ||
                !read(base + sites[i] + 2, displacement) || sites[i] + 6 + displacement != advance[i] ||
                !read(base + advance[i], bytes) || memcmp(bytes, increments[i], 5) ||
                !read(base + sites[i] - 18, bytes) || memcmp(bytes, instructions[i], 5))
                return false;
            continue;
        }
        bool age = education && i == 0;
        if (!read(base + sites[i], bytes) ||
            memcmp(bytes, age ? ageBranch : instructions[i], age ? sizeof ageBranch : sizeof instructions[i]))
            return false;
    }
    return true;
}

// The break is immediately before loading the candidate pointer. R8 still holds
// the source lot. Each routine keeps its citizen context in a different slot.
Address vehicleAt(int site, Address frame)
{
    Address person = 0;
    switch (site)
    {
    case 0:
        person = pointer(frame + 0x1f8);
        break;
    case 1:
        person = pointer(pointer(frame + 0x108) + 0xc8);
        break;
    case 2:
        person = pointer(frame - 0x48);
        break;
    }
    return pointer(person + 0x688);
}

// Sample both sides of the mode check. Counts describe calls, not unique families.
void household(Address person, int stage, int mode)
{
    static unsigned samples[2][2]{};
    float age{}, level{}, parentAge{};
    if (!read(person + 0xd4, age) || !read(person + 0xa8, level) ||
        !(age > 6 && age <= 15 && level >= 0 && level < 1))
        return;
    Address parent = pointer(person + 0xc8);
    Address vehicle = pointer(parent + 0x688);
    if (++samples[stage][vehicle != 0] > 48)
        return;
    if (!read(parent + 0xd4, parentAge))
        parentAge = -1;
    char model[128]{};
    bool known = vehicle && read(pointer(vehicle + 0x1748) + 0x200, model);
    printf("school=%s mode=%d age=%.3f level=%.3f linked_age=%.3f model=%.127s\n",
           stage ? "candidate" : "gate", mode, age, level, parentAge,
           known ? model : (vehicle ? "unknown" : "no-readable-vehicle"));
}

void observe(int site, CONTEXT &c)
{
    if (enforce && site == 3)
    {
        // Observe the downstream destination argument without changing orders.
        char model[128]{};
        int from = -1, to = -1, reserved = -1;
        static unsigned samples[2]{};
        if (!read(pointer(c.Rcx + 0x1748) + 0x200, model) || !memchr(model, 0, sizeof model))
            return;
        bool bike = !strcmp(model, bicycle);
        if ((!bike && strcmp(model, "personal_f126")) || samples[bike] >= 64 ||
            !read(pointer(c.Rcx + 0x4f0), from) || !read(c.Rdx, to) ||
            !read(pointer(c.Rcx + 0x4f8), reserved))
            return;
        ++samples[bike];
        printf("order model=%s from=%d to=%d reserved=%d\n", model, from, to, reserved);
        return;
    }
    if (education && site == 0)
    {
        // JAE after comparing 15.0 to age for education tier 1.
        bool exits = !(c.EFlags & 1);
        ++ageChecks;
        ageExits += exits;
        Address parent = pointer(c.Rdx + 0xc8);
        Address vehicle = pointer(parent + 0x688);
        float age{}, level{}, parentAge{};
        char model[128]{};
        if (vehicle && read(c.Rdx + 0xd4, age) && read(c.Rdx + 0xa8, level) &&
            read(parent + 0xd4, parentAge) && read(pointer(vehicle + 0x1748) + 0x200, model))
        {
            static unsigned printed;
            if (printed++ < 64)
                printf("tier=1 age=%.3f level=%.3f linked_age=%.3f model=%.127s early_exit=%d\n",
                       age, level, parentAge, model, exits);
        }
        return;
    }
    if (site == 3)
    {
        // The game enters the parking search for nonnegative modes or -2.
        int mode = static_cast<int>(c.Rcx);
        if (education)
            household(c.Rbx, 0, mode);
        bool allowed = mode >= 0 || mode == -2;
        // A linked person's vehicle is required on the branch into loop 2.
        // Count observations, without retaining any person identifiers.
        Address linked = pointer(c.Rbx + 0xc8);
        if (linked && pointer(linked + 0x688))
            ++linkedVehicleChecks;
        unsigned &count = allowed ? gatePassed : gateSkipped;
        if (++count == 1)
            printf("site=2 prerequisite mode=%d\n", mode);
        return;
    }
    ++hits[site];
    if (education && site == 1)
    {
        int mode{};
        if (read(c.Rbp + 0x128, mode))
            household(pointer(c.Rbp + 0x108), 1, mode);
    }
    Address offset = site == 0 ? c.R10 : c.R9;
    Address entry = c.Rax + offset;
    Address end = pointer(c.R8 + 0xcc8);
    Address target = pointer(entry + 8);
    Address vehicle = vehicleAt(site, c.Rbp);
    Address type = pointer(vehicle + 0x1748);
    int from{}, to{}, home = -1;
    float metres{};
    char model[128]{};
    if (!vehicle || !type || !target || !c.Rax || offset % 0x78 || entry < c.Rax || end < entry ||
        end - entry < 0x78 || pointer(c.R8 + 0xcc0) != c.Rax || pointer(vehicle + 0x4f0) != c.R8 ||
        !read(c.R8, from) || !read(target, to) || !read(entry + 0x70, metres) || !std::isfinite(metres) ||
        metres < 0 || !read(type + 0x200, model) || !model[0] || !memchr(model, 0, sizeof model))
    {
        if (++invalid[site] <= 3)
            printf("site=%d unresolved context\n", site + 1);
        return;
    }
    Address reserved = pointer(vehicle + 0x4f8);
    if (!read(reserved, home))
        home = -1;
    bool skip = outsideBicycleRange(model, metres, to, home);
    // Leave an already taken stock rejection alone. Never change selection on
    // a register mismatch. Apply the rule even after the output cap is reached.
    bool redirect = enforce && skip && !(c.EFlags & 1) && reserved != target &&
                    (site == 2 ? c.R14 : c.R13) == target;
    if (redirect)
        c.Rip = base + advance[site];
    // Limit both memory and output even when citizens repeatedly retry a lot.
    static std::set<std::tuple<int, std::string, int, int, int, float>> seen;
    if (seen.size() >= 256 || !seen.emplace(site, model, from, to, home, metres).second)
        return;
    const char *decision = strcmp(model, bicycle)
                               ? "other-model"
                               : (home < 0 || to < 0 ? "unknown" : to == home ? "possible-return"
                                  : skip ? "over" : "within");
    if (enforce)
        printf("action=%s ", redirect ? "request-skip" : "stock");
    printf("site=%d model=%s from=%d to=%d possible_home=%d metres=%.2f distance_check=%s\n", site + 1, model,
           from, to, home, metres, decision);
}

struct Thread
{
    HANDLE handle;
    CONTEXT original;
};
std::map<DWORD, Thread> threads;

bool arm(DWORD id)
{
    HANDLE thread =
        OpenThread(THREAD_GET_CONTEXT | THREAD_SET_CONTEXT | THREAD_SUSPEND_RESUME | SYNCHRONIZE, FALSE, id);
    if (!thread)
        return false;
    CONTEXT c{};
    c.ContextFlags = CONTEXT_DEBUG_REGISTERS;
    if (!GetThreadContext(thread, &c) || (c.Dr7 & 0xff))
    {
        CloseHandle(thread);
        return false;
    }
    threads.emplace(id, Thread{thread, c});
    c.Dr0 = base + sites[0];
    c.Dr1 = base + sites[1];
    c.Dr2 = base + sites[2];
    c.Dr3 = base + sites[3];
    c.Dr7 = (c.Dr7 & ~0xffff00ffULL) | 0x55;
    return SetThreadContext(thread, &c) != FALSE;
}

void restore()
{
    for (auto &[id, t] : threads)
    {
        if (WaitForSingleObject(t.handle, 0) == WAIT_OBJECT_0)
            continue;
        if (SuspendThread(t.handle) == DWORD(-1))
        {
            if (WaitForSingleObject(t.handle, 0) != WAIT_OBJECT_0)
                failed = true;
            continue;
        }
        if (!SetThreadContext(t.handle, &t.original))
            failed = true;
        if (ResumeThread(t.handle) == DWORD(-1))
            failed = true;
    }
}

DWORD exception(const DEBUG_EVENT &event, bool &initialBreak, bool draining)
{
    auto &ex = event.u.Exception.ExceptionRecord;
    if (ex.ExceptionCode == EXCEPTION_BREAKPOINT && initialBreak)
    {
        initialBreak = false;
        puts("Attached. Waiting for parking candidates.");
        return DBG_CONTINUE;
    }
    if (ex.ExceptionCode != EXCEPTION_SINGLE_STEP)
        return DBG_EXCEPTION_NOT_HANDLED;
    auto it = threads.find(event.dwThreadId);
    if (it == threads.end())
        return DBG_EXCEPTION_NOT_HANDLED;
    CONTEXT c{};
    c.ContextFlags = CONTEXT_CONTROL | CONTEXT_INTEGER | CONTEXT_DEBUG_REGISTERS;
    if (!GetThreadContext(it->second.handle, &c))
    {
        failed = true;
        return DBG_EXCEPTION_NOT_HANDLED;
    }
    for (int i = 0; i < 4; ++i)
    {
        if (c.Rip != base + sites[i] || (!draining && !(c.Dr6 & (1ULL << i))))
            continue;
        if (!draining)
            observe(i, c);
        bool moved = c.Rip != base + sites[i];
        if (!moved)
            c.EFlags |= 0x10000;
        c.Dr6 &= ~(1ULL << i);
        c.ContextFlags = CONTEXT_CONTROL | CONTEXT_DEBUG_REGISTERS;
        if (!SetThreadContext(it->second.handle, &c))
            failed = true;
        else if (moved)
        {
            CONTEXT check{};
            check.ContextFlags = CONTEXT_CONTROL;
            if (!GetThreadContext(it->second.handle, &check) || check.Rip != c.Rip)
                failed = true;
            else if (++redirected[i] == 1)
                printf("site=%d first verified redirect to stock advance\n", i + 1);
        }
        return DBG_CONTINUE;
    }
    return DBG_EXCEPTION_NOT_HANDLED;
}

DWORD positiveNumber(const wchar_t *text)
{
    if (*text < L'1' || *text > L'9')
        return 0;
    wchar_t *end = nullptr;
    errno = 0;
    DWORD value = wcstoul(text, &end, 10);
    return errno || *end ? 0 : value;
}

int wmain(int argc, wchar_t **argv)
{
    education = argc == 4 && !wcscmp(argv[3], L"--education");
    enforce = argc == 4 && !wcscmp(argv[3], L"--limit");
    if (enforce)
    {
        for (int i = 0; i < 3; ++i)
            sites[i] += 18;
        sites[3] = 0x6afac0;
    }
    if (education)
        sites[0] = 0x869d31;
    if (argc != 3 && !education && !enforce)
    {
        puts("Usage: ParkingProbe.exe SOVIET64_PID seconds (1..1800) [--education|--limit]. Ctrl+C stops early.");
        return 2;
    }
    DWORD pid = positiveNumber(argv[1]);
    unsigned seconds = positiveNumber(argv[2]);
    if (!pid || !seconds || seconds > 1800)
        return 2;
    setvbuf(stdout, nullptr, _IONBF, 0);
    if (GetFileAttributesW(L"ParkingProbe.stop") != INVALID_FILE_ATTRIBUTES)
    {
        puts("Remove the previous ParkingProbe.stop file before starting.");
        return 2;
    }
    game = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION | PROCESS_VM_READ | SYNCHRONIZE, FALSE, pid);
    wchar_t path[32768];
    DWORD size = ARRAYSIZE(path);
    if (!game || !QueryFullProcessImageNameW(game, 0, path, &size) || !wcsrchr(path, L'\\') ||
        _wcsicmp(wcsrchr(path, L'\\'), L"\\SOVIET64.exe"))
    {
        puts("Expected a running SOVIET64.exe.");
        return 2;
    }
    HANDLE file = CreateFileW(path, GENERIC_READ, FILE_SHARE_READ, nullptr, OPEN_EXISTING, 0, nullptr);
    bool ok = supported(file);
    if (file != INVALID_HANDLE_VALUE)
        CloseHandle(file);
    if (!ok)
    {
        puts("Unsupported executable hash.");
        return 2;
    }
    SetConsoleCtrlHandler(cancel, TRUE);
    if (!DebugActiveProcess(pid))
    {
        printf("Attach failed: %lu\n", GetLastError());
        return 1;
    }
    if (!DebugSetProcessKillOnExit(FALSE))
    {
        DebugActiveProcessStop(pid);
        return 1;
    }
    if (enforce)
        puts("ACTIVE bicycle filter requested (1200 m). Check attachment and final counters.");
    bool initialBreak = true, draining = false, exited = false;
    ULONGLONG deadline = GetTickCount64() + seconds * 1000ULL;
    for (;;)
    {
        if (!draining && (failed || stopping || GetTickCount64() >= deadline ||
                          GetFileAttributesW(L"ParkingProbe.stop") != INVALID_FILE_ATTRIBUTES))
        {
            restore();
            draining = true;
        }
        DEBUG_EVENT e{};
        if (!WaitForDebugEvent(&e, 100))
        {
            if (GetLastError() != ERROR_SEM_TIMEOUT)
            {
                failed = true;
                break;
            }
            if (draining)
                break;
            continue;
        }
        DWORD action = DBG_CONTINUE;
        switch (e.dwDebugEventCode)
        {
        case CREATE_PROCESS_DEBUG_EVENT:
            base = reinterpret_cast<Address>(e.u.CreateProcessInfo.lpBaseOfImage);
            if (e.u.CreateProcessInfo.hFile)
                CloseHandle(e.u.CreateProcessInfo.hFile);
            if (!signaturesMatch())
            {
                puts("Instruction mismatch.");
                failed = true;
                break;
            }
            [[fallthrough]];
        case CREATE_THREAD_DEBUG_EVENT:
            if (!draining && !arm(e.dwThreadId))
            {
                printf("Cannot reserve debug registers for thread %lu (error %lu).\n", e.dwThreadId,
                       GetLastError());
                failed = true;
            }
            break;
        case EXIT_THREAD_DEBUG_EVENT:
            if (auto it = threads.find(e.dwThreadId); it != threads.end())
            {
                CloseHandle(it->second.handle);
                threads.erase(it);
            }
            break;
        case LOAD_DLL_DEBUG_EVENT:
            if (e.u.LoadDll.hFile)
                CloseHandle(e.u.LoadDll.hFile);
            break;
        case EXCEPTION_DEBUG_EVENT:
            action = exception(e, initialBreak, draining);
            break;
        case EXIT_PROCESS_DEBUG_EVENT:
            exited = true;
            break;
        }
        if (!ContinueDebugEvent(e.dwProcessId, e.dwThreadId, action))
        {
            failed = true;
            break;
        }
        if (exited)
            break;
    }
    if (!exited)
    {
        if (!draining)
            restore();
        if (!DebugActiveProcessStop(pid))
            failed = true;
    }
    for (auto &[id, t] : threads)
        CloseHandle(t.handle);
    CloseHandle(game);
    if (!enforce)
        printf("site=2 prerequisite passed=%u skipped=%u linked_vehicle_checks=%u\n", gatePassed, gateSkipped,
               linkedVehicleChecks);
    if (education)
        printf("tier=1 checks=%u early_exits=%u (site 1 disabled)\n", ageChecks, ageExits);
    for (int i = education ? 1 : 0; i < 3; ++i)
        printf("site=%d hits=%u unresolved=%u verified_redirects=%u\n", i + 1, hits[i], invalid[i], redirected[i]);
    puts(failed ? "Probe error. Check attachment and cleanup." : (exited ? "Game exited." : "Detached."));
    return failed ? 1 : 0;
}
