// Standalone x64 parking observer and opt-in bicycle filter for WRSR 1.2.0.9.
#include "ParkingAccess.h"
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
bool tripTest, waitingForRemoteLot, familyTest;
bool rackMode, combined;
bool catalog;
bool unified;
DWORD windowThread;

#pragma comment(lib, "user32.lib")
BOOL CALLBACK gameWindow(HWND window, LPARAM pid)
{
    DWORD owner{};
    DWORD thread = GetWindowThreadProcessId(window, &owner);
    if (owner == static_cast<DWORD>(pid) && IsWindowVisible(window) && !GetWindow(window, GW_OWNER))
    {
        if (windowThread && windowThread != thread) return FALSE;
        windowThread = thread;
    }
    return TRUE;
}
constexpr Address catalogSite = 0x3fd006, catalogNext = 0x3fd5cf;
unsigned catalogChecks, catalogSkips, catalogUnknown;
int rackId;
constexpr Address homeSite = 0x1e2e8e, homeNext = 0x1e2fd1;
constexpr Address offerSite = 0x1e3b2f, offerNext = 0x1e3b12, dealerEnd = 0x1e3e18;
unsigned offers, rejectedOffers, incompleteOffers, dealerEnds;
constexpr Address finalSite = 0x873576, finalNext = 0x87361d;
constexpr Address advance[] = {0x866d92, 0x86a453, 0x86c1e0};
unsigned redirected[4]{};
HANDLE game;
Address base;
volatile LONG stopping;
unsigned hits[4]{}, invalid[4]{};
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
    if (catalog || unified)
    {
        BYTE bytes[6];
        const BYTE check[] = {0x41,0x83,0xfc,7,0x0f,0x84};
        const BYTE next[] = {0x8b,0x45,0xcf,0x49,0x8b,0x8d};
        if (!read(base + catalogSite, bytes) || memcmp(bytes, check, sizeof check) ||
            !read(base + catalogNext, bytes) || memcmp(bytes, next, sizeof next)) return false;
    }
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
        if (rackMode && i == 1)
        {
            const BYTE branch[] = {0x0f,0x85,0xa1,0,0,0};
            const BYTE next[] = {0x41,0xff,0xc0,0x45,0x3b,0xc3};
            if (!read(base + finalSite, bytes) || memcmp(bytes, branch, sizeof branch) ||
                !read(base + finalNext, bytes) || memcmp(bytes, next, sizeof next))
                return false;
            continue;
        }
        if (rackMode && i == 3)
        {
            const BYTE offer[] = {0x49,0x8b,0x45,0,0x41,0x8b};
            const BYTE advanceOffer[] = {0x49,0x8b,0x45,8,0x41,0xff};
            const BYTE finish[] = {0x45,0x33,0xc9,0x48,0x8d,0x0d};
            if (combined && (!read(base + offerSite, bytes) || memcmp(bytes, offer, sizeof offer) ||
                             !read(base + offerNext, bytes) || memcmp(bytes, advanceOffer, sizeof advanceOffer) ||
                             !read(base + dealerEnd, bytes) || memcmp(bytes, finish, sizeof finish)))
                return false;
            const BYTE branch[] = {0x0f,0x85,0x3d,0x01,0,0};
            const BYTE next[] = {0xff,0xc3,0x49,0x8b,0x8e,0xb0};
            const BYTE caller[] = {0xe8,0x0d,0xf0,0xff,0xff};
            if (!read(base + homeSite, bytes) || memcmp(bytes, branch, sizeof branch) ||
                !read(base + homeNext, bytes) || memcmp(bytes, next, sizeof next) ||
                !read(base + 0x1e3b6e, bytes) || memcmp(bytes, caller, sizeof caller))
                return false;
            continue;
        }
        if (familyTest && i == 0)
        {
            const BYTE afterBoarding[] = {0x48, 0x8b, 0x8f, 0x88, 0x06, 0x00};
            if (!read(base + sites[i], bytes) || memcmp(bytes, afterBoarding, sizeof bytes))
                return false;
            continue;
        }
        if ((enforce && i == 3) || (familyTest && i == 2))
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
    static unsigned samples[2][3]{};
    float age{}, level{}, parentAge{};
    if (!read(person + 0xd4, age) || !read(person + 0xa8, level) ||
        !(age > 6 && age <= 15 && level >= 0 && level < 1))
        return;
    Address parent = pointer(person + 0xc8);
    Address vehicle = pointer(parent + 0x688);
    if (!read(parent + 0xd4, parentAge))
        parentAge = -1;
    char model[128]{};
    bool known = vehicle && read(pointer(vehicle + 0x1748) + 0x200, model);
    unsigned group = known && !strncmp(model, bicycle, sizeof model) ? 2 : unsigned(vehicle != 0);
    if (++samples[stage][group] > 48)
        return;
    printf("school=%s mode=%d age=%.3f level=%.3f linked_age=%.3f model=%.127s\n",
           stage ? "candidate" : "gate", mode, age, level, parentAge,
           known ? model : (vehicle ? "unknown" : "no-readable-vehicle"));
}

