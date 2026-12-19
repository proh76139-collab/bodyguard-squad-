
// file: BodyguardSquad.cpp
// target: GTA V iOS Port (ScriptHookV ASI x64) — v20
// squad cars: Granger 0x9628879C -> Sultan 0x39D6779E fallback (no player car clone)
// combat: skip cop ped types (6/14/27/29), COMBAT_ATTRIBUTE 46=false, TASK_COMBAT_PED on non-cop hostiles
// weapon: SMG equipped + re-asserted each tick

#include <windows.h>
#include <stdint.h>

struct Vector3 { float x, y, z; };

extern "C" {
    __declspec(dllimport) void nativeInit(UINT64 hash);
    __declspec(dllimport) void nativePush64(UINT64 val);
    __declspec(dllimport) UINT64* nativeCall();
    __declspec(dllimport) void scriptRegister(HMODULE hModule, void (*func)());
    __declspec(dllimport) void scriptUnregister(HMODULE hModule);
    __declspec(dllimport) void scriptWait(DWORD waitTime);
    __declspec(dllimport) void keyboardHandlerRegister(void (*func)(DWORD, WORD, BYTE, BOOL, BOOL, BOOL, BOOL));
    __declspec(dllimport) void keyboardHandlerUnregister(void (*func)(DWORD, WORD, BYTE, BOOL, BOOL, BOOL, BOOL));
}

static inline void pushArg(UINT64 v) { nativePush64(v); }
static inline void pushArg(int v) { nativePush64((UINT64)(int64_t)v); }
static inline void pushArg(unsigned int v) { nativePush64((UINT64)v); }
static inline void pushArg(bool v) { nativePush64(v ? 1ULL : 0ULL); }
static inline void pushArg(const char* v) { nativePush64((UINT64)(uintptr_t)v); }
static inline void pushArg(int* v) { nativePush64((UINT64)(uintptr_t)v); }
static inline void pushArg(float v) {
    union { float f; uint32_t u; } c;
    c.f = v;
    nativePush64((UINT64)c.u);
}

static void pushAll() {}
template<typename T, typename... Rest>
static void pushAll(T first, Rest... rest) {
    pushArg(first);
    pushAll(rest...);
}

template<typename T, typename... Args>
static T invoke(UINT64 hash, Args... args) {
    nativeInit(hash);
    pushAll(args...);
    return *(T*)nativeCall();
}

template<typename... Args>
static void invokeVoid(UINT64 hash, Args... args) {
    nativeInit(hash);
    pushAll(args...);
    nativeCall();
}

