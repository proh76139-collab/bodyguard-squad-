// file: BodyguardSquad.cpp
// target: GTA V iOS Port (ScriptHookV ASI x64)
// Y key / controller Y opens menu; auto-spawns 8 invincible SMG Marines + 2-car Granger convoy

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

static const UINT64 N_WAIT                               = 0x4EDE34FBADD967A6ULL;
static const UINT64 N_GET_HASH_KEY                       = 0xD24D37CC275948CCULL;
static const UINT64 N_PLAYER_PED_ID                      = 0xD80958FC74E988A6ULL;
static const UINT64 N_DOES_ENTITY_EXIST                  = 0x7239B21A38F536BAULL;
static const UINT64 N_IS_PED_DEAD_OR_DYING               = 0x3317DEDB88C95BF3ULL;
static const UINT64 N_GET_GAME_TIMER                     = 0x9CD27B0045628463ULL;
static const UINT64 N_REQUEST_MODEL                      = 0x963D27A58DF860ACULL;
static const UINT64 N_HAS_MODEL_LOADED                   = 0x98A4EB5D89A0C952ULL;
static const UINT64 N_SET_MODEL_AS_NO_LONGER_NEEDED      = 0xE532F5D78798DAABULL;
static const UINT64 N_GET_ENTITY_COORDS                  = 0x3FEF770D40960D5AULL;
static const UINT64 N_GET_ENTITY_HEADING                 = 0xE83D4F9BA2A38914ULL;
static const UINT64 N_GET_ENTITY_FORWARD_VECTOR          = 0x44A8FCB8ED227738ULL;
static const UINT64 N_CREATE_PED                         = 0xD49F9B0955C367DEULL;
static const UINT64 N_DELETE_PED                         = 0x9614299DCB53E54BULL;
static const UINT64 N_SET_ENTITY_AS_MISSION_ENTITY       = 0xDC19C288082E586EULL;
static const UINT64 N_SET_ENTITY_INVINCIBLE              = 0x3882114BDE571AD4ULL;
static const UINT64 N_SET_ENTITY_HEALTH                  = 0x6B76DC1F3AE6E6A3ULL;
static const UINT64 N_SET_PED_MAX_HEALTH                 = 0x166E7CF68597D8B5ULL;
static const UINT64 N_GIVE_WEAPON_TO_PED                 = 0xBF0FD6E56C964FCBULL;
static const UINT64 N_SET_PED_COMBAT_ABILITY             = 0xC7622C0D36B2FDA8ULL;
static const UINT64 N_SET_PED_COMBAT_MOVEMENT            = 0x4D9CA1009AFBD057ULL;
static const UINT64 N_SET_PED_COMBAT_RANGE               = 0x3C606747B23E497BULL;
static const UINT64 N_SET_PED_COMBAT_ATTRIBUTES          = 0x9F7794730795E019ULL;
static const UINT64 N_SET_PED_RELATIONSHIP_GROUP_HASH    = 0xC80A74AC829DDD92ULL;
static const UINT64 N_SET_PED_CAN_BE_TARGETTED_BY_PLAYER = 0x7D7A2E43E74E2EB8ULL;
static const UINT64 N_SET_CAN_ATTACK_FRIENDLY            = 0x0EA95F0C3D28C933ULL;
static const UINT64 N_SET_PED_CAN_SWITCH_WEAPON          = 0x6C0E2E0125610278ULL;
static const UINT64 N_SET_PED_DROPS_WEAPONS_WHEN_DEAD    = 0x476AE72C1D19D1A8ULL;
static const UINT64 N_SET_PED_AS_GROUP_LEADER            = 0x5F890841E3EE63E2ULL;
static const UINT64 N_GET_PED_GROUP_INDEX                = 0xF1620ECB50E01DE7ULL;
static const UINT64 N_SET_PED_AS_GROUP_MEMBER            = 0x9F65DBC537E59AD5ULL;
static const UINT64 N_SET_PED_NEVER_LEAVES_GROUP         = 0x3DBFC55D5C1D0FC4ULL;
static const UINT64 N_IS_PED_IN_ANY_VEHICLE              = 0x997ABD671D25CA0BULL;
static const UINT64 N_GET_VEHICLE_PED_IS_IN              = 0x9A9112A0FE9A4713ULL;
static const UINT64 N_IS_PED_IN_COMBAT                   = 0x4852FC386E2E1BB5ULL;
static const UINT64 N_TASK_FOLLOW_TO_OFFSET_OF_ENTITY    = 0x304AE42E357B8C7EULL;
static const UINT64 N_TASK_LEAVE_VEHICLE                 = 0xD3DBCE61A490BE02ULL;
static const UINT64 N_CREATE_VEHICLE                     = 0xAF35D0D2583051B0ULL;
static const UINT64 N_SET_VEHICLE_ON_GROUND_PROPERLY     = 0x49733E92263139D1ULL;
static const UINT64 N_GET_PED_IN_VEHICLE_SEAT            = 0xBB40DD2270B65366ULL;
static const UINT64 N_SET_PED_INTO_VEHICLE               = 0xF75B0D629E1C063DULL;
static const UINT64 N_TASK_VEHICLE_FOLLOW                = 0xFC545A9F0626E3B6ULL;
static const UINT64 N_GET_ENTITY_HEALTH                  = 0xEEF059FAD016D209ULL;
static const UINT64 N_SET_ENTITY_COORDS                  = 0x06843DA7060A026BULL;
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