// Session-local labels correlate orders and subsequent lot changes. Only track
// the registered bicycle, and discard records on identity or reservation changes.
struct Watch
{
    unsigned label;
    Address type, reserved, lot;
};
std::map<Address, Watch> watched;
unsigned nextLabel;
struct ChildWatch
{
    Address parent, vehicle;
    float initialLevel;
    bool aboard;
    Address building;
    unsigned reports;
};
std::map<Address, ChildWatch> children;

// Follow the owner even when no child boarded. Compare observed building IDs
// with the citizen panel before attributing a trip to a particular attraction.
struct Visit
{
    Address vehicle, building;
    unsigned order, reports;
};
std::map<Address, Visit> visits;

// Positive evidence only. A missing inline asset name is inconclusive.
bool wheelMarker(Address building)
{
    char header[0x368]{};
    constexpr char asset[] = "co_ferris_wheel";
    if (!read(pointer(building + 0x318), header))
        return false;
    for (size_t i = 0; i + sizeof(asset) <= sizeof header; ++i)
        if (!memcmp(header + i, asset, sizeof asset - 1) &&
            (header[i + sizeof asset - 1] == 0 || header[i + sizeof asset - 1] == '.'))
            return true;
    return false;
}

void sampleVisits()
{
    for (auto it = visits.begin(); it != visits.end();)
    {
        Address owner = it->first;
        auto &w = it->second;
        if (pointer(owner + 0x688) != w.vehicle || w.reports >= 8)
        {
            it = visits.erase(it);
            continue;
        }
        Address building = pointer(owner + 0x58);
        if (building && building != w.building)
        {
            int id{}, type{};
            if (read(building, id) && read(pointer(building + 0x318) + 0x368, type))
            {
                printf("visit order=%u building=%d type=%d aboard=%d wheel_marker=%d\n", w.order, id, type,
                       pointer(owner + 0x60) == w.vehicle, wheelMarker(building));
                for (int i = 0; i < 3; ++i)
                {
                    Address child = pointer(owner + 0xb0 + i * sizeof(Address));
                    float age{};
                    if (pointer(child + 0xc8) == owner && read(child + 0xd4, age))
                        printf("visit dependent order=%u age=%.3f same_building=%d\n",
                               w.order, age, pointer(child + 0x58) == building);
                }
                ++w.reports;
            }
        }
        w.building = building;
        ++it;
    }
}

void sampleChildren()
{
    for (auto it = children.begin(); it != children.end();)
    {
        Address child = it->first;
        auto &w = it->second;
        float level{};
        if (pointer(child + 0xc8) != w.parent || pointer(w.parent + 0x688) != w.vehicle ||
            !read(child + 0xa8, level))
        {
            it = children.erase(it);
            continue;
        }
        bool aboard = pointer(child + 0x60) == w.vehicle;
        Address building = pointer(child + 0x58);
        if (w.aboard != aboard || building != w.building || level > w.initialLevel)
        {
            char model[128]{};
            int buildingType = -1;
            read(pointer(w.vehicle + 0x1748) + 0x200, model);
            read(pointer(building + 0x318) + 0x368, buildingType);
            printf("child follow-up model=%.127s aboard=%d building_type=%d same_building=%d initial=%.5f level=%.5f\n",
                   model, aboard, buildingType, building && building == pointer(w.parent + 0x58), w.initialLevel, level);
            w.aboard = aboard;
            w.building = building;
            ++w.reports;
        }
        if (level > w.initialLevel || w.reports >= 8)
            it = children.erase(it);
        else
            ++it;
    }
}

