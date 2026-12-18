using GTA;
using GTA.Math;
using GTA.Native;
using System;
using System.Collections.Generic;

public class BodyguardSquad : Script
{
    private const int GuardCount = 8;
    private const float FollowRadius = 3.0f;
    private const float EngageRadius = 65.0f;

    private readonly List<int> guards = new List<int>();
    private readonly List<int> vehicles = new List<int>();

    private readonly uint guardModelHash;
    private readonly uint vehicleModelHash;
    private readonly uint weaponHash;
    private readonly uint playerRelHash;

    private int groupIndex = -1;
    private int lastTaskTime = 0;
    private int lastRespawnTime = 0;
    private int lastSpawnStep = 0;

    public BodyguardSquad()
    {
        guardModelHash  = Function.Call<uint>(Hash.GET_HASH_KEY, "s_m_y_marine_01");
        vehicleModelHash = Function.Call<uint>(Hash.GET_HASH_KEY, "granger");
        weaponHash      = Function.Call<uint>(Hash.GET_HASH_KEY, "WEAPON_SMG");
        playerRelHash   = Function.Call<uint>(Hash.GET_HASH_KEY, "PLAYER");

        Tick += OnTick;
        Interval = 0;
    }

    private void OnTick(object sender, EventArgs e)
    {
        if (Game.IsLoading) return;

        int now = Function.Call<int>(Hash.GET_GAME_TIMER);
        if (now < 5000) return; // load/cutscene settle hone do

        int player = Function.Call<int>(Hash.PLAYER_PED_ID);
        if (player == 0) return;
        if (!Function.Call<bool>(Hash.DOES_ENTITY_EXIST, player)) return;
        if (Function.Call<bool>(Hash.IS_PED_DEAD_OR_DYING, player, true)) return;

        if (groupIndex < 0)
        {
            Function.Call(Hash.SET_PED_AS_GROUP_LEADER, player);
            groupIndex = Function.Call<int>(Hash.GET_PED_GROUP_INDEX, player);
            if (groupIndex < 0) groupIndex = 0;
        }

        // Har 3 second dead guards clean + refill
        if (now - lastRespawnTime > 3000)
        {
            lastRespawnTime = now;
            guards.RemoveAll(h =>
                h == 0 ||
                !Function.Call<bool>(Hash.DOES_ENTITY_EXIST, h) ||
                Function.Call<bool>(Hash.IS_PED_DEAD_OR_DYING, h, true));
        }

        // Non-blocking staged spawn: 1 guard per 100ms
        if (guards.Count < GuardCount && now - lastSpawnStep > 100)
        {
            lastSpawnStep = now;
            TrySpawnOneGuard(player);
        }

        MaintainGuards();
        HandleFollowAndVehicles(player, now);
        EngageEnemies(player);
    }

    private void TrySpawnOneGuard(int player)
    {
        if (!Function.Call<bool>(Hash.HAS_MODEL_LOADED, guardModelHash))
        {
            Function.Call(Hash.REQUEST_MODEL, guardModelHash);
            return; // next tick check karega, Wait() nahi
        }

        Vector3 ppos = Function.Call<Vector3>(Hash.GET_ENTITY_COORDS, player, true);
        float phead = Function.Call<float>(Hash.GET_ENTITY_HEADING, player);

        int slot = guards.Count;
        double angle = slot * (Math.PI * 2.0 / GuardCount);
        float x = ppos.X + (float)Math.Cos(angle) * FollowRadius;
        float y = ppos.Y + (float)Math.Sin(angle) * FollowRadius;
        float z = ppos.Z;

        int ped = Function.Call<int>(Hash.CREATE_PED, 4, guardModelHash, x, y, z, phead, false, true);
        if (ped == 0 || !Function.Call<bool>(Hash.DOES_ENTITY_EXIST, ped)) return;

        SetupGuard(ped);
        guards.Add(ped);
    }