static const UINT64 N_PLAYER_PED_ID                      = 0xD80958FC74E988A6ULL;
static const UINT64 N_DOES_ENTITY_EXIST                  = 0x7239B21A38F536BAULL;
static const UINT64 N_IS_PED_DEAD_OR_DYING               = 0x3317DEDB88C95BF3ULL;
static const UINT64 N_GET_GAME_TIMER                     = 0x9CD27B0045628463ULL;
static const UINT64 N_REQUEST_MODEL                      = 0x963D27A58DF860ACULL;
static const UINT64 N_GET_ENTITY_COORDS                  = 0x3FEF770D40960D5AULL;
static const UINT64 N_GET_ENTITY_HEADING                 = 0xE83D4F9BA2A38914ULL;
static const UINT64 N_GET_ENTITY_FORWARD_VECTOR          = 0x44A8FCB8ED227738ULL;
static const UINT64 N_CLONE_PED                          = 0xEF29A16337FACADBULL;
static const UINT64 N_DELETE_PED                         = 0x9614299DCB53E54BULL;
static const UINT64 N_SET_ENTITY_AS_MISSION_ENTITY       = 0xDC19C288082E586EULL;
static const UINT64 N_SET_ENTITY_INVINCIBLE              = 0x3882114BDE571AD4ULL;
static const UINT64 N_SET_ENTITY_HEALTH                  = 0x6B76DC1F3AE6E6A3ULL;
static const UINT64 N_SET_PED_MAX_HEALTH                 = 0x166E7CF68597D8B5ULL;
static const UINT64 N_GIVE_WEAPON_TO_PED                 = 0xBF0FD6E56C964FCBULL;
static const UINT64 N_SET_CURRENT_PED_WEAPON             = 0xADF692B254977C0CULL;
static const UINT64 N_SET_PED_COMBAT_ABILITY             = 0xC7622C0D36B2FDA8ULL;
static const UINT64 N_SET_PED_COMBAT_MOVEMENT            = 0x4D9CA1009AFBD057ULL;
static const UINT64 N_SET_PED_COMBAT_RANGE               = 0x3C606747B23E497BULL;
static const UINT64 N_SET_PED_COMBAT_ATTRIBUTES          = 0x9F7794730795E019ULL;
static const UINT64 N_SET_PED_CAN_BE_TARGETTED_BY_PLAYER = 0x7D7A2E43E74E2EB8ULL;
static const UINT64 N_SET_CAN_ATTACK_FRIENDLY            = 0x0EA95F0C3D28C933ULL;
static const UINT64 N_SET_BLOCKING_OF_NON_TEMPORARY_EVENTS = 0x9F8AA94D6D97DBF4ULL;
static const UINT64 N_SET_PED_CAN_SWITCH_WEAPON          = 0x6C0E2E0125610278ULL;
static const UINT64 N_SET_PED_DROPS_WEAPONS_WHEN_DEAD    = 0x476AE72C1D19D1A8ULL;
static const UINT64 N_SET_PED_AS_GROUP_LEADER            = 0x5F890841E3EE63E2ULL;
static const UINT64 N_GET_PED_GROUP_INDEX                = 0xF1620ECB50E01DE7ULL;
static const UINT64 N_SET_PED_AS_GROUP_MEMBER            = 0x9F65DBC537E59AD5ULL;
static const UINT64 N_SET_PED_NEVER_LEAVES_GROUP         = 0x3DBFC55D5C1D0FC4ULL;
static const UINT64 N_IS_PED_IN_ANY_VEHICLE              = 0x997ABD671D25CA0BULL;
static const UINT64 N_GET_VEHICLE_PED_IS_IN              = 0x9A9112A0FE9A4713ULL;
static const UINT64 N_IS_PED_IN_COMBAT                   = 0x4852FC386E2E1BB5ULL;
static const UINT64 N_GET_PED_TYPE                       = 0xFF0596F6ED49C61EULL;
static const UINT64 N_TASK_COMBAT_PED                    = 0xF166E48407BAC484ULL;
static const UINT64 N_TASK_FOLLOW_TO_OFFSET_OF_ENTITY    = 0x304AE42E357B8C7EULL;
static const UINT64 N_TASK_LEAVE_VEHICLE                 = 0xD3DBCE61A490BE02ULL;
static const UINT64 N_CREATE_VEHICLE                     = 0xAF35D0D2583051B0ULL;
static const UINT64 N_SET_VEHICLE_ON_GROUND_PROPERLY     = 0x49733E92263139D1ULL;
static const UINT64 N_GET_PED_IN_VEHICLE_SEAT            = 0xBB40DD2270B65366ULL;
static const UINT64 N_SET_PED_INTO_VEHICLE               = 0xF75B0D629E1C063DULL;
static const UINT64 N_TASK_VEHICLE_FOLLOW                = 0xFC545A9F0626E3B6ULL;
static const UINT64 N_GET_ENTITY_HEALTH                  = 0xEEF059FAD016D209ULL;
static const UINT64 N_GET_PED_NEARBY_PEDS                = 0x23F8F5FC7E8C4A6BULL;
static const UINT64 N_IS_CONTROL_JUST_PRESSED            = 0x580417101DDB492FULL;
static const UINT64 N_DRAW_RECT                          = 0x3A618A217E5154F0ULL;
static const UINT64 N_SET_TEXT_FONT                      = 0x66E0276CC5F6B9DAULL;
static const UINT64 N_SET_TEXT_SCALE                     = 0x07C837F9A01C34C9ULL;
static const UINT64 N_SET_TEXT_COLOUR                    = 0xBE6B23FFA53FB442ULL;
static const UINT64 N_SET_TEXT_CENTRE                    = 0xC02F4DBFB51D988BULL;
static const UINT64 N_SET_TEXT_DROP_SHADOW               = 0x1CA3E9EAC9D93E5EULL;
static const UINT64 N_BEGIN_TEXT_COMMAND_DISPLAY_TEXT    = 0x25FBB336DF1804CBULL;
static const UINT64 N_ADD_TEXT_COMPONENT_STRING          = 0x6C188BE134E074AAULL;
static const UINT64 N_END_TEXT_COMMAND_DISPLAY_TEXT      = 0xCD015E5BB0D96A57ULL;