float route(Address from, Address to)
{
    Address first = pointer(from + 0xcc0), end = pointer(from + 0xcc8);
    if (!first || end < first || end - first > 4096 * 0x78 || (end - first) % 0x78)
        return -1;
    for (Address p = first; p < end; p += 0x78)
    {
        float distance{};
        if (pointer(p + 8) == to && read(p + 0x70, distance) && std::isfinite(distance))
            return distance;
    }
    return -1;
}

unsigned track(Address v, Address lot, Address home)
{
    auto it = watched.find(v);
    Address type = pointer(v + 0x1748);
    if (it != watched.end())
    {
        if (it->second.type == type && it->second.reserved == home)
            return it->second.label;
        watched.erase(it);
    }
    if (!home || nextLabel >= 64)
        return 0;
    watched.emplace(v, Watch{++nextLabel, type, home, lot});
    return nextLabel;
}

void activateAway(unsigned label, Address lot, Address home)
{
    if (!tripTest || !waitingForRemoteLot || !lot || !home || lot == home)
        return;
    float metres = route(lot, home);
    int from{}, to{};
    if (metres > 1200 && read(lot, from) && read(home, to))
    {
        waitingForRemoteLot = false;
        printf("Range enabled bike=%u at remote lot=%d reserved=%d return_metres=%.2f\n", label, from, to, metres);
    }
}

void sampleLots()
{
    static ULONGLONG next;
    if (GetTickCount64() < next)
        return;
    next = GetTickCount64() + 1000;
    if (familyTest)
    {
        sampleChildren();
        sampleVisits();
    }
    static unsigned changes;
    for (auto it = watched.begin(); it != watched.end();)
    {
        Address v = it->first;
        auto &w = it->second;
        if (pointer(v + 0x1748) != w.type || pointer(v + 0x4f8) != w.reserved)
        {
            it = watched.erase(it);
            continue;
        }
        Address lot = pointer(v + 0x4f0);
        activateAway(w.label, lot, w.reserved);
        int id{};
        if (lot != w.lot && read(lot, id))
        {
            w.lot = lot;
            if (++changes <= 256)
                printf("bike=%u current_lot=%d reserved_match=%d active=%d\n",
                       w.label, id, lot == w.reserved, enforce && !waitingForRemoteLot);
        }
        ++it;
    }
}

void tripOrder(Address v, Address target, bool bike)
{
    Address lot = pointer(v + 0x4f0), home = pointer(v + 0x4f8);
    unsigned label = bike ? track(v, lot, home) : 0;
    float distance = route(lot, target), reverse = route(target, lot);
    static unsigned order;
    printf("trip bike=%u active=%d metres=%.2f reverse=%.2f order=%u\n", label, enforce && !waitingForRemoteLot,
           distance, reverse, ++order);
    Address first = pointer(v + 0x4a8), end = pointer(v + 0x4b0);
    if (!first || end < first || end - first > 16 * sizeof(Address) || (end - first) % sizeof(Address))
        return;
    for (Address p = first; p < end; p += sizeof(Address))
    {
        Address rider = pointer(p), parent = pointer(rider + 0xc8);
        float age{}, level{};
        if (pointer(rider + 0x688) == v)
        {
            if (familyTest)
                visits[rider] = Visit{v, pointer(rider + 0x58), order, 0};
            for (int i = 0; i < 3; ++i)
            {
                Address child = pointer(rider + 0xb0 + i * sizeof(Address));
                if (pointer(child + 0xc8) == rider && read(child + 0xd4, age) && read(child + 0xa8, level))
                    printf("dependent age=%.3f level=%.3f aboard=%d\n", age, level, pointer(child + 0x60) == v);
            }
        }
        if (read(rider + 0xd4, age) && read(rider + 0xa8, level))
            printf("rider age=%.2f level=%.3f aboard=%d owner=%d linked_owner=%d\n", age, level,
                   pointer(rider + 0x60) == v, pointer(rider + 0x688) == v, pointer(parent + 0x688) == v);
    }
}

