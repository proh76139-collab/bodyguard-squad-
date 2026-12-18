// file: BodyguardSquad.cpp
// target: GTA V iOS Port (ScriptHookV ASI, x64)
// self-contained, dynamic ScriptHookV exports, no SDK headers/libs
// 8 invincible SMG Marines, group follow, 2-car Granger convoy, engage hostiles

#include <windows.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <math.h>
#include <vector>

struct Vector3 { float x, y, z; };

typedef void (*fn_nativeInit)(UINT64);
typedef void (*fn_nativePush64)(UINT64);
typedef UINT64* (*fn_nativeCall)();
typedef void (*fn_scriptRegister)(HMODULE, void (*)());
typedef void (*fn_scriptUnregister)(HMODULE);
typedef int  (*fn_worldGetAllPeds)(int*, int);

static fn_nativeInit       pNativeInit = nullptr;
static fn_nativePush64     pNativePush64 = nullptr;
static fn_nativeCall       pNativeCall = nullptr;
static fn_scriptRegister   pScriptRegister = nullptr;
static fn_scriptUnregister pScriptUnregister = nullptr;
static fn_worldGetAllPeds  pWorldGetAllPeds = nullptr;
static HMODULE g_hModule = nullptr;

static void Log(const char* msg) {
    char path[MAX_PATH] = {0};
    GetModuleFileNameA(g_hModule, path, MAX_PATH);
    char* slash = strrchr(path, '\\');
    if (!slash) slash = strrchr(path, '/');
    if (slash) *(slash + 1) = 0; else path[0] = 0;
    strcat(path, "BodyguardDebug.log");
    FILE* f = fopen(path, "a");
    if (f) { fprintf(f, "%s\n", msg); fclose(f); }
}

static inline void pushArg(UINT64 v) { pNativePush64(v); }
static inline void pushArg(int v) { pNativePush64((UINT64)(int64_t)v); }
static inline void pushArg(unsigned int v) { pNativePush64((UINT64)v); }
static inline void pushArg(bool v) { pNativePush64(v ? 1ULL : 0ULL); }
static inline void pushArg(const char* v) { pNativePush64((UINT64)(uintptr_t)v); }
static inline void pushArg(int* v) { pNativePush64((UINT64)(uintptr_t)v); }
static inline void pushArg(float v) {
    uint32_t bits = 0;
    memcpy(&bits, &v, sizeof(bits));
    pNativePush64((UINT64)bits);
}

template<typename T, typename... Args>
static T invoke(UINT64 hash, Args... args) {
    pNativeInit(hash);
    int d[] = { 0, (pushArg(args), 0)... };
    (void)d;
    return *(T*)pNativeCall();
}

template<typename... Args>
static void invokeVoid(UINT64 hash, Args... args) {
    pNativeInit(hash);
    int d[] = { 0, (pushArg(args), 0)... };
    (void)d;
    pNativeCall();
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
static const UINT64 N_GET_PED_NEARBY_PEDS              = 0x23F8F5FC7E8C696AULL;

static const int GUARD_COUNT = 8;
static const float FOLLOW_RADIUS = 3.0f;
static const float ENGAGE_RADIUS = 65.0f;

static std::vector<int> g_guards;
static std::vector<int> g_vehicles;
static int g_groupIndex = -1;
static int g_lastTask = 0;
static int g_lastSpawn = 0;
static bool g_hashes = false;
static uint32_t g_pedHash = 0, g_vehHash = 0, g_wpnHash = 0, g_playerRel = 0;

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

    int slot = (int)g_guards.size();
    double angle = slot * (3.14159265358979323846 * 2.0 / GUARD_COUNT);
    float x = ppos.x + (float)cos(angle) * FOLLOW_RADIUS;
    float y = ppos.y + (float)sin(angle) * FOLLOW_RADIUS;
    float z = ppos.z;

    int ped = invoke<int>(N_CREATE_PED, 4, g_pedHash, x, y, z, phead, false, true);
    if (ped == 0 || !invoke<bool>(N_DOES_ENTITY_EXIST, ped)) {
        Log("CREATE_PED failed");
        return;
    }

    setupGuard(ped);
    g_guards.push_back(ped);

    char buf[96];
    sprintf(buf, "spawned guard #%d handle=%d", (int)g_guards.size(), ped);
    Log(buf);
}

