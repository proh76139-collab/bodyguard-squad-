// file: BodyguardSquad.cpp
// target: GTA V iOS Port (ScriptHookV ASI, x64)
// links directly against ScriptHookV.dll imports — no dynamic GetProcAddress
// 8 invincible SMG Marines, group follow, 2-car Granger convoy, engage hostiles

#include <windows.h>
#include <stdint.h>

struct Vector3 { float x, y, z; };

extern "C" {
    __declspec(dllimport) void nativeInit(UINT64 hash);
    __declspec(dllimport) void nativePush64(UINT64 val);
    __declspec(dllimport) UINT64* nativeCall();
    __declspec(dllimport) void scriptRegister(HMODULE hModule, void (*func)());
    __declspec(dllimport) void scriptUnregister(HMODULE hModule);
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

template<typename T, typename... Args>
static T invoke(UINT64 hash, Args... args) {
    nativeInit(hash);
    int d[] = { 0, (pushArg(args), 0)... };
    (void)d;
    return *(T*)nativeCall();
}

template<typename... Args>
static void invokeVoid(UINT64 hash, Args... args) {
    nativeInit(hash);
    int d[] = { 0, (pushArg(args), 0)... };
    (void)d;
    nativeCall();
}

// Native hashes
static const UINT64 N_WAIT                             = 0x4EDE34FBADD967A6ULL;
static const UINT64 N_GET_HASH_KEY                     = 0xD24D37CC275948CCULL;
static const UINT64 N_PLAYER_PED_ID                    = 0xD80958FC74E988A6ULL;
static const UINT64 N_DOES_ENTITY_EXIST                = 0x7239B21A38F536BAULL;
static const UINT64 N_IS_PED_DEAD_OR_DYING             = 0x3317DEDB88C95BF3ULL;
static const UINT64 N_GET_GAME_TIMER                   = 0x9CD27B0045628463ULL;
static const UINT64 N_REQUEST_MODEL                    = 0x963D27A58DF860ACULL;
static const UINT64 N_HAS_MODEL_LOADED                 = 0x98A4EB5D89A0C952ULL;
static const UINT64 N_GET_ENTITY_COORDS                = 0x3FEF770D40960D5AULL;
static const UINT64 N_GET_ENTITY_HEADING               = 0xE83D4F9BA2A38914ULL;
static const UINT64 N_CREATE_PED                       = 0xD49F9B0955C367DEULL;
static const UINT64 N_SET_ENTITY_INVINCIBLE            = 0x3882114BDE571AD4ULL;
static const UINT64 N_SET_ENTITY_HEALTH                = 0x6B76DC1F3AE6E6A3ULL;
static const UINT64 N_GIVE_WEAPON_TO_PED               = 0xBF0FD6E56C964FCBULL;
static const UINT64 N_SET_PED_COMBAT_ABILITY           = 0xC7622C0D36B2FDA8ULL;
static const UINT64 N_SET_PED_COMBAT_MOVEMENT          = 0x4D9CA1009AFBD057ULL;
static const UINT64 N_SET_PED_COMBAT_RANGE             = 0x3C606747B23E497BULL;
static const UINT64 N_SET_PED_RELATIONSHIP_GROUP_HASH  = 0xC80A74AC829DDD92ULL;
static const UINT64 N_SET_PED_CAN_BE_TARGETTED_BY_PLAYER = 0x7D7A2E43E74E2EB8ULL;
static const UINT64 N_SET_CAN_ATTACK_FRIENDLY          = 0x0EA95F0C3D28C933ULL;
static const UINT64 N_SET_PED_CAN_SWITCH_WEAPON        = 0x6C0E2E0125610278ULL;
static const UINT64 N_SET_PED_DROPS_WEAPONS_WHEN_DEAD  = 0x476AE72C1D19D1A8ULL;
static const UINT64 N_SET_PED_AS_GROUP_LEADER          = 0x5F890841E3EE63E2ULL;
static const UINT64 N_GET_PED_GROUP_INDEX              = 0xF1620ECB50E01DE7ULL;
static const UINT64 N_SET_PED_AS_GROUP_MEMBER          = 0x9F65DBC537E59AD5ULL;
static const UINT64 N_IS_PED_IN_ANY_VEHICLE            = 0x997ABD671D25CA0BULL;
static const UINT64 N_GET_VEHICLE_PED_IS_IN            = 0x9A9112A0FE9A4713ULL;
static const UINT64 N_IS_PED_IN_COMBAT                 = 0x4852FC386E2E1BB5ULL;
static const UINT64 N_TASK_COMBAT_PED                  = 0xF166E48407BAC484ULL;
static const UINT64 N_TASK_FOLLOW_TO_OFFSET_OF_ENTITY  = 0x304AE42E357B8C7EULL;
static const UINT64 N_TASK_LEAVE_VEHICLE               = 0xD3DBCE61A490BE02ULL;
static const UINT64 N_CREATE_VEHICLE                   = 0xAF35D0D2583051B0ULL;
static const UINT64 N_GET_ENTITY_FORWARD_VECTOR        = 0x44A8FCB8ED227738ULL;
static const UINT64 N_SET_VEHICLE_ON_GROUND_PROPERLY   = 0x49733E92263139D1ULL;
static const UINT64 N_GET_PED_IN_VEHICLE_SEAT          = 0xBB40DD2270B65366ULL;
static const UINT64 N_SET_PED_INTO_VEHICLE             = 0xF75B0D629E1C063DULL;
static const UINT64 N_TASK_VEHICLE_FOLLOW              = 0xFC545A9F0626E3B6ULL;
static const UINT64 N_GET_ENTITY_HEALTH                = 0xEEF059FAD016D209ULL;
static const UINT64 N_GET_PED_NEARBY_PEDS              = 0x23F8F5FC7E8C4A6BULL;

static const int GUARD_COUNT = 8;
static const float ENGAGE_RADIUS = 65.0f;

static int g_guards[GUARD_COUNT];
static int g_guardCount = 0;

static int g_vehicles[2];
static int g_vehicleCount = 0;

static int g_groupIndex = -1;
static int g_lastTask = 0;
static int g_lastSpawn = 0;
static bool g_hashes = false;

static uint32_t g_pedHash = 0;
static uint32_t g_vehHash = 0;
static uint32_t g_wpnHash = 0;
static uint32_t g_playerRel = 0;

static const float GUARD_OFFSETS[GUARD_COUNT][2] = {
    { 0.0f,  3.0f }, { 2.0f,  2.0f }, { 3.0f,  0.0f }, { 2.0f, -2.0f },
    { 0.0f, -3.0f }, { -2.0f, -2.0f }, { -3.0f, 0.0f }, { -2.0f,  2.0f }
};

static void removeGuardAt(int idx) {
    for (int i = idx; i < g_guardCount - 1; ++i) g_guards[i] = g_guards[i + 1];
    g_guardCount--;
}

static void removeVehicleAt(int idx) {
    for (int i = idx; i < g_vehicleCount - 1; ++i) g_vehicles[i] = g_vehicles[i + 1];
    g_vehicleCount--;
}

static bool ensureModel(uint32_t hash) {
    if (invoke<bool>(N_HAS_MODEL_LOADED, hash)) return true;
    invokeVoid(N_REQUEST_MODEL, hash);
    return false;
}

static void setupGuard(int ped) {
    invokeVoid(N_SET_ENTITY_INVINCIBLE, ped, true);
    invokeVoid(N_SET_ENTITY_HEALTH, ped, 200, 0);
    invokeVoid(N_GIVE_WEAPON_TO_PED, ped, g_wpnHash, 9999, false, true);

    invokeVoid(N_SET_PED_COMBAT_ABILITY, ped, 2);
    invokeVoid(N_SET_PED_COMBAT_MOVEMENT, ped, 2);
    invokeVoid(N_SET_PED_COMBAT_RANGE, ped, 2);

    invokeVoid(N_SET_PED_RELATIONSHIP_GROUP_HASH, ped, g_playerRel);
    invokeVoid(N_SET_PED_CAN_BE_TARGETTED_BY_PLAYER, ped, false);
    invokeVoid(N_SET_CAN_ATTACK_FRIENDLY, ped, false, false);
    invokeVoid(N_SET_PED_CAN_SWITCH_WEAPON, ped, false);
    invokeVoid(N_SET_PED_DROPS_WEAPONS_WHEN_DEAD, ped, false);

    if (g_groupIndex >= 0) {
        invokeVoid(N_SET_PED_AS_GROUP_MEMBER, ped, g_groupIndex);
    }
}

static void spawnOneGuard(int player) {
    Vector3 ppos = invoke<Vector3>(N_GET_ENTITY_COORDS, player, true);
    float phead = invoke<float>(N_GET_ENTITY_HEADING, player);

    int slot = g_guardCount;
    float x = ppos.x + GUARD_OFFSETS[slot][0];
    float y = ppos.y + GUARD_OFFSETS[slot][1];
    float z = ppos.z;

    int ped = invoke<int>(N_CREATE_PED, 4, g_pedHash, x, y, z, phead, false, true);
    if (ped == 0 || !invoke<bool>(N_DOES_ENTITY_EXIST, ped)) return;

    setupGuard(ped);
    g_guards[g_guardCount++] = ped;
}

static void maintainGuards() {
    for (int i = 0; i < g_guardCount; ) {
        int g = g_guards[i];
        if (g == 0 || !invoke<bool>(N_DOES_ENTITY_EXIST, g) ||
            invoke<bool>(N_IS_PED_DEAD_OR_DYING, g, true)) {
            removeGuardAt(i);
        } else {
            invokeVoid(N_SET_ENTITY_INVINCIBLE, g, true);
            ++i;
        }
    }
}

static void ensureVehicles(int playerVeh, int needed) {
    for (int i = 0; i < g_vehicleCount; ) {
        int v = g_vehicles[i];
        if (v == 0 || !invoke<bool>(N_DOES_ENTITY_EXIST, v) ||
            invoke<int>(N_GET_ENTITY_HEALTH, v) <= 0) {
            removeVehicleAt(i);
        } else ++i;
    }

    if (g_vehicleCount >= needed) return;
    if (!ensureModel(g_vehHash)) return;

    Vector3 base = invoke<Vector3>(N_GET_ENTITY_COORDS, playerVeh, true);
    float heading = invoke<float>(N_GET_ENTITY_HEADING, playerVeh);
    Vector3 fwd = invoke<Vector3>(N_GET_ENTITY_FORWARD_VECTOR, playerVeh);

    float backDist = 9.0f + g_vehicleCount * 8.0f;
    float x = base.x - fwd.x * backDist;
    float y = base.y - fwd.y * backDist;
    float z = base.z;

    int v = invoke<int>(N_CREATE_VEHICLE, g_vehHash, x, y, z, heading, false, true);
    if (v == 0 || !invoke<bool>(N_DOES_ENTITY_EXIST, v)) return;

    invokeVoid(N_SET_ENTITY_INVINCIBLE, v, true);
    invokeVoid(N_SET_VEHICLE_ON_GROUND_PROPERLY, v, 5.0f);
    g_vehicles[g_vehicleCount++] = v;
}

static void seatGuards() {
    int seats[4] = { -1, 0, 1, 2 };
    int gi = 0;

    for (int vi = 0; vi < g_vehicleCount; ++vi) {
        int v = g_vehicles[vi];
        if (!invoke<bool>(N_DOES_ENTITY_EXIST, v)) continue;

        for (int s = 0; s < 4; ++s) {
            if (gi >= g_guardCount) return;
            int seat = seats[s];

            int occupant = invoke<int>(N_GET_PED_IN_VEHICLE_SEAT, v, seat);
            if (occupant != 0 && invoke<bool>(N_DOES_ENTITY_EXIST, occupant)) continue;

            int g = g_guards[gi++];
            if (!invoke<bool>(N_DOES_ENTITY_EXIST, g)) continue;
            if (invoke<bool>(N_IS_PED_IN_ANY_VEHICLE, g, false)) continue;

            invokeVoid(N_SET_PED_INTO_VEHICLE, g, v, seat);
        }
    }
}

static void handleFollowAndVehicles(int player, int now) {
    bool inVeh = invoke<bool>(N_IS_PED_IN_ANY_VEHICLE, player, false);

    if (inVeh) {
        int playerVeh = invoke<int>(N_GET_VEHICLE_PED_IS_IN, player, false);
        if (playerVeh == 0 || !invoke<bool>(N_DOES_ENTITY_EXIST, playerVeh)) return;

        ensureVehicles(playerVeh, 2);
        seatGuards();

        if (now - g_lastTask > 600) {
            g_lastTask = now;
            for (int vi = 0; vi < g_vehicleCount; ++vi) {
                int v = g_vehicles[vi];
                if (!invoke<bool>(N_DOES_ENTITY_EXIST, v)) continue;

                int driver = invoke<int>(N_GET_PED_IN_VEHICLE_SEAT, v, -1);
                if (driver == 0 || !invoke<bool>(N_DOES_ENTITY_EXIST, driver)) continue;

                invokeVoid(N_TASK_VEHICLE_FOLLOW, driver, v, playerVeh, 40.0f, 786603, 6);
            }
        }
    } else if (now - g_lastTask > 600) {
        g_lastTask = now;
        for (int i = 0; i < g_guardCount; ++i) {
            int g = g_guards[i];
            if (!invoke<bool>(N_DOES_ENTITY_EXIST, g)) continue;

            if (invoke<bool>(N_IS_PED_IN_ANY_VEHICLE, g, false)) {
                int v = invoke<int>(N_GET_VEHICLE_PED_IS_IN, g, false);
                if (v != 0) invokeVoid(N_TASK_LEAVE_VEHICLE, g, v, 0);
                continue;
            }

            if (!invoke<bool>(N_IS_PED_IN_COMBAT, g, 0)) {
                invokeVoid(N_TASK_FOLLOW_TO_OFFSET_OF_ENTITY, g, player, 0.0f, -2.0f, 0.0f, 1.0f, -1, 1.0f, true);
            }
        }
    }
}

static void engageEnemies(int player) {
    int nearbyPeds[2048];
    int count = invoke<int>(N_GET_PED_NEARBY_PEDS, player, nearbyPeds, -1);
    if (count <= 0) return;
    if (count > 1024) count = 1024;

    for (int i = 0; i < count; ++i) {
        int ped = nearbyPeds[i * 2];
        if (ped == 0 || ped == player) continue;
        if (!invoke<bool>(N_DOES_ENTITY_EXIST, ped)) continue;
        if (invoke<bool>(N_IS_PED_DEAD_OR_DYING, ped, true)) continue;

        bool isGuard = false;
        for (int g = 0; g < g_guardCount; ++g) {
            if (g_guards[g] == ped) { isGuard = true; break; }
        }
        if (isGuard) continue;

        bool hostile = invoke<bool>(N_IS_PED_IN_COMBAT, ped, player);
        if (!hostile) {
            for (int g = 0; g < g_guardCount; ++g) {
                int gh = g_guards[g];
                if (invoke<bool>(N_DOES_ENTITY_EXIST, gh) &&
                    invoke<bool>(N_IS_PED_IN_COMBAT, ped, gh)) {
                    hostile = true;
                    break;
                }
            }
        }
        if (!hostile) continue;

        for (int g = 0; g < g_guardCount; ++g) {
            int gh = g_guards[g];
            if (!invoke<bool>(N_DOES_ENTITY_EXIST, gh)) continue;
            if (invoke<bool>(N_IS_PED_DEAD_OR_DYING, gh, true)) continue;
            if (invoke<bool>(N_IS_PED_IN_COMBAT, gh, ped)) continue;
            invokeVoid(N_TASK_COMBAT_PED, gh, ped, 0, 16);
        }
    }
}

static void ScriptMain() {
    while (true) {
        int player = invoke<int>(N_PLAYER_PED_ID);
        if (player != 0 && invoke<bool>(N_DOES_ENTITY_EXIST, player) &&
            !invoke<bool>(N_IS_PED_DEAD_OR_DYING, player, true)) {

            int now = invoke<int>(N_GET_GAME_TIMER);

            if (!g_hashes) {
                g_pedHash = invoke<unsigned int>(N_GET_HASH_KEY, "s_m_y_marine_01");
                g_vehHash = invoke<unsigned int>(N_GET_HASH_KEY, "granger");
                g_wpnHash = invoke<unsigned int>(N_GET_HASH_KEY, "WEAPON_SMG");
                g_playerRel = invoke<unsigned int>(N_GET_HASH_KEY, "PLAYER");
                g_hashes = true;
            }

            if (g_groupIndex < 0) {
                invokeVoid(N_SET_PED_AS_GROUP_LEADER, player, 0);
                g_groupIndex = invoke<int>(N_GET_PED_GROUP_INDEX, player);
                if (g_groupIndex < 0) g_groupIndex = 0;
            }

            maintainGuards();

            if (g_guardCount < GUARD_COUNT && now - g_lastSpawn > 250) {
                if (ensureModel(g_pedHash)) {
                    spawnOneGuard(player);
                    g_lastSpawn = now;
                }
            }

            handleFollowAndVehicles(player, now);
            engageEnemies(player);
        }

        invokeVoid(N_WAIT, 0);
    }
}

BOOL APIENTRY DllMain(HMODULE hInstance, DWORD reason, LPVOID lpReserved) {
    switch (reason) {
        case DLL_PROCESS_ATTACH:
            scriptRegister(hInstance, ScriptMain);
            break;
        case DLL_PROCESS_DETACH:
            scriptUnregister(hInstance);
            break;
    }
    return TRUE;
}
