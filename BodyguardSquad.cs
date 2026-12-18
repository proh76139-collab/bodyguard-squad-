using GTA;
using GTA.Math;
using GTA.Native;
using System;
using System.Collections.Generic;
using System.IO;

public class BodyguardSquad : Script
{
    private const int GuardCount = 8;
    private const float FollowRadius = 3.0f;
    private const float EngageRadius = 65.0f;

    private readonly List<int> guards = new List<int>();
    private readonly List<int> vehicles = new List<int>();

    private int pedHash = 0;
    private int vehicleHash = 0;
    private int weaponHash = 0;
    private int playerRelHash = 0;

    private int groupIndex = -1;
    private int lastTaskTime = 0;
    private int lastSpawnTime = 0;
    private bool hashesReady = false;
    private bool startLogged = false;
    private bool modelRequestLogged = false;
    private bool nearbyErrorLogged = false;

    private static readonly string LogPath = Path.Combine(
        Environment.GetFolderPath(Environment.SpecialFolder.MyDocuments),
        "BodyguardDebug.log");

    public BodyguardSquad()
    {
        Log("constructor");
        Tick += OnTick;
        Interval = 0;
    }

    private static void Log(string msg)
    {
        try
        {
            File.AppendAllText(LogPath, DateTime.Now.ToString("HH:mm:ss") + " " + msg + Environment.NewLine);
        }
        catch { }
    }

    private bool EnsureModelLoaded(int hash)
    {
        if (Function.Call<bool>(Hash.HAS_MODEL_LOADED, (uint)hash))
            return true;
        Function.Call(Hash.REQUEST_MODEL, (uint)hash);
        return false;
    }

    private void OnTick(object sender, EventArgs e)
    {
        try
        {
            if (!startLogged)
            {
                startLogged = true;
                Log("tick started timer=" + Function.Call<int>(Hash.GET_GAME_TIMER));
            }

            int player = Function.Call<int>(Hash.PLAYER_PED_ID);
            if (player == 0) return;
            if (!Function.Call<bool>(Hash.DOES_ENTITY_EXIST, player)) return;
            if (Function.Call<bool>(Hash.IS_PED_DEAD_OR_DYING, player, true)) return;

            int now = Function.Call<int>(Hash.GET_GAME_TIMER);

            if (!hashesReady)
            {
                pedHash = Function.Call<int>(Hash.GET_HASH_KEY, "s_m_y_marine_01");
                vehicleHash = Function.Call<int>(Hash.GET_HASH_KEY, "granger");
                weaponHash = Function.Call<int>(Hash.GET_HASH_KEY, "WEAPON_SMG");
                playerRelHash = Function.Call<int>(Hash.GET_HASH_KEY, "PLAYER");
                hashesReady = true;
                Log("hashes ped=" + pedHash + " veh=" + vehicleHash + " wpn=" + weaponHash + " rel=" + playerRelHash);
            }

            if (groupIndex < 0)
            {
                Function.Call(Hash.SET_PED_AS_GROUP_LEADER, player);
                groupIndex = Function.Call<int>(Hash.GET_PED_GROUP_INDEX, player);
                if (groupIndex < 0) groupIndex = 0;
                Log("groupIndex=" + groupIndex);
            }

            for (int i = guards.Count - 1; i >= 0; i--)
            {
                int g = guards[i];
                if (g == 0 || !Function.Call<bool>(Hash.DOES_ENTITY_EXIST, g) ||
                    Function.Call<bool>(Hash.IS_PED_DEAD_OR_DYING, g, true))
                {
                    guards.RemoveAt(i);
                }
            }

            if (guards.Count < GuardCount && now - lastSpawnTime > 250)
            {
                if (EnsureModelLoaded(pedHash))
                {
                    SpawnOneGuard(player);
                    lastSpawnTime = now;
                }
                else if (!modelRequestLogged)
                {
                    modelRequestLogged = true;
                    Log("ped model requested waiting");
                }
            }

            MaintainGuards(player);
            HandleFollowAndVehicles(player, now);
            TryEngageEnemies(player);
        }
        catch (Exception ex)
        {
            Log("EX " + ex.GetType().Name + ": " + ex.Message);
        }
    }

    private void SpawnOneGuard(int player)
    {
        Ped p = new Ped(player);
        Vector3 ppos = p.Position;
        float phead = p.Heading;

        int slot = guards.Count;
        double angle = slot * (Math.PI * 2.0 / GuardCount);
        float x = ppos.X + (float)Math.Cos(angle) * FollowRadius;
        float y = ppos.Y + (float)Math.Sin(angle) * FollowRadius;
        float z = ppos.Z;

        int pedHandle = Function.Call<int>(Hash.CREATE_PED, 4, (uint)pedHash, x, y, z, phead, false, true);
        if (pedHandle == 0 || !Function.Call<bool>(Hash.DOES_ENTITY_EXIST, pedHandle))
        {
            Log("CREATE_PED returned " + pedHandle);
            return;
        }

        SetupGuard(pedHandle);
        guards.Add(pedHandle);
        Log("spawned guard #" + guards.Count + " handle=" + pedHandle);
    }