    private void SetupGuard(int ped)
    {
        Function.Call(Hash.SET_ENTITY_INVINCIBLE, ped, true);
        Function.Call(Hash.SET_PED_MAX_HEALTH, ped, 200);
        Function.Call(Hash.SET_ENTITY_HEALTH, ped, 200, 0);
        Function.Call(Hash.SET_PED_ARMOR, ped, 100);

        Function.Call(Hash.GIVE_WEAPON_TO_PED, ped, weaponHash, 9999, false, true);

        Function.Call(Hash.SET_PED_COMBAT_ABILITY, ped, 2);
        Function.Call(Hash.SET_PED_COMBAT_MOVEMENT, ped, 2);
        Function.Call(Hash.SET_PED_COMBAT_RANGE, ped, 2);

        Function.Call(Hash.SET_PED_RELATIONSHIP_GROUP_HASH, ped, playerRelHash);
        Function.Call(Hash.SET_PED_CAN_BE_TARGETTED_BY_PLAYER, ped, false);
        Function.Call(Hash.SET_CAN_ATTACK_FRIENDLY, ped, false, false);
        Function.Call(Hash.SET_PED_CAN_SWITCH_WEAPON, ped, false);
        Function.Call(Hash.SET_PED_DROPS_WEAPONS_WHEN_DEAD, ped, false);

        if (groupIndex >= 0)
        {
            Function.Call(Hash.SET_PED_AS_GROUP_MEMBER, ped, groupIndex);
            Function.Call(Hash.SET_PED_NEVER_LEAVES_GROUP, ped, true);
        }
    }

    private void MaintainGuards()
    {
        for (int i = guards.Count - 1; i >= 0; i--)
        {
            int ped = guards[i];
            if (ped == 0 || !Function.Call<bool>(Hash.DOES_ENTITY_EXIST, ped))
            {
                guards.RemoveAt(i);
                continue;
            }

            Function.Call(Hash.SET_ENTITY_INVINCIBLE, ped, true);

            if (groupIndex >= 0)
            {
                bool inGroup = Function.Call<bool>(Hash.IS_PED_GROUP_MEMBER, ped, groupIndex);
                if (!inGroup)
                    Function.Call(Hash.SET_PED_AS_GROUP_MEMBER, ped, groupIndex);
            }
        }
    }

    private void HandleFollowAndVehicles(int player, int now)
    {
        bool inVeh = Function.Call<bool>(Hash.IS_PED_IN_ANY_VEHICLE, player, false);

        if (inVeh)
        {
            int playerVeh = Function.Call<int>(Hash.GET_VEHICLE_PED_IS_IN, player, false);
            if (playerVeh == 0 || !Function.Call<bool>(Hash.DOES_ENTITY_EXIST, playerVeh)) return;

            EnsureVehicles(playerVeh, 2);
            SeatGuardsIntoVehicles();

            if (now - lastTaskTime > 600)
            {
                lastTaskTime = now;
                foreach (int v in vehicles)
                {
                    if (!Function.Call<bool>(Hash.DOES_ENTITY_EXIST, v)) continue;
                    int driver = Function.Call<int>(Hash.GET_PED_IN_VEHICLE_SEAT, v, -1);
                    if (driver == 0 || !Function.Call<bool>(Hash.DOES_ENTITY_EXIST, driver)) continue;

                    Function.Call(Hash.TASK_VEHICLE_FOLLOW,
                        driver, v, playerVeh, 40.0f, 786603, 6);
                }
            }
        }
        else
        {
            if (now - lastTaskTime > 600)
            {
                lastTaskTime = now;
                foreach (int ped in guards)
                {
                    if (!Function.Call<bool>(Hash.DOES_ENTITY_EXIST, ped)) continue;

                    if (Function.Call<bool>(Hash.IS_PED_IN_ANY_VEHICLE, ped, false))
                    {
                        int v = Function.Call<int>(Hash.GET_VEHICLE_PED_IS_IN, ped, false);
                        if (v != 0) Function.Call(Hash.TASK_LEAVE_VEHICLE, ped, v, 0);
                        continue;
                    }

                    bool inCombat = Function.Call<bool>(Hash.IS_PED_IN_COMBAT, ped, 0);
                    if (!inCombat)
                    {
                        Function.Call(Hash.TASK_FOLLOW_TO_OFFSET_OF_ENTITY,
                            ped, player, 0.0f, -2.0f, 0.0f, 1.0f, -1, 1.0f, true);
                    }
                }
            }
        }
    }