static const int GUARD_COUNT = 8;
static const float GUARD_OFFSETS[GUARD_COUNT][2] = {
    { 0.0f,  3.0f }, { 2.0f,  2.0f }, { 3.0f,  0.0f }, { 2.0f, -2.0f },
    { 0.0f, -3.0f }, { -2.0f, -2.0f }, { -3.0f, 0.0f }, { -2.0f,  2.0f }
};

static const uint32_t VEH_GRANGER = 0x9628879Cu; // granger
static const uint32_t VEH_SULTAN  = 0x39D6779Eu; // sultan fallback
static const uint32_t WPN_HASH    = 0x2BE6766Bu; // WEAPON_SMG

static int g_guards[GUARD_COUNT];
static int g_guardCount = 0;
static int g_vehicles[4];
static int g_vehicleCount = 0;
static int g_lastReturn = 0;

static int g_groupIndex = -1;
static int g_lastTask = 0;
static int g_lastEngage = 0;
static int g_lastSeat = 0;
static int g_lastToggle = 0;
static int g_lastNav = 0;
static int g_lastCarTry = 0;
static int g_carFailStart = 0;
static bool g_useSultan = false;
static int g_pendingCars = 0;
static bool g_menuOpen = false;
static int g_menuIndex = 0;
static int g_pendingAction = 0;

static int g_nearby[2048];

static volatile bool g_reqToggle = false;
static volatile bool g_reqUp = false;
static volatile bool g_reqDown = false;
static volatile bool g_reqLeft = false;
static volatile bool g_reqRight = false;
static volatile bool g_reqSelect = false;
static volatile bool g_reqCancel = false;

static void OnKeyboard(DWORD key, WORD repeats, BYTE scanCode, BOOL isExtended, BOOL isWithAlt, BOOL wasDownBefore, BOOL isUpNow) {
    (void)repeats; (void)isExtended; (void)isWithAlt; (void)wasDownBefore;
    if (isUpNow) return;

    if (key == 'Y' || key == VK_F9 || scanCode == 0x15 || scanCode == 0x43) {
        g_reqToggle = true; return;
    }
    if (key == VK_UP || key == 'W' || key == VK_NUMPAD8 || scanCode == 0x48 || scanCode == 0x11) {
        g_reqUp = true; return;
    }
    if (key == VK_DOWN || key == 'S' || key == VK_NUMPAD2 || scanCode == 0x50 || scanCode == 0x1F) {
        g_reqDown = true; return;
    }
    if (key == VK_LEFT || key == VK_NUMPAD4 || scanCode == 0x4B) {
        g_reqLeft = true; return;
    }
    if (key == VK_RIGHT || key == VK_NUMPAD6 || scanCode == 0x4D) {
        g_reqRight = true; return;
    }
    if (key == VK_RETURN || key == VK_SPACE || key == 'A' || key == 'E' || key == 'F' ||
        key == VK_NUMPAD0 || key == VK_NUMPAD5 ||
        scanCode == 0x1C || scanCode == 0x39 || scanCode == 0x1E || scanCode == 0x12 ||
        scanCode == 0x21 || scanCode == 0x22 || scanCode == 0x52 || scanCode == 0x4C) {
        g_reqSelect = true; return;
    }
    if (key == VK_BACK || key == VK_ESCAPE || key == 'B' || key == VK_DECIMAL ||
        scanCode == 0x0E || scanCode == 0x01 || scanCode == 0x30 || scanCode == 0x53) {
        g_reqCancel = true;
    }
}

static bool controlPressed(int group, int control) {
    return invoke<bool>(N_IS_CONTROL_JUST_PRESSED, group, control);
}
static bool anyControl(int c) {
    return controlPressed(0, c) || controlPressed(1, c) || controlPressed(2, c);
}
static bool padPrev() {
    return g_reqUp || g_reqLeft ||
           anyControl(27) || anyControl(172) || anyControl(30) || anyControl(32) || anyControl(34);
}
static bool padNext() {
    return g_reqDown || g_reqRight ||
           anyControl(28) || anyControl(173) || anyControl(31) || anyControl(33) || anyControl(35);
}
static bool padSelect() {
    return g_reqSelect || anyControl(176) || anyControl(201) || anyControl(18);
}
static bool padCancel() {
    return g_reqCancel || anyControl(177) || anyControl(202);
}