    private void SetupGuard(int ped)
    {
        Function.Call(Hash.SET_ENTITY_INVINCIBLE, ped, true);
        Function.Call(Hash.SET_PED_MAX_HEALTH, ped, 200);
        Function.Call(Hash.SET_ENTITY_HEALTH, ped, 200, 0);
        Function.Call(Hash.SET_PED_ARMOR, ped, 100);

        Function.Call(Hash.GIVE_WEAPON_TO_PED, ped, (uint)weaponHash, 9999, false, true);

        Function.Call(Hash.SET_PED_COMBAT_ABILITY, ped, 2);
        Function.Call(Hash.SET_PED_COMBAT_MOVEMENT, ped, 2);
        Function.Call(Hash.SET_PED_COMBAT_RANGE, ped, 2);

        Function.Call(Hash.SET_PED_RELATIONSHIP_GROUP_HASH, ped, (uint)playerRelHash);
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

    private void MaintainGuards(int player)
    {
        foreach (int ped in guards)
        {
            if (!Function.Call<bool>(Hash.DOES_ENTITY_EXIST, ped)) continue;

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

                    Function.Call(Hash.TASK_VEHICLE_FOLLOW, driver, v, playerVeh, 40.0f, 786603, 6);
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

                    if (!Function.Call<bool>(Hash.IS_PED_IN_COMBAT, ped, 0))
                    {
                        Function.Call(Hash.TASK_FOLLOW_TO_OFFSET_OF_ENTITY, ped, player, 0.0f, -2.0f, 0.0f, 1.0f, -1, 1.0f, true);
                    }
                }
            }
        }
    }

    private void EnsureVehicles(int playerVeh, int needed)
    {
        for (int i = vehicles.Count - 1; i >= 0; i--)
        {
            int v = vehicles[i];
            if (v == 0 || !Function.Call<bool>(Hash.DOES_ENTITY_EXIST, v) ||
                Function.Call<int>(Hash.GET_ENTITY_HEALTH, v) <= 0)
            {
                vehicles.RemoveAt(i);
            }
        }

        if (vehicles.Count >= needed) return;
        if (!EnsureModelLoaded(vehicleHash)) return;

        Vehicle pv = new Vehicle(playerVeh);
        Vector3 basePos = pv.Position;
        float heading = pv.Heading;
        Vector3 fwd = pv.ForwardVector;

        int idx = vehicles.Count;
        float backDist = 9.0f + idx * 8.0f;

        float x = basePos.X - fwd.X * backDist;
        float y = basePos.Y - fwd.Y * backDist;
        float z = basePos.Z;

        int vhandle = Function.Call<int>(Hash.CREATE_VEHICLE, (uint)vehicleHash, x, y, z, heading, false, true);
        if (vhandle == 0 || !Function.Call<bool>(Hash.DOES_ENTITY_EXIST, vhandle)) return;

        Function.Call(Hash.SET_ENTITY_INVINCIBLE, vhandle, true);
        Function.Call(Hash.SET_VEHICLE_ON_GROUND_PROPERLY, vhandle, 5.0f);
        vehicles.Add(vhandle);
        Log("spawned vehicle handle=" + vhandle);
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

    private void TryEngageEnemies(int player)
    {
        try
        {
            Ped p = new Ped(player);
            Ped[] nearby = World.GetNearbyPeds(p.Position, EngageRadius);

            foreach (Ped np in nearby)
            {
                if (np == null) continue;
                int ped = np.Handle;
                if (ped == 0 || ped == player) continue;
                if (!Function.Call<bool>(Hash.DOES_ENTITY_EXIST, ped)) continue;
                if (Function.Call<bool>(Hash.IS_PED_DEAD_OR_DYING, ped, true)) continue;
                if (guards.Contains(ped)) continue;

                bool hostile = Function.Call<bool>(Hash.IS_PED_IN_COMBAT, ped, player);

                if (!hostile)
                {
                    foreach (int g in guards)
                    {
                        if (Function.Call<bool>(Hash.DOES_ENTITY_EXIST, g) &&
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
                    if (!Function.Call<bool>(Hash.DOES_ENTITY_EXIST, g)) continue;
                    if (Function.Call<bool>(Hash.IS_PED_DEAD_OR_DYING, g, true)) continue;
                    if (Function.Call<bool>(Hash.IS_PED_IN_COMBAT, g, ped)) continue;

                    Function.Call(Hash.TASK_COMBAT_PED, g, ped, 0, 16);
                }
            }
        }
        catch (Exception ex)
        {
            if (!nearbyErrorLogged)
            {
                nearbyErrorLogged = true;
                Log("nearby EX " + ex.GetType().Name + ": " + ex.Message);
            }
        }
    }
}