    private void EnsureVehicles(int playerVeh, int needed)
    {
        vehicles.RemoveAll(v =>
            v == 0 ||
            !Function.Call<bool>(Hash.DOES_ENTITY_EXIST, v) ||
            Function.Call<int>(Hash.GET_ENTITY_HEALTH, v) <= 0);

        if (vehicles.Count >= needed) return;

        if (!Function.Call<bool>(Hash.HAS_MODEL_LOADED, vehicleModelHash))
        {
            Function.Call(Hash.REQUEST_MODEL, vehicleModelHash);
            return; // non-blocking
        }

        Vector3 basePos = Function.Call<Vector3>(Hash.GET_ENTITY_COORDS, playerVeh, true);
        float heading = Function.Call<float>(Hash.GET_ENTITY_HEADING, playerVeh);
        Vector3 fwd = Function.Call<Vector3>(Hash.GET_ENTITY_FORWARD_VECTOR, playerVeh);

        int idx = vehicles.Count;
        float backDist = 9.0f + idx * 8.0f;

        float x = basePos.X - fwd.X * backDist;
        float y = basePos.Y - fwd.Y * backDist;
        float z = basePos.Z;

        int vhandle = Function.Call<int>(Hash.CREATE_VEHICLE,
            vehicleModelHash, x, y, z, heading, false, true);

        if (vhandle == 0 || !Function.Call<bool>(Hash.DOES_ENTITY_EXIST, vhandle)) return;

        Function.Call(Hash.SET_ENTITY_INVINCIBLE, vhandle, true);
        Function.Call(Hash.SET_VEHICLE_ON_GROUND_PROPERLY, vhandle, 5.0f);
        vehicles.Add(vhandle);
    }

    private void SeatGuardsIntoVehicles()
    {
        int[] seats = new int[] { -1, 0, 1, 2 };
        int guardIdx = 0;

        foreach (int v in vehicles)
        {
            if (!Function.Call<bool>(Hash.DOES_ENTITY_EXIST, v)) continue;

            foreach (int seat in seats)
            {
                if (guardIdx >= guards.Count) return;

                int occupant = Function.Call<int>(Hash.GET_PED_IN_VEHICLE_SEAT, v, seat);
                if (occupant != 0 && Function.Call<bool>(Hash.DOES_ENTITY_EXIST, occupant))
                    continue;

                int g = guards[guardIdx++];
                if (!Function.Call<bool>(Hash.DOES_ENTITY_EXIST, g)) continue;
                if (Function.Call<bool>(Hash.IS_PED_IN_ANY_VEHICLE, g, false)) continue;

                Function.Call(Hash.SET_PED_INTO_VEHICLE, g, v, seat);
            }
        }
    }

    private void EngageEnemies(int player)
    {
        Vector3 ppos = Function.Call<Vector3>(Hash.GET_ENTITY_COORDS, player, true);
        Ped[] nearby = World.GetNearbyPeds(ppos, EngageRadius);

        foreach (Ped p in nearby)
        {
            if (p == null || !p.Exists() || !p.IsAlive) continue;
            int ped = p.Handle;
            if (ped == player) continue;

            bool isGuard = false;
            foreach (int g in guards)
                if (g == ped) { isGuard = true; break; }
            if (isGuard) continue;

            bool hostile = Function.Call<bool>(Hash.IS_PED_IN_COMBAT, ped, player);

            if (!hostile)
            {
                foreach (int g in guards)
                {
                    if (g != 0 &&
                        Function.Call<bool>(Hash.DOES_ENTITY_EXIST, g) &&
                        Function.Call<bool>(Hash.IS_PED_IN_COMBAT, ped, g))
                    {
                        hostile = true;
                        break;
                    }
                }
            }

            if (!hostile) continue;

            foreach (int g in guards)
            {
                if (g == 0 || !Function.Call<bool>(Hash.DOES_ENTITY_EXIST, g)) continue;
                if (Function.Call<bool>(Hash.IS_PED_DEAD_OR_DYING, g, true)) continue;
                if (Function.Call<bool>(Hash.IS_PED_IN_COMBAT, g, ped)) continue;

                Function.Call(Hash.TASK_COMBAT_PED, g, ped, 0, 16);
            }
        }
    }
}