static void RemoveGuardAt(int idx) {
    for (int i = idx; i < g_guardCount - 1; ++i) g_guards[i] = g_guards[i + 1];
    g_guardCount--;
}
static void RemoveVehicleAt(int idx) {
    for (int i = idx; i < g_vehicleCount - 1; ++i) g_vehicles[i] = g_vehicles[i + 1];
    g_vehicleCount--;
}
static void ClearGuards() {
    for (int i = 0; i < g_guardCount; ++i) {
        int g = g_guards[i];
        if (g != 0 && invoke<bool>(N_DOES_ENTITY_EXIST, g)) {
            invokeVoid(N_SET_ENTITY_AS_MISSION_ENTITY, g, true, true);
            int tmp = g;
            invokeVoid(N_DELETE_PED, &tmp);
        }
    }
    g_guardCount = 0;
}

static bool isGuard(int ped) {
    for (int i = 0; i < g_guardCount; ++i) if (g_guards[i] == ped) return true;
    return false;
}

static bool isCopType(int ped) {
    int t = invoke<int>(N_GET_PED_TYPE, ped);
    // COP=6, COP/SWAT variants 14, 27, 29; avoid law enforcement
    return (t == 6 || t == 14 || t == 27 || t == 29);
}

static uint32_t currentVehHash() {
    return g_useSultan ? VEH_SULTAN : VEH_GRANGER;
}

static void SetupFriendlyGuard(int ped, int slot) {
    invokeVoid(N_SET_ENTITY_AS_MISSION_ENTITY, ped, true, true);
    invokeVoid(N_SET_ENTITY_INVINCIBLE, ped, true);
    invokeVoid(N_SET_PED_MAX_HEALTH, ped, 200);
    invokeVoid(N_SET_ENTITY_HEALTH, ped, 200, 0);

    invokeVoid(N_GIVE_WEAPON_TO_PED, ped, WPN_HASH, 9999, true, true);
    invokeVoid(N_SET_CURRENT_PED_WEAPON, ped, WPN_HASH, true);

    invokeVoid(N_SET_CAN_ATTACK_FRIENDLY, ped, false, false);
    invokeVoid(N_SET_BLOCKING_OF_NON_TEMPORARY_EVENTS, ped, false);
    invokeVoid(N_SET_PED_COMBAT_ABILITY, ped, 2);
    invokeVoid(N_SET_PED_COMBAT_MOVEMENT, ped, 2);
    invokeVoid(N_SET_PED_COMBAT_RANGE, ped, 2);

    // 46=false: do not auto-fight police/random; TASK_COMBAT_PED drives combat
    invokeVoid(N_SET_PED_COMBAT_ATTRIBUTES, ped, 46, false);
    invokeVoid(N_SET_PED_COMBAT_ATTRIBUTES, ped, 5, false);
    invokeVoid(N_SET_PED_COMBAT_ATTRIBUTES, ped, 1, true);
    invokeVoid(N_SET_PED_COMBAT_ATTRIBUTES, ped, 2, true);
    invokeVoid(N_SET_PED_COMBAT_ATTRIBUTES, ped, 3, true);

    invokeVoid(N_SET_PED_CAN_BE_TARGETTED_BY_PLAYER, ped, false);
    invokeVoid(N_SET_PED_CAN_SWITCH_WEAPON, ped, false);
    invokeVoid(N_SET_PED_DROPS_WEAPONS_WHEN_DEAD, ped, false);

    if (g_groupIndex >= 0) {
        invokeVoid(N_SET_PED_AS_GROUP_MEMBER, ped, g_groupIndex);
        invokeVoid(N_SET_PED_NEVER_LEAVES_GROUP, ped, true);
    }

    int player = invoke<int>(N_PLAYER_PED_ID);
    invokeVoid(N_TASK_FOLLOW_TO_OFFSET_OF_ENTITY, ped, player,
        GUARD_OFFSETS[slot][0], GUARD_OFFSETS[slot][1], 0.0f, 1.0f, -1, 1.0f, true);
}

static bool SpawnOneGuard(int player, int slot) {
    int ped = invoke<int>(N_CLONE_PED, player, 0.0f, false, true);
    g_lastReturn = ped;
    if (ped == 0) return false;

    SetupFriendlyGuard(ped, slot);
    g_guards[g_guardCount++] = ped;
    return true;
}