static int g_guards[GUARD_COUNT];
static int g_guardCount = 0;
static int g_vehicles[2];
static int g_vehicleCount = 0;

static int g_groupIndex = -1;
static int g_lastTask = 0;
static int g_lastToggleTime = 0;
static int g_lastNavTime = 0;
static bool g_hashes = false;
static bool g_autoSpawned = false;
static bool g_menuOpen = false;
static int g_menuIndex = 0;
static int g_pendingAction = 0;

static uint32_t g_pedHash = 0x705E61F20A509099u;    // s_m_y_marine_01
static uint32_t g_vehHash = 0x9628879C0DA3C841u;    // granger
static uint32_t g_wpnHash = 0x2BE6766Bu;            // WEAPON_SMG
static uint32_t g_playerRel = 0xF8204EF17410BF43u;  // PLAYER

static bool g_keyPrev[256] = { false };

static bool keyPressed(int vk) {
    int idx = vk & 0xFF;
    bool down = (GetAsyncKeyState(vk) & 0x8000) != 0;
    bool pressed = down && !g_keyPrev[idx];
    g_keyPrev[idx] = down;
    return pressed;
}

static void removeGuardAt(int idx) {
    for (int i = idx; i < g_guardCount - 1; ++i) g_guards[i] = g_guards[i + 1];
    g_guardCount--;
}