static void maintainGuards() {
    for (size_t i = 0; i < g_guards.size(); ) {
        int g = g_guards[i];
        if (g == 0 || !invoke<bool>(N_DOES_ENTITY_EXIST, g) ||
            invoke<bool>(N_IS_PED_DEAD_OR_DYING, g, true)) {
            g_guards.erase(g_guards.begin() + i);
        } else {
            invokeVoid(N_SET_ENTITY_INVINCIBLE, g, true);
            ++i;
        }
    }
}

static void ensureVehicles(int playerVeh, int needed) {
    for (size_t i = 0; i < g_vehicles.size(); ) {
        int v = g_vehicles[i];
        if (v == 0 || !invoke<bool>(N_DOES_ENTITY_EXIST, v) ||
            invoke<int>(N_GET_ENTITY_HEALTH, v) <= 0) {
            g_vehicles.erase(g_vehicles.begin() + i);
        } else ++i;
    }

    if ((int)g_vehicles.size() >= needed) return;
    if (!ensureModel(g_vehHash)) return;

    Vector3 base = invoke<Vector3>(N_GET_ENTITY_COORDS, playerVeh, true);
    float heading = invoke<float>(N_GET_ENTITY_HEADING, playerVeh);
    Vector3 fwd = invoke<Vector3>(N_GET_ENTITY_FORWARD_VECTOR, playerVeh);

    int idx = (int)g_vehicles.size();
    float backDist = 9.0f + idx * 8.0f;
    float x = base.x - fwd.x * backDist;
    float y = base.y - fwd.y * backDist;
    float z = base.z;

    int v = invoke<int>(N_CREATE_VEHICLE, g_vehHash, x, y, z, heading, false, true);
    if (v == 0 || !invoke<bool>(N_DOES_ENTITY_EXIST, v)) return;

    invokeVoid(N_SET_ENTITY_INVINCIBLE, v, true);
    invokeVoid(N_SET_VEHICLE_ON_GROUND_PROPERLY, v, 5.0f);
    g_vehicles.push_back(v);
    Log("spawned squad vehicle");
}