static void SpawnAllGuards(int player) {
    ClearGuards();
    for (int i = 0; i < GUARD_COUNT; ++i) SpawnOneGuard(player, i);
}

static void EngageEnemies(int player, int now) {
    if (now - g_lastEngage < 200) return;
    g_lastEngage = now;

    int count = invoke<int>(N_GET_PED_NEARBY_PEDS, player, g_nearby, -1);
    if (count <= 0) return;
    if (count > 1024) count = 1024;

    for (int i = 0; i < count; ++i) {
        int ped = g_nearby[i * 2];
        if (ped == 0 || ped == player) continue;
        if (!invoke<bool>(N_DOES_ENTITY_EXIST, ped)) continue;
        if (invoke<bool>(N_IS_PED_DEAD_OR_DYING, ped, true)) continue;
        if (isGuard(ped)) continue;
        if (isCopType(ped)) continue; // never auto-engage cops

        bool hostile = invoke<bool>(N_IS_PED_IN_COMBAT, ped, player);
        if (!hostile) {
            for (int gi = 0; gi < g_guardCount; ++gi) {
                int g = g_guards[gi];
                if (g == 0 || !invoke<bool>(N_DOES_ENTITY_EXIST, g)) continue;
                if (invoke<bool>(N_IS_PED_IN_COMBAT, ped, g)) { hostile = true; break; }
            }
        }
        if (!hostile) continue;

        for (int gi = 0; gi < g_guardCount; ++gi) {
            int g = g_guards[gi];
            if (g == 0 || !invoke<bool>(N_DOES_ENTITY_EXIST, g)) continue;
            if (invoke<bool>(N_IS_PED_DEAD_OR_DYING, g, true)) continue;
            if (invoke<bool>(N_IS_PED_IN_COMBAT, g, ped)) continue;
            invokeVoid(N_TASK_COMBAT_PED, g, ped, 0, 16);
        }
    }
}

static void SeatGuards() {
    int seats[4] = { -1, 0, 1, 2 };

    for (int vi = 0; vi < g_vehicleCount; ++vi) {
        int v = g_vehicles[vi];
        if (!invoke<bool>(N_DOES_ENTITY_EXIST, v)) continue;

        for (int s = 0; s < 4; ++s) {
            int seat = seats[s];
            int occupant = invoke<int>(N_GET_PED_IN_VEHICLE_SEAT, v, seat);
            if (occupant != 0 && invoke<bool>(N_DOES_ENTITY_EXIST, occupant)) continue;

            for (int gi = 0; gi < g_guardCount; ++gi) {
                int g = g_guards[gi];
                if (g == 0 || !invoke<bool>(N_DOES_ENTITY_EXIST, g)) continue;
                if (invoke<bool>(N_IS_PED_DEAD_OR_DYING, g, true)) continue;
                if (invoke<bool>(N_IS_PED_IN_ANY_VEHICLE, g, false)) continue;

                invokeVoid(N_SET_PED_INTO_VEHICLE, g, v, seat);
                if (invoke<bool>(N_IS_PED_IN_ANY_VEHICLE, g, false)) break;
            }
        }
    }
}

static bool EnsureVehicles(int playerVeh, int needed, int now) {
    for (int i = 0; i < g_vehicleCount; ) {
        int v = g_vehicles[i];
        if (v == 0 || !invoke<bool>(N_DOES_ENTITY_EXIST, v) ||
            invoke<int>(N_GET_ENTITY_HEALTH, v) <= 0) {
            RemoveVehicleAt(i);
        } else ++i;
    }
    if (g_vehicleCount >= needed) return true;

    uint32_t modelHash = currentVehHash();
    invokeVoid(N_REQUEST_MODEL, modelHash);

    Vector3 base = invoke<Vector3>(N_GET_ENTITY_COORDS, playerVeh, true);
    float heading = invoke<float>(N_GET_ENTITY_HEADING, playerVeh);
    Vector3 fwd = invoke<Vector3>(N_GET_ENTITY_FORWARD_VECTOR, playerVeh);

    while (g_vehicleCount < needed && g_vehicleCount < 4) {
        float backDist = 8.0f + g_vehicleCount * 8.0f;
        int v = invoke<int>(N_CREATE_VEHICLE, modelHash,
            base.x - fwd.x * backDist,
            base.y - fwd.y * backDist,
            base.z, heading, false, true);
        if (v == 0) {
            if (g_carFailStart == 0) g_carFailStart = now;
            else if (now - g_carFailStart > 2000) {
                g_useSultan = !g_useSultan;
                g_carFailStart = now;
            }
            break;
        }
        invokeVoid(N_SET_ENTITY_INVINCIBLE, v, true);
        invokeVoid(N_SET_VEHICLE_ON_GROUND_PROPERLY, v, 5.0f);
        g_vehicles[g_vehicleCount++] = v;
        g_carFailStart = 0;
    }

    return g_vehicleCount >= needed;
}