void boarding(Address person)
{
    Address parent = pointer(person + 0xc8);
    Address vehicle = pointer(person + 0x60);
    if (!vehicle || pointer(parent + 0x688) != vehicle)
        return;
    char model[128]{};
    float age{}, level{};
    int destination = -1;
    static unsigned samples;
    if (samples >= 128 || !read(pointer(vehicle + 0x1748) + 0x200, model) ||
        !read(person + 0xd4, age) || !read(person + 0xa8, level))
        return;
    read(pointer(pointer(person + 0x690) + 0x318) + 0x368, destination);
    ++samples;
    children[person] = ChildWatch{parent, vehicle, level, true, 0, 0};
    printf("linked rider model=%.127s age=%.3f level=%.3f parent_aboard=%d destination_type=%d\n",
           model, age, level, pointer(parent + 0x60) == vehicle, destination);
}

std::map<Address, std::string> rackStates;
bool isRack(Address lot, int id)
{
    if (!combined && rackId) return id == rackId;
    char name[128]{};
    if (!read(pointer(lot + 0x318), name) || !memchr(name, 0, sizeof name)) return false;
    bool match = registeredRack(name);
    static std::set<std::pair<int, std::string>> seen;
    if (seen.size() < 128 && seen.emplace(id, name).second)
        printf("lot=%d definition=%s registered=%d\n", id, name, match);
    return combined && match;
}

bool candidateRack(Address lot, int id)
{
    bool rack = isRack(lot, id);
    if (rack && rackStates.size() < 64) rackStates.try_emplace(lot);
    return rack;
}
struct SaleWatch
{
    Address type, initialHome, initialLot;
    bool reported;
};
std::map<Address, SaleWatch> sales;
bool parking(Address lot, int &id)
{
    int type{};
    return read(lot, id) && id > 0 && read(pointer(lot + 0x318) + 0x368, type) && type == 38;
}

// Inspect the two lists counted by the stock home search. Report observations
// separately from candidate decisions. A reservation alone need not mean arrival.
void sampleOneRack(Address rackLot, std::string &last, unsigned &reports);
void sampleRack()
{
    static ULONGLONG next;
    static unsigned reports;
    if (GetTickCount64() < next)
        return;
    next = GetTickCount64() + 1000;
    for (auto it = sales.begin(); it != sales.end();)
    {
        Address v = it->first;
        auto &sale = it->second;
        if (pointer(v + 0x1748) != sale.type)
        {
            it = sales.erase(it);
            continue;
        }
        Address home = pointer(v + 0x4f8), current = pointer(v + 0x4f0);
        int homeId{};
        char model[128]{};
        if (home != sale.initialHome && home != sale.initialLot && parking(home, homeId) &&
            read(sale.type + 0x200, model))
        {
            if (!sale.reported || current == home)
                printf("sale model=%.127s reserved=%d current_match=%d\n", model, homeId, current == home);
            sale.reported = true;
            if (current == home)
            {
                it = sales.erase(it);
                continue;
            }
        }
        ++it;
    }
    if (reports >= 128)
        return;
    for (auto &[lot, state] : rackStates)
        sampleOneRack(lot, state, reports);
}

void sampleOneRack(Address rackLot, std::string &last, unsigned &reports)
{
    int id{};
    if (!parking(rackLot, id) || !isRack(rackLot, id) || reports >= 128)
        return;
    std::string state;
    for (Address offset : {0xc70, 0xc88})
    {
        Address first = pointer(rackLot + offset), end = pointer(rackLot + offset + 8);
        if (end < first || end - first > 256 * 8 || (end - first) % 8)
            return;
        state += offset == 0xc70 ? " listA" : " listB";
        for (Address p = first; p < end; p += 8)
        {
            Address v = pointer(p);
            char model[128]{};
            if (!read(pointer(v + 0x1748) + 0x200, model) || !memchr(model, 0, sizeof model))
            {
                state += " unknown";
                continue;
            }
            state += " ";
            state += model;
            if (pointer(v + 0x4f0) == rackLot) state += "/current";
            if (pointer(v + 0x4f8) == rackLot) state += "/reserved";
        }
    }
    if (state != last)
    {
        printf("rack=%d%s\n", id, state.c_str());
        last = state;
        ++reports;
    }
}