static void removeVehicleAt(int idx) {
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

static void SetupGuard(int ped) {
    invokeVoid(N_SET_ENTITY_INVINCIBLE, ped, true);
    invokeVoid(N_SET_PED_MAX_HEALTH, ped, 200);
    invokeVoid(N_SET_ENTITY_HEALTH, ped, 200, 0);
    invokeVoid(N_GIVE_WEAPON_TO_PED, ped, g_wpnHash, 9999, false, true);

    invokeVoid(N_SET_PED_COMBAT_ABILITY, ped, 2);
    invokeVoid(N_SET_PED_COMBAT_MOVEMENT, ped, 2);
    invokeVoid(N_SET_PED_COMBAT_RANGE, ped, 2);
    invokeVoid(N_SET_PED_COMBAT_ATTRIBUTES, ped, 46, true);
    invokeVoid(N_SET_PED_COMBAT_ATTRIBUTES, ped, 1, true);
    invokeVoid(N_SET_PED_COMBAT_ATTRIBUTES, ped, 2, true);
    invokeVoid(N_SET_PED_COMBAT_ATTRIBUTES, ped, 3, true);
    invokeVoid(N_SET_PED_COMBAT_ATTRIBUTES, ped, 4, true);

    invokeVoid(N_SET_PED_RELATIONSHIP_GROUP_HASH, ped, g_playerRel);
    invokeVoid(N_SET_PED_CAN_BE_TARGETTED_BY_PLAYER, ped, false);
    invokeVoid(N_SET_CAN_ATTACK_FRIENDLY, ped, false, false);
    invokeVoid(N_SET_PED_CAN_SWITCH_WEAPON, ped, false);
    invokeVoid(N_SET_PED_DROPS_WEAPONS_WHEN_DEAD, ped, false);

    if (g_groupIndex >= 0) {
        invokeVoid(N_SET_PED_AS_GROUP_MEMBER, ped, g_groupIndex);
        invokeVoid(N_SET_PED_NEVER_LEAVES_GROUP, ped, true);
    }
}

static void SpawnSquadBlocking(int player) {
    invokeVoid(N_REQUEST_MODEL, g_pedHash);
    for (int i = 0; i < 150; ++i) {
        if (invoke<bool>(N_HAS_MODEL_LOADED, g_pedHash)) break;
        invokeVoid(N_WAIT, 0);
    }

    Vector3 ppos = invoke<Vector3>(N_GET_ENTITY_COORDS, player, true);
    float phead = invoke<float>(N_GET_ENTITY_HEADING, player);
    Vector3 fwd = invoke<Vector3>(N_GET_ENTITY_FORWARD_VECTOR, player);

    for (int i = 0; i < GUARD_COUNT; ++i) {
        float x = ppos.x + GUARD_OFFSETS[i][0];
        float y = ppos.y + GUARD_OFFSETS[i][1];
        float z = ppos.z;

        int ped = invoke<int>(N_CREATE_PED, 4, g_pedHash, x, y, z, phead, false, true);
        if (ped == 0 || !invoke<bool>(N_DOES_ENTITY_EXIST, ped)) {
            x = ppos.x + fwd.x * (2.0f + i);
            y = ppos.y + fwd.y * (2.0f + i);
            ped = invoke<int>(N_CREATE_PED, 4, g_pedHash, x, y, z, phead, false, true);
        }
        if (ped != 0 && invoke<bool>(N_DOES_ENTITY_EXIST, ped)) {
            SetupGuard(ped);
            g_guards[g_guardCount++] = ped;
        }
        invokeVoid(N_WAIT, 0);
    }

    invokeVoid(N_SET_MODEL_AS_NO_LONGER_NEEDED, g_pedHash);
}

static void SeatGuards() {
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

static void SpawnVehiclesBlocking(int player) {
    invokeVoid(N_REQUEST_MODEL, g_vehHash);
    for (int i = 0; i < 150; ++i) {
        if (invoke<bool>(N_HAS_MODEL_LOADED, g_vehHash)) break;
        invokeVoid(N_WAIT, 0);
    }

    Vector3 base = invoke<Vector3>(N_GET_ENTITY_COORDS, player, true);
    float heading = invoke<float>(N_GET_ENTITY_HEADING, player);
    Vector3 fwd = invoke<Vector3>(N_GET_ENTITY_FORWARD_VECTOR, player);

    while (g_vehicleCount < 2) {
        float backDist = 6.0f + g_vehicleCount * 8.0f;
        float x = base.x - fwd.x * backDist;
        float y = base.y - fwd.y * backDist;
        float z = base.z;

        int v = invoke<int>(N_CREATE_VEHICLE, g_vehHash, x, y, z, heading, false, true);
        if (v == 0 || !invoke<bool>(N_DOES_ENTITY_EXIST, v)) break;

        invokeVoid(N_SET_ENTITY_INVINCIBLE, v, true);
        invokeVoid(N_SET_VEHICLE_ON_GROUND_PROPERLY, v, 5.0f);
        g_vehicles[g_vehicleCount++] = v;
        invokeVoid(N_WAIT, 0);
    }

    invokeVoid(N_SET_MODEL_AS_NO_LONGER_NEEDED, g_vehHash);
    SeatGuards();
}

static void EnsureVehiclesNonBlocking(int player, int needed) {
    for (int i = 0; i < g_vehicleCount; ) {
        int v = g_vehicles[i];
        if (v == 0 || !invoke<bool>(N_DOES_ENTITY_EXIST, v) ||
            invoke<int>(N_GET_ENTITY_HEALTH, v) <= 0) {
            removeVehicleAt(i);
        } else ++i;
    }

    if (g_vehicleCount >= needed) return;
    if (!invoke<bool>(N_HAS_MODEL_LOADED, g_vehHash)) {
        invokeVoid(N_REQUEST_MODEL, g_vehHash);
        return;
    }

    Vector3 base = invoke<Vector3>(N_GET_ENTITY_COORDS, player, true);
    float heading = invoke<float>(N_GET_ENTITY_HEADING, player);
    Vector3 fwd = invoke<Vector3>(N_GET_ENTITY_FORWARD_VECTOR, player);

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

static void HandleFollowAndVehicles(int player, int now) {
    bool inVeh = invoke<bool>(N_IS_PED_IN_ANY_VEHICLE, player, false);

    if (inVeh) {
        int playerVeh = invoke<int>(N_GET_VEHICLE_PED_IS_IN, player, false);
        if (playerVeh == 0 || !invoke<bool>(N_DOES_ENTITY_EXIST, playerVeh)) return;

        EnsureVehiclesNonBlocking(playerVeh, 2);
        SeatGuards();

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

static void MaintainGuards() {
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

static void drawText(const char* text, float x, float y, float scale, int r, int g, int b, int a, bool center, bool shadow) {
    invokeVoid(N_SET_TEXT_FONT, 4);
    invokeVoid(N_SET_TEXT_SCALE, scale, scale);
    invokeVoid(N_SET_TEXT_COLOUR, r, g, b, a);
    invokeVoid(N_SET_TEXT_CENTRE, center);
    if (shadow) invokeVoid(N_SET_TEXT_DROP_SHADOW);
    invokeVoid(N_BEGIN_TEXT_COMMAND_DISPLAY_TEXT, "STRING");
    invokeVoid(N_ADD_TEXT_COMPONENT_STRING, text);
    invokeVoid(N_END_TEXT_COMMAND_DISPLAY_TEXT, x, y, 0);
}

static void DrawUI() {
    drawText("Bodyguard Squad [Y]", 0.015f, 0.02f, 0.30f, 180, 255, 180, 230, false, true);

    if (!g_menuOpen) return;

    const char* items[4] = {
        "Spawn 8 Bodyguards",
        "Spawn 2 Squad Cars",
        "Rally Guards Here",
        "Close Menu"
    };

    float cx = 0.16f;
    float top = 0.28f;
    invokeVoid(N_DRAW_RECT, cx, top + 0.125f, 0.26f, 0.32f, 0, 0, 0, 195, 0);
    invokeVoid(N_DRAW_RECT, cx, top, 0.26f, 0.045f, 25, 95, 180, 235, 0);
    drawText("BODYGUARD SQUAD", cx, top - 0.014f, 0.40f, 255, 255, 255, 255, true, true);

    float itemStartY = top + 0.045f;
    for (int i = 0; i < 4; ++i) {
        float ry = itemStartY + i * 0.045f + 0.0225f;
        if (i == g_menuIndex)
            invokeVoid(N_DRAW_RECT, cx, ry, 0.25f, 0.04f, 45, 115, 215, 215, 0);
        drawText(items[i], cx - 0.115f, itemStartY + i * 0.045f, 0.33f, 255, 255, 255, 255, false, true);
    }

    drawText("Y / D-Pad / A Select", cx, top + 0.245f, 0.27f, 210, 210, 210, 230, true, true);
}

static void ScriptMain() {
    while (true) {
        int now = invoke<int>(N_GET_GAME_TIMER);
        int player = invoke<int>(N_PLAYER_PED_ID);

        bool playerValid = (player != 0 &&
                            invoke<bool>(N_DOES_ENTITY_EXIST, player) &&
                            !invoke<bool>(N_IS_PED_DEAD_OR_DYING, player, true));

        if (playerValid) {
            if (!g_hashes) {
                uint32_t hPed = invoke<unsigned int>(N_GET_HASH_KEY, "s_m_y_marine_01");
                uint32_t hVeh = invoke<unsigned int>(N_GET_HASH_KEY, "granger");
                uint32_t hWpn = invoke<unsigned int>(N_GET_HASH_KEY, "WEAPON_SMG");
                uint32_t hRel = invoke<unsigned int>(N_GET_HASH_KEY, "PLAYER");
                if (hPed) g_pedHash = hPed;
                if (hVeh) g_vehHash = hVeh;
                if (hWpn) g_wpnHash = hWpn;
                if (hRel) g_playerRel = hRel;
                g_hashes = true;
            }

            if (g_groupIndex < 0) {
                invokeVoid(N_SET_PED_AS_GROUP_LEADER, player, 0);
                g_groupIndex = invoke<int>(N_GET_PED_GROUP_INDEX, player);
                if (g_groupIndex < 0) g_groupIndex = 0;
            }

            // Auto-spawn after 2 seconds
            if (!g_autoSpawned && now > 2000) {
                if (invoke<bool>(N_HAS_MODEL_LOADED, g_pedHash)) {
                    SpawnSquadBlocking(player);
                    g_autoSpawned = true;
                } else {
                    invokeVoid(N_REQUEST_MODEL, g_pedHash);
                }
            }

            // Toggle menu: keyboard Y / F9 or controller Y
            bool toggleKey = keyPressed('Y') || keyPressed(VK_F9);
            bool togglePad = invoke<bool>(N_IS_CONTROL_JUST_PRESSED, 0, 45) ||
                             invoke<bool>(N_IS_CONTROL_JUST_PRESSED, 2, 328) ||
                             invoke<bool>(N_IS_CONTROL_JUST_PRESSED, 2, 329);
            if ((toggleKey || togglePad) && (now - g_lastToggleTime > 300)) {
                g_lastToggleTime = now;
                g_menuOpen = !g_menuOpen;
                if (g_menuOpen) g_menuIndex = 0;
            }

            // Menu navigation
            if (g_menuOpen) {
                bool up = keyPressed(VK_UP) || keyPressed('W') ||
                          invoke<bool>(N_IS_CONTROL_JUST_PRESSED, 2, 172) ||
                          invoke<bool>(N_IS_CONTROL_JUST_PRESSED, 0, 172);
                bool down = keyPressed(VK_DOWN) || keyPressed('S') ||
                            invoke<bool>(N_IS_CONTROL_JUST_PRESSED, 2, 173) ||
                            invoke<bool>(N_IS_CONTROL_JUST_PRESSED, 0, 173);
                bool select = keyPressed(VK_RETURN) || keyPressed('F') ||
                              invoke<bool>(N_IS_CONTROL_JUST_PRESSED, 2, 201) ||
                              invoke<bool>(N_IS_CONTROL_JUST_PRESSED, 0, 201) ||
                              invoke<bool>(N_IS_CONTROL_JUST_PRESSED, 0, 18);
                bool cancel = keyPressed(VK_BACK) || keyPressed('B') ||
                              invoke<bool>(N_IS_CONTROL_JUST_PRESSED, 2, 202) ||
                              invoke<bool>(N_IS_CONTROL_JUST_PRESSED, 0, 202);

                if (now - g_lastNavTime > 150) {
                    if (up) {
                        g_menuIndex = (g_menuIndex + 3) % 4;
                        g_lastNavTime = now;
                    } else if (down) {
                        g_menuIndex = (g_menuIndex + 1) % 4;
                        g_lastNavTime = now;
                    } else if (select) {
                        g_pendingAction = g_menuIndex + 1;
                        g_lastNavTime = now;
                    } else if (cancel) {
                        g_menuOpen = false;
                        g_lastNavTime = now;
                    }
                }
            }

            // Execute selected action
            if (g_pendingAction != 0) {
                int act = g_pendingAction;
                g_pendingAction = 0;

                if (act == 1) {
                    ClearGuards();
                    SpawnSquadBlocking(player);
                    g_autoSpawned = true;
                    g_menuOpen = false;
                } else if (act == 2) {
                    SpawnVehiclesBlocking(player);
                    g_menuOpen = false;
                } else if (act == 3) {
                    Vector3 ppos = invoke<Vector3>(N_GET_ENTITY_COORDS, player, true);
                    for (int i = 0; i < g_guardCount; ++i) {
                        int g = g_guards[i];
                        if (!invoke<bool>(N_DOES_ENTITY_EXIST, g)) continue;
                        invokeVoid(N_SET_ENTITY_COORDS, g,
                            ppos.x + GUARD_OFFSETS[i][0],
                            ppos.y + GUARD_OFFSETS[i][1],
                            ppos.z, false, false, false, true);
                        invokeVoid(N_TASK_FOLLOW_TO_OFFSET_OF_ENTITY, g, player, 0.0f, -2.0f, 0.0f, 1.0f, -1, 1.0f, true);
                    }
                    g_menuOpen = false;
                } else if (act == 4) {
                    g_menuOpen = false;
                }
            }

            MaintainGuards();
            HandleFollowAndVehicles(player, now);
        }

        DrawUI();
        invokeVoid(N_WAIT, 0);
    }
}

BOOL APIENTRY DllMain(HMODULE hInstance, DWORD reason, LPVOID lpReserved) {
    (void)lpReserved;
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