static void ProcessPendingCars(int player, int now) {
    if (g_pendingCars <= 0) return;
    if (now - g_lastCarTry < 250) return;
    g_lastCarTry = now;
    if (g_vehicleCount >= 4) { g_pendingCars = 0; return; }

    uint32_t modelHash = currentVehHash();
    invokeVoid(N_REQUEST_MODEL, modelHash);

    int baseEnt = player;
    if (invoke<bool>(N_IS_PED_IN_ANY_VEHICLE, player, false)) {
        int pv = invoke<int>(N_GET_VEHICLE_PED_IS_IN, player, false);
        if (pv != 0) baseEnt = pv;
    }

    Vector3 base = invoke<Vector3>(N_GET_ENTITY_COORDS, baseEnt, true);
    float heading = invoke<float>(N_GET_ENTITY_HEADING, baseEnt);
    Vector3 fwd = invoke<Vector3>(N_GET_ENTITY_FORWARD_VECTOR, baseEnt);

    float backDist = 7.0f + g_vehicleCount * 7.0f;
    int v = invoke<int>(N_CREATE_VEHICLE, modelHash,
        base.x - fwd.x * backDist,
        base.y - fwd.y * backDist,
        base.z, heading, false, true);
    if (v == 0) {
        if (g_carFailStart == 0) g_carFailStart = now;
        else if (now - g_carFailStart > 2000) {
            g_useSultan = !g_useSultan;
            g_carFailStart = now;
        }
        return;
    }

    invokeVoid(N_SET_ENTITY_INVINCIBLE, v, true);
    invokeVoid(N_SET_VEHICLE_ON_GROUND_PROPERLY, v, 5.0f);
    g_vehicles[g_vehicleCount++] = v;
    g_carFailStart = 0;
    g_pendingCars--;
    SeatGuards();
}

static void HandleFollowAndVehicles(int player, int now) {
    bool inVeh = invoke<bool>(N_IS_PED_IN_ANY_VEHICLE, player, false);

    if (inVeh) {
        int playerVeh = invoke<int>(N_GET_VEHICLE_PED_IS_IN, player, false);
        if (playerVeh == 0 || !invoke<bool>(N_DOES_ENTITY_EXIST, playerVeh)) return;

        bool ready = EnsureVehicles(playerVeh, 2, now);

        if (ready) {
            if (now - g_lastSeat > 500) {
                g_lastSeat = now;
                SeatGuards();
            }
            if (now - g_lastTask > 800) {
                g_lastTask = now;
                for (int vi = 0; vi < g_vehicleCount; ++vi) {
                    int v = g_vehicles[vi];
                    if (!invoke<bool>(N_DOES_ENTITY_EXIST, v)) continue;
                    int driver = invoke<int>(N_GET_PED_IN_VEHICLE_SEAT, v, -1);
                    if (driver == 0 || !invoke<bool>(N_DOES_ENTITY_EXIST, driver)) continue;
                    if (invoke<bool>(N_IS_PED_IN_COMBAT, driver, 0)) continue;
                    invokeVoid(N_TASK_VEHICLE_FOLLOW, driver, v, playerVeh, 40.0f, 786603, 6);
                }
            }
        } else if (now - g_lastTask > 600) {
            g_lastTask = now;
            for (int i = 0; i < g_guardCount; ++i) {
                int g = g_guards[i];
                if (!invoke<bool>(N_DOES_ENTITY_EXIST, g)) continue;
                if (invoke<bool>(N_IS_PED_IN_ANY_VEHICLE, g, false)) continue;
                if (invoke<bool>(N_IS_PED_IN_COMBAT, g, 0)) continue;
                invokeVoid(N_TASK_FOLLOW_TO_OFFSET_OF_ENTITY, g, player,
                    GUARD_OFFSETS[i][0], GUARD_OFFSETS[i][1], 0.0f, 1.0f, -1, 1.0f, true);
            }
        }
    } else if (now - g_lastTask > 800) {
        g_lastTask = now;
        for (int i = 0; i < g_guardCount; ++i) {
            int g = g_guards[i];
            if (!invoke<bool>(N_DOES_ENTITY_EXIST, g)) continue;
            if (invoke<bool>(N_IS_PED_IN_ANY_VEHICLE, g, false)) {
                int v = invoke<int>(N_GET_VEHICLE_PED_IS_IN, g, false);
                if (v != 0) invokeVoid(N_TASK_LEAVE_VEHICLE, g, v, 0);
                continue;
            }
            if (invoke<bool>(N_IS_PED_IN_COMBAT, g, 0)) continue;
            invokeVoid(N_TASK_FOLLOW_TO_OFFSET_OF_ENTITY, g, player,
                GUARD_OFFSETS[i][0], GUARD_OFFSETS[i][1], 0.0f, 1.0f, -1, 1.0f, true);
        }
    }
}