void homeCandidate(CONTEXT &c)
{
    // Only the dealer caller saves its selected vehicle in the incoming R14.
    // The other caller can preview availability without a known vehicle.
    if (!(c.EFlags & 0x40) || pointer(c.Rbp + 0xc8) != base + 0x1e3b73)
        return;
    ++hits[3];
    Address v = pointer(c.Rbp + 0x90);
    int id{}, source{};
    char model[128]{};
    if (!parking(c.R13, id) || pointer(c.R13 + 0x318) != c.Rax ||
        !read(c.Rdi, source) || pointer(v + 0x4f0) != c.Rdi ||
        !read(pointer(v + 0x1748) + 0x200, model) || !model[0] || !memchr(model, 0, sizeof model))
    {
        if (++invalid[3] <= 3) puts("dealer unresolved context");
        return;
    }
    if (sales.size() < 64)
        sales.emplace(v, SaleWatch{pointer(v + 0x1748), pointer(v + 0x4f8), c.Rdi, false});
    // Restrict only the stock dealer handover. Never remove imported inventory.
    char dealer[128]{};
    if (!read(pointer(c.Rdi + 0x318), dealer) || !memchr(dealer, 0, sizeof dealer))
        dealer[0] = 0;
    bool blocked = combined && rejectDealerSale(dealer, model);
    bool skip = rejectParking(model, candidateRack(c.R13, id), false) || blocked;
    if (skip) c.Rip = base + homeNext;
    static std::set<std::tuple<int, int, std::string>> seen;
    if (seen.size() < 128 && seen.emplace(source, id, model).second)
        printf("dealer=%d candidate=%d model=%s action=%s definition=%s dealer_block=%d\n",
               source, id, model, skip ? "skip" : "stock", dealer, blocked);
}

// A destination building can be reachable from several lots. The game ranks
// them again just before dispatch. Preserve its ranking among eligible lots.
void finalCandidate(CONTEXT &c)
{
    if (!(c.EFlags & 0x40)) return;
    ++hits[1];
    Address caller = pointer(c.Rsp + 0x18) - base;
    Address v = caller == 0x86f116 ? pointer(c.R15) :
                caller == 0x873d57 ? pointer(c.Rbp + 0x688) : 0;
    int id{};
    char model[128]{};
    if (!v || !parking(c.Rdx, id) || pointer(c.Rdx + 0x318) != c.Rax ||
        pointer(c.Rbx + c.R9 + 8) != c.Rdx ||
        !read(pointer(v + 0x1748) + 0x200, model) || !model[0] || !memchr(model, 0, sizeof model))
    {
        if (++invalid[1] <= 3) puts("final parking unresolved context");
        return;
    }
    bool rack = candidateRack(c.Rdx, id);
    Address home = pointer(v + 0x4f8);
    int homeId{};
    bool known = parking(home, homeId);
    float metres = combined && !strcmp(model, bicycle) && known
        ? route(pointer(v + 0x4f0), c.Rdx) : -1;
    bool skip = (!combined || known) && rejectParking(model, rack, home == c.Rdx, metres);
    if (skip) c.Rip = base + finalNext;
    static std::set<std::tuple<Address, std::string, int, int, float, bool>> seen;
    if (seen.size() < 256 && seen.emplace(caller, model, id, homeId, metres, skip).second)
        printf("final caller=%llx model=%s lot=%d reserved_match=%d metres=%.2f action=%s\n",
               caller, model, id, home == c.Rdx, metres, skip ? "skip" : "stock");
}