static void seatGuards() {
    int seats[4] = { -1, 0, 1, 2 };
    int gi = 0;

    for (int v : g_vehicles) {
        if (!invoke<bool>(N_DOES_ENTITY_EXIST, v)) continue;

        for (int s = 0; s < 4; ++s) {
            if (gi >= (int)g_guards.size()) return;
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
            for (int v : g_vehicles) {
                if (!invoke<bool>(N_DOES_ENTITY_EXIST, v)) continue;
                int driver = invoke<int>(N_GET_PED_IN_VEHICLE_SEAT, v, -1);
                if (driver == 0 || !invoke<bool>(N_DOES_ENTITY_EXIST, driver)) continue;
                invokeVoid(N_TASK_VEHICLE_FOLLOW, driver, v, playerVeh, 40.0f, 786603, 6);
            }
        }
    } else if (now - g_lastTask > 600) {
        g_lastTask = now;
        for (int g : g_guards) {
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
    int allPeds[1024];
    int count = 0;

    if (pWorldGetAllPeds) {
        count = pWorldGetAllPeds(allPeds, 1024);
    } else {
        int nearbyPeds[2048];
        memset(nearbyPeds, 0, sizeof(nearbyPeds));
        count = invoke<int>(N_GET_PED_NEARBY_PEDS, player, nearbyPeds, -1, 0);
        if (count > 1024) count = 1024;
        for (int i = 0; i < count; ++i) allPeds[i] = nearbyPeds[i * 2];
    }

    if (count <= 0) return;
    Vector3 ppos = invoke<Vector3>(N_GET_ENTITY_COORDS, player, true);

    for (int i = 0; i < count; ++i) {
        int ped = allPeds[i];
        if (ped == 0 || ped == player) continue;
        if (!invoke<bool>(N_DOES_ENTITY_EXIST, ped)) continue;
        if (invoke<bool>(N_IS_PED_DEAD_OR_DYING, ped, true)) continue;

        bool isGuard = false;
        for (int g : g_guards) if (g == ped) { isGuard = true; break; }
        if (isGuard) continue;

        if (pWorldGetAllPeds) {
            Vector3 pos = invoke<Vector3>(N_GET_ENTITY_COORDS, ped, true);
            float dx = pos.x - ppos.x;
            float dy = pos.y - ppos.y;
            float dz = pos.z - ppos.z;
            if (dx * dx + dy * dy + dz * dz > ENGAGE_RADIUS * ENGAGE_RADIUS) continue;
        }

        bool hostile = invoke<bool>(N_IS_PED_IN_COMBAT, ped, player);
        if (!hostile) {
            for (int g : g_guards) {
                if (invoke<bool>(N_DOES_ENTITY_EXIST, g) &&
                    invoke<bool>(N_IS_PED_IN_COMBAT, ped, g)) {
                    hostile = true;
                    break;
                }
            }
        }
        if (!hostile) continue;

        for (int g : g_guards) {
            if (!invoke<bool>(N_DOES_ENTITY_EXIST, g)) continue;
            if (invoke<bool>(N_IS_PED_DEAD_OR_DYING, g, true)) continue;
            if (invoke<bool>(N_IS_PED_IN_COMBAT, g, ped)) continue;
            invokeVoid(N_TASK_COMBAT_PED, g, ped, 0, 16);
        }
    }
}

static void ScriptMain() {
    Log("ScriptMain started");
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
                Log("hashes resolved");
            }

            if (g_groupIndex < 0) {
                invokeVoid(N_SET_PED_AS_GROUP_LEADER, player, 0);
                g_groupIndex = invoke<int>(N_GET_PED_GROUP_INDEX, player);
                if (g_groupIndex < 0) g_groupIndex = 0;
                Log("group leader set");
            }

            maintainGuards();

            if ((int)g_guards.size() < GUARD_COUNT && now - g_lastSpawn > 250) {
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
            g_hModule = hInstance;
            Log("DLL_PROCESS_ATTACH");

            {
                HMODULE shv = GetModuleHandleA("ScriptHookV.dll");
                if (!shv) shv = LoadLibraryA("ScriptHookV.dll");
                if (!shv) {
                    Log("ERROR: ScriptHookV.dll not found");
                    return TRUE;
                }

                pNativeInit = (fn_nativeInit)GetProcAddress(shv, "nativeInit");
                pNativePush64 = (fn_nativePush64)GetProcAddress(shv, "nativePush64");
                pNativeCall = (fn_nativeCall)GetProcAddress(shv, "nativeCall");
                pScriptRegister = (fn_scriptRegister)GetProcAddress(shv, "scriptRegister");
                pScriptUnregister = (fn_scriptUnregister)GetProcAddress(shv, "scriptUnregister");
                pWorldGetAllPeds = (fn_worldGetAllPeds)GetProcAddress(shv, "worldGetAllPeds");

                if (!pNativeInit || !pNativePush64 || !pNativeCall || !pScriptRegister) {
                    Log("ERROR: ScriptHookV exports missing");
                    return TRUE;
                }

                pScriptRegister(hInstance, ScriptMain);
                Log("scriptRegistered");
            }
            break;

        case DLL_PROCESS_DETACH:
            if (pScriptUnregister) pScriptUnregister(hInstance);
            break;
    }
    return TRUE;
}