static void MaintainGuards() {
    for (int i = 0; i < g_guardCount; ) {
        int g = g_guards[i];
        bool exists = (g != 0) && invoke<bool>(N_DOES_ENTITY_EXIST, g);
        bool dead = exists && invoke<bool>(N_IS_PED_DEAD_OR_DYING, g, true);
        if (!exists || dead) {
            RemoveGuardAt(i);
            continue;
        }
        invokeVoid(N_SET_ENTITY_INVINCIBLE, g, true);
        invokeVoid(N_SET_CAN_ATTACK_FRIENDLY, g, false, false);
        invokeVoid(N_SET_BLOCKING_OF_NON_TEMPORARY_EVENTS, g, false);
        invokeVoid(N_SET_PED_COMBAT_ATTRIBUTES, g, 46, false);

        if (!invoke<bool>(N_IS_PED_IN_ANY_VEHICLE, g, false)) {
            invokeVoid(N_SET_CURRENT_PED_WEAPON, g, WPN_HASH, true);
        }
        ++i;
    }
}

static void DrawText(const char* text, float x, float y, float scale, int r, int g, int b, int a, bool center, bool shadow) {
    invokeVoid(N_SET_TEXT_FONT, 4);
    invokeVoid(N_SET_TEXT_SCALE, scale, scale);
    invokeVoid(N_SET_TEXT_COLOUR, r, g, b, a);
    invokeVoid(N_SET_TEXT_CENTRE, center);
    if (shadow) invokeVoid(N_SET_TEXT_DROP_SHADOW);
    invokeVoid(N_BEGIN_TEXT_COMMAND_DISPLAY_TEXT, "STRING");
    invokeVoid(N_ADD_TEXT_COMPONENT_STRING, text);
    invokeVoid(N_END_TEXT_COMMAND_DISPLAY_TEXT, x, y);
}

static void DrawUI() {
    float hy = 0.25f;
    invokeVoid(N_DRAW_RECT, 0.04f, hy + 0.015f, 0.02f, 0.03f, 0, 255, 120, 255, 0);

    char status[56];
    int idx = 0;
    status[idx++] = 'G'; status[idx++] = ':';
    status[idx++] = (char)('0' + (g_guardCount % 10));
    status[idx++] = '/'; status[idx++] = '8';
    status[idx++] = ' '; status[idx++] = 'V'; status[idx++] = ':';
    status[idx++] = (char)('0' + (g_vehicleCount % 10));
    status[idx++] = ' '; status[idx++] = 'v'; status[idx++] = '2'; status[idx++] = '0';
    status[idx++] = ' '; status[idx++] = '['; status[idx++] = 'Y'; status[idx++] = '/'; status[idx++] = 'F'; status[idx++] = '9'; status[idx++] = ']';
    status[idx] = 0;

    DrawText(status, 0.065f, hy, 0.32f, 180, 255, 180, 255, false, true);

    if (!g_menuOpen) return;

    const char* items[4] = {
        "Spawn 8 Bodyguards",
        "Spawn 2 Squad Cars",
        "Rally Guards",
        "Close Menu"
    };

    float cx = 0.50f;
    float top = 0.30f;
    invokeVoid(N_DRAW_RECT, cx, top + 0.125f, 0.38f, 0.31f, 0, 0, 0, 210, 0);
    invokeVoid(N_DRAW_RECT, cx, top, 0.38f, 0.048f, 25, 95, 180, 240, 0);
    DrawText("BODYGUARD SQUAD", cx, top - 0.014f, 0.34f, 255, 255, 255, 255, true, true);

    float itemStartY = top + 0.052f;
    for (int i = 0; i < 4; ++i) {
        float ry = itemStartY + i * 0.052f + 0.025f;
        if (i == g_menuIndex)
            invokeVoid(N_DRAW_RECT, cx, ry, 0.36f, 0.044f, 45, 115, 215, 230, 0);
        DrawText(items[i], cx - 0.17f, itemStartY + i * 0.052f, 0.30f, 255, 255, 255, 255, false, true);
    }
    DrawText("D-PAD / OK Select", cx, top + 0.275f, 0.26f, 220, 220, 220, 240, true, true);
}