void observe(int site, CONTEXT &c)
{
    if (rackMode && site == 1)
    {
        finalCandidate(c);
        return;
    }
    if (rackMode && site == 3)
    {
        homeCandidate(c);
        return;
    }
    if (familyTest && site == 0)
    {
        boarding(c.Rdi);
        return;
    }
    if ((enforce && site == 3) || (familyTest && site == 2))
    {
        // Observe the downstream destination argument without changing orders.
        char model[128]{};
        int from = -1, to = -1, reserved = -1;
        static unsigned samples[2]{};
        if (!read(pointer(c.Rcx + 0x1748) + 0x200, model) || !memchr(model, 0, sizeof model))
            return;
        bool bike = !strcmp(model, bicycle);
        if ((!bike && strcmp(model, "personal_f126")) ||
            !read(pointer(c.Rcx + 0x4f0), from) || !read(c.Rdx, to) ||
            !read(pointer(c.Rcx + 0x4f8), reserved))
            return;
        if (tripTest && bike)
            track(c.Rcx, pointer(c.Rcx + 0x4f0), pointer(c.Rcx + 0x4f8));
        if (samples[bike] >= 256)
            return;
        ++samples[bike];
        printf("order model=%s from=%d to=%d reserved=%d\n", model, from, to, reserved);
        if (tripTest || familyTest)
            tripOrder(c.Rcx, c.Rdx, bike);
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
        if (education || familyTest)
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
    if ((education || tripTest || familyTest) && site == 1)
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
    if (tripTest && !strcmp(model, bicycle))
        activateAway(track(vehicle, c.R8, reserved), c.R8, reserved);
    bool skip = outsideBicycleRange(model, metres, to, home);
    if (rackMode)
    {
        int id{};
        if (!parking(target, id)) return;
        bool rack = candidateRack(target, id);
        skip = (!combined || home > 0) &&
               rejectParking(model, rack, target == reserved, combined ? metres : -1);
    }
    // Leave an already taken stock rejection alone. Never change selection on
    // a register mismatch. Apply the rule even after the output cap is reached.
    bool redirect = enforce && !waitingForRemoteLot && skip && !(c.EFlags & 1) && reserved != target &&
                    (site == 2 ? c.R14 : c.R13) == target;
    if (redirect)
        c.Rip = base + advance[site];
    // Limit both memory and output even when citizens repeatedly retry a lot.
    static std::set<std::tuple<int, std::string, int, int, int, float, bool>> seen;
    if (seen.size() >= 256 || !seen.emplace(site, model, from, to, home, metres, redirect).second)
        return;
    if (rackMode)
    {
        printf("site=%d model=%s from=%d to=%d reserved=%d metres=%.2f action=%s\n", site + 1, model,
               from, to, home, metres, redirect ? "skip" : "stock");
        return;
    }
    const char *decision = strcmp(model, bicycle)
                               ? "other-model"
                               : (home < 0 || to < 0 ? "unknown" : to == home ? "possible-return"
                                  : skip ? "over" : "within");
    if (enforce)
        printf("action=%s ", redirect ? "request-skip" : "stock");
    printf("site=%d model=%s from=%d to=%d possible_home=%d metres=%.2f distance_check=%s\n", site + 1, model,
           from, to, home, metres, decision);
}

// The stock loop has validated RCX and is about to select it in R14.
// Reuse its increment so a rejected car cannot hide a bicycle later in stock.
bool skipOffer(const CONTEXT &c)
{
    ++offers;
    Address first = pointer(c.R13), end = pointer(c.R13 + 8);
    char dealer[128]{}, model[128]{};
    int id{};
    if (!first || end <= first || (end - first) % 8 || c.R9 >= (end - first) / 8 ||
        c.R9 != c.R10 || pointer(first + 8 * c.R9) != c.Rcx || c.R14 ||
        pointer(c.Rcx + 0x4f8) != c.Rsi || !read(c.Rsi, id) || id <= 0 ||
        !read(pointer(c.Rsi + 0x318), dealer) || !dealer[0] || !memchr(dealer, 0, sizeof dealer) ||
        !read(pointer(c.Rcx + 0x1748) + 0x200, model) || !model[0] || !memchr(model, 0, sizeof model))
    {
        ++incompleteOffers;
        return false;
    }
    bool skip = rejectDealerSale(dealer, model);
    static std::set<std::tuple<int, Address, std::string>> seen;
    if (seen.size() < 128 && seen.emplace(id, c.R9, model).second)
        printf("offer dealer=%d definition=%s index=%llu model=%s action=%s\n",
               id, dealer, c.R9, model, skip ? "next" : "stock");
    return skip;
}

// R14 is the destination building, RSI the current vehicle definition.
// Only subtract candidates. The game still applies its own remaining filters.
bool skipCatalog(const CONTEXT &c)
{
    if (!c.R14) return false;
    ++catalogChecks;
    int id{};
    char dealer[128]{}, model[128]{};
    Address first = pointer(c.R13 + 0x128f8), end = pointer(c.R13 + 0x12900);
    if (!first || c.Rsi < first || c.Rsi >= end || (c.Rsi - first) % 0xa0c8 ||
        pointer(c.Rbp + 0x6f) != c.R14 || !read(c.R14, id) || id <= 0 ||
        !read(pointer(c.R14 + 0x318), dealer) || !memchr(dealer, 0, sizeof dealer) ||
        !read(c.Rsi + 0x200, model) || !model[0] || !memchr(model, 0, sizeof model))
    {
        ++catalogUnknown;
        return false;
    }
    bool skip = rejectDealerSale(dealer, model);
    static std::set<std::tuple<int, bool, bool>> seen;
    if (seen.size() < 64 && seen.emplace(id, skip, !strcmp(model, bicycle)).second)
        printf("catalog building=%d definition=%s example=%s action=%s\n",
               id, dealer, model, skip ? "skip" : "stock");
    return skip;
}

// The pinned build ran both early searches on the window thread and
// catalog construction on a worker. Resolve the window owner on every attach.
Address thirdSlot(DWORD id)
{
    return catalog || (unified && id != windowThread) ? catalogSite : sites[2];
}

struct Thread
{
    HANDLE handle;
    CONTEXT original;
    bool inDealer = false;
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
    c.Dr2 = base + thirdSlot(id);
    c.Dr3 = base + (combined ? offerSite : sites[3]);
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
        // During this thread's synchronous dealer call, borrow early search
        // slot 0 for the common exit and use slot 3 for home allocation.
        bool &inside = it->second.inDealer;
        Address site = i == 2 ? thirdSlot(event.dwThreadId) :
                       combined && inside && i == 0 ? dealerEnd :
                       combined && !inside && i == 3 ? offerSite : sites[i];
        if (c.Rip != base + site || (!draining && !(c.Dr6 & (1ULL << i))))
            continue;
        if (!draining)
        {
            static std::set<std::pair<DWORD,Address>> reported;
            if (unified && reported.size() < 64 && reported.emplace(event.dwThreadId, site).second)
                printf("thread=%lu site=%llx\n", event.dwThreadId, site);
            if (site == catalogSite)
            {
                if (skipCatalog(c)) c.Rip = base + catalogNext;
            }
            else if (site == offerSite && combined)
            {
                if (skipOffer(c)) c.Rip = base + offerNext;
                else
                {
                    inside = true;
                    c.Dr0 = base + dealerEnd;
                    c.Dr3 = base + homeSite;
                }
            }
            else if (site == dealerEnd && combined)
            {
                ++dealerEnds;
                inside = false;
                c.Dr0 = base + sites[0];
                c.Dr3 = base + offerSite;
            }
            else observe(i, c);
        }
        bool moved = c.Rip != base + site;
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
            else if (site == catalogSite)
                ++catalogSkips;
            else if (combined && site == offerSite)
                ++rejectedOffers;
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
    catalog = argc == 4 && !wcscmp(argv[3], L"--catalog");
    unified = argc == 4 && !wcscmp(argv[3], L"--unified");
    combined = unified || catalog || (argc == 4 && !wcscmp(argv[3], L"--combined"));
    rackMode = combined || (argc == 4 && !wcscmp(argv[3], L"--rack-audit")) ||
               (argc == 5 && !wcscmp(argv[3], L"--rack-test"));
    if (rackMode && argc == 5)
    {
        DWORD id = positiveNumber(argv[4]);
        if (!id || id > INT_MAX) return 2;
        rackId = static_cast<int>(id);
    }
    education = argc == 4 && !wcscmp(argv[3], L"--education");
    tripTest = argc == 4 && !wcscmp(argv[3], L"--trip-test");
    familyTest = argc == 4 && !wcscmp(argv[3], L"--family-test");
    if (familyTest)
    {
        sites[0] = 0x86f017;
        sites[2] = 0x6afac0;
    }
    waitingForRemoteLot = tripTest;
    enforce = rackMode || tripTest || (argc == 4 && !wcscmp(argv[3], L"--limit"));
    if (enforce)
    {
        for (int i = 0; i < 3; ++i)
            sites[i] += 18;
        sites[3] = rackMode ? homeSite : 0x6afac0;
        // Four hardware slots. In parking mode replace the early education
        // search with the shared final lot ranking used by both dispatchers.
        if (rackMode) sites[1] = finalSite;
    }
    if (education)
        sites[0] = 0x869d31;
    if (argc != 3 && !education && !enforce && !familyTest)
    {
        puts("Usage: ParkingProbe.exe SOVIET64_PID seconds (1..1800, 0 for untimed --unified) [--education|--limit|--unified|--combined|--catalog|--trip-test|--family-test|--rack-audit|--rack-test LOT_ID].");
        return 2;
    }
    DWORD pid = positiveNumber(argv[1]);
    unsigned seconds = positiveNumber(argv[2]);
    const bool continuous = unified && !wcscmp(argv[2], L"0");
    if (!pid || (!seconds && !continuous) || seconds > 1800)
        return 2;
    if (catalog) puts("Paused shopping only. Reopen purchase dialogs. Restore --combined before resuming.");
    setvbuf(stdout, nullptr, _IONBF, 0);
    if (unified)
    {
        if (!EnumWindows(gameWindow, pid) || !windowThread)
        {
            puts("Expected one visible game window thread. No filters attached.");
            return 2;
        }
        printf("Window thread=%lu. Reopen purchase dialogs and enable Workshop objects.\n", windowThread);
    }
    if (continuous) puts("No timer. Stop with Ctrl+C and wait for detachment before reloading.");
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
    if (unified)
        puts("Unified catalog, dealer, rack and 1200 m filter. Detach before reloading.");
    else if (combined)
        puts("Combined dealer, rack and 1200 m bicycle filter. Detach before reloading.");
    else if (rackMode)
        printf("Parking experiment, lot=%d (0 observes only). Range off. Do not reload or rebuild the lot.\n", rackId);
    else if (tripTest)
        puts("Trip test starts with stock selection until a bicycle is observed over 1200 m from its reserved lot.");
    else if (enforce)
        puts("ACTIVE bicycle filter requested (1200 m). Check attachment and final counters.");
    bool initialBreak = true, draining = false, exited = false;
    ULONGLONG deadline = GetTickCount64() + seconds * 1000ULL;
    for (;;)
    {
        if (!draining && (failed || stopping || (!continuous && GetTickCount64() >= deadline) ||
                          GetFileAttributesW(L"ParkingProbe.stop") != INVALID_FILE_ATTRIBUTES))
        {
            restore();
            draining = true;
        }
        DEBUG_EVENT e{};
        if (rackMode && !draining)
            sampleRack();
        if ((tripTest || familyTest) && !draining)
            sampleLots();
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
            if (unified && e.dwThreadId == windowThread && !draining)
            {
                puts("Game window thread exited. Stopping filters.");
                stopping = 1;
            }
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
    if (catalog || unified)
        printf("catalog checks=%u unresolved=%u verified_skips=%u\n", catalogChecks, catalogUnknown, catalogSkips);
    if (!enforce)
        printf("site=2 prerequisite passed=%u skipped=%u linked_vehicle_checks=%u\n", gatePassed, gateSkipped,
               linkedVehicleChecks);
    if (education)
        printf("tier=1 checks=%u early_exits=%u (site 1 disabled)\n", ageChecks, ageExits);
    if (combined)
        printf("offers=%u unresolved=%u verified_skips=%u exits=%u\n",
               offers, incompleteOffers, rejectedOffers, dealerEnds);
    if (rackMode)
        printf("dealer hits=%u unresolved=%u verified_redirects=%u (site 2 below is final parking)\n",
               hits[3], invalid[3], redirected[3]);
    for (int i = education || familyTest ? 1 : 0; i < (familyTest ? 2 : 3); ++i)
        printf("site=%d hits=%u unresolved=%u verified_redirects=%u\n", i + 1, hits[i], invalid[i], redirected[i]);
    puts(failed ? "Probe error. Check attachment and cleanup." : (exited ? "Game exited." : "Detached."));
    return failed ? 1 : 0;
}