static void ScriptMain() {
    while (true) {
        DrawUI();

        int now = invoke<int>(N_GET_GAME_TIMER);
        int player = invoke<int>(N_PLAYER_PED_ID);

        bool playerValid = (player != 0 &&
                            invoke<bool>(N_DOES_ENTITY_EXIST, player) &&
                            !invoke<bool>(N_IS_PED_DEAD_OR_DYING, player, true));

        if (playerValid) {
            if (g_groupIndex < 0) {
                invokeVoid(N_SET_PED_AS_GROUP_LEADER, player, 0);
                g_groupIndex = invoke<int>(N_GET_PED_GROUP_INDEX, player);
                if (g_groupIndex < 0) g_groupIndex = 0;
            }

            MaintainGuards();
            EngageEnemies(player, now);
            ProcessPendingCars(player, now);

            if (controlPressed(0, 45) || controlPressed(2, 45)) g_reqToggle = true;
            if (g_reqToggle && now - g_lastToggle > 300) {
                g_reqToggle = false;
                g_lastToggle = now;
                g_menuOpen = !g_menuOpen;
                if (g_menuOpen) g_menuIndex = 0;
            }

            if (g_menuOpen && now - g_lastNav > 120) {
                bool select = padSelect();
                bool prev = padPrev();
                bool next = padNext();
                bool cancel = padCancel();
                if (select) { g_pendingAction = g_menuIndex + 1; g_lastNav = now; }
                else if (cancel) { g_menuOpen = false; g_lastNav = now; }
                else if (prev) { g_menuIndex = (g_menuIndex + 3) % 4; g_lastNav = now; }
                else if (next) { g_menuIndex = (g_menuIndex + 1) % 4; g_lastNav = now; }
            }

            g_reqUp = false; g_reqDown = false; g_reqLeft = false; g_reqRight = false;
            g_reqSelect = false; g_reqCancel = false;

            if (g_pendingAction != 0) {
                int act = g_pendingAction;
                g_pendingAction = 0;
                if (act == 1) {
                    SpawnAllGuards(player);
                    g_menuOpen = false;
                } else if (act == 2) {
                    g_pendingCars = 2;
                    g_lastCarTry = 0;
                    g_menuOpen = false;
                } else if (act == 3) {
                    for (int i = 0; i < g_guardCount; ++i) {
                        int g = g_guards[i];
                        if (!invoke<bool>(N_DOES_ENTITY_EXIST, g)) continue;
                        invokeVoid(N_TASK_FOLLOW_TO_OFFSET_OF_ENTITY, g, player,
                            GUARD_OFFSETS[i][0], GUARD_OFFSETS[i][1], 0.0f, 1.0f, -1, 1.0f, true);
                    }
                    g_menuOpen = false;
                } else if (act == 4) {
                    g_menuOpen = false;
                }
            }

            HandleFollowAndVehicles(player, now);
        }

        scriptWait(0);
    }
}

BOOL APIENTRY DllMain(HMODULE hInstance, DWORD reason, LPVOID lpReserved) {
    (void)lpReserved;
    switch (reason) {
        case DLL_PROCESS_ATTACH:
            keyboardHandlerRegister(OnKeyboard);
            scriptRegister(hInstance, ScriptMain);
            break;
        case DLL_PROCESS_DETACH:
            keyboardHandlerUnregister(OnKeyboard);
            scriptUnregister(hInstance);
            break;
    }
    return TRUE;
}
