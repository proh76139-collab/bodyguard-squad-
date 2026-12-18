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

    private readonly List<Ped> guards = new List<Ped>();
    private readonly List<Vehicle> vehicles = new List<Vehicle>();

    private readonly Model guardModel = PedHash.Marine01SMY;
    private readonly Model vehicleModel = VehicleHash.Granger;
    private readonly WeaponHash guardWeapon = WeaponHash.SMG;

    private int groupIndex = -1;
    private int lastTaskTime = 0;
    private int lastRespawnTime = 0;
    private bool initialized = false;

    public BodyguardSquad()
    {
        Tick += OnTick;
        Interval = 0;
    }

    private void OnTick(object sender, EventArgs e)
    {
        var player = Game.Player.Character;
        if (player == null || !player.Exists() || Game.IsLoading)
            return;

        if (!initialized)
        {
            InitGroup(player);
            SpawnMissingGuards(player);
            initialized = true;
            return;
        }

        int now = Game.GameTime;

        if (now - lastRespawnTime > 3000)
        {
            lastRespawnTime = now;
            SpawnMissingGuards(player);
        }

        MaintainGuards(player);
        HandleFollowAndVehicles(player, now);
        EngageEnemies(player);
    }

    private void InitGroup(Ped player)
    {
        Function.Call(Hash.SET_PED_AS_GROUP_LEADER, player.Handle);
        groupIndex = Function.Call<int>(Hash.GET_PED_GROUP_INDEX, player.Handle);
        if (groupIndex < 0) groupIndex = 0;
    }

    private void SpawnMissingGuards(Ped player)
    {
        guards.RemoveAll(g => g == null || !g.Exists() || !g.IsAlive);

        int need = GuardCount - guards.Count;
        if (need <= 0) return;

        if (!Function.Call<bool>(Hash.HAS_MODEL_LOADED, guardModel.Hash))
            guardModel.Request(500);

        int existing = guards.Count;
        for (int i = 0; i < need; i++)
        {
            int slot = existing + i;
            float angle = (float)(slot * Math.PI * 2.0 / GuardCount);
            Vector3 offset = new Vector3(
                (float)Math.Cos(angle) * FollowRadius,
                (float)Math.Sin(angle) * FollowRadius,
                0f);

            Ped ped = World.CreatePed(guardModel, player.Position + offset, player.Heading);
            if (ped == null || !ped.Exists()) continue;

            SetupGuard(ped);
            guards.Add(ped);
        }
    }

    private void SetupGuard(Ped ped)
    {
        ped.IsInvincible = true;
        ped.MaxHealth = 200;
        ped.Health = 200;
        ped.Armor = 100;

        ped.Weapons.Give(guardWeapon, 9999, true, true);

        Function.Call(Hash.SET_PED_COMBAT_ABILITY, ped.Handle, 2);
        Function.Call(Hash.SET_PED_COMBAT_MOVEMENT, ped.Handle, 2);
        Function.Call(Hash.SET_PED_COMBAT_RANGE, ped.Handle, 2);

        uint playerRel = (uint)Game.GenerateHash("PLAYER");
        Function.Call(Hash.SET_PED_RELATIONSHIP_GROUP_HASH, ped.Handle, playerRel);
        Function.Call(Hash.SET_PED_CAN_BE_TARGETTED_BY_PLAYER, ped.Handle, false);
        Function.Call(Hash.SET_CAN_ATTACK_FRIENDLY, ped.Handle, false, false);
        Function.Call(Hash.SET_PED_CAN_SWITCH_WEAPON, ped.Handle, false);
        Function.Call(Hash.SET_PED_DROPS_WEAPONS_WHEN_DEAD, ped.Handle, false);
        Function.Call(Hash.SET_PED_AS_GROUP_MEMBER, ped.Handle, groupIndex);
        Function.Call(Hash.SET_PED_NEVER_LEAVES_GROUP, ped.Handle, true);
    }

    private void MaintainGuards(Ped player)
    {
        foreach (var ped in guards)
        {
            if (ped == null || !ped.Exists() || !ped.IsAlive) continue;

            if (!ped.IsInvincible) ped.IsInvincible = true;
            if (ped.Health < 200) ped.Health = 200;
            if (ped.Armor < 100) ped.Armor = 100;

            bool inGroup = Function.Call<bool>(Hash.IS_PED_GROUP_MEMBER, ped.Handle, groupIndex);
            if (!inGroup)
                Function.Call(Hash.SET_PED_AS_GROUP_MEMBER, ped.Handle, groupIndex);
        }
    }

    private void HandleFollowAndVehicles(Ped player, int now)
    {
        bool inVehicle = player.IsInVehicle();

        if (inVehicle)
        {
            Vehicle playerVeh = player.CurrentVehicle;
            if (playerVeh == null || !playerVeh.Exists()) return;

            EnsureVehicles(playerVeh, 2);
            SeatGuardsIntoVehicles();

            if (now - lastTaskTime > 600)
            {
                lastTaskTime = now;
                foreach (var v in vehicles)
                {
                    if (v == null || !v.Exists() || !v.IsAlive) continue;
                    Ped driver = v.Driver;
                    if (driver == null || !driver.Exists()) continue;

                    Function.Call(Hash.TASK_VEHICLE_FOLLOW,
                        driver.Handle, v.Handle, playerVeh.Handle, 40f, 786603, 6);
                }
            }
        }
        else
        {
            if (now - lastTaskTime > 600)
            {
                lastTaskTime = now;

                foreach (var ped in guards)
                {
                    if (ped == null || !ped.Exists() || !ped.IsAlive) continue;

                    if (ped.IsInVehicle())
                    {
                        ped.Task.LeaveVehicle();
                        continue;
                    }

                    bool inCombat = Function.Call<bool>(Hash.IS_PED_IN_COMBAT, ped.Handle, 0);
                    if (!inCombat)
                    {
                        Function.Call(Hash.TASK_FOLLOW_TO_OFFSET_OF_ENTITY,
                            ped.Handle, player.Handle, 0f, -2f, 0f, 1.0f, -1, 1.0f, true);
                    }
                }
            }
        }
    }

    private void EnsureVehicles(Vehicle playerVeh, int needed)
    {
        vehicles.RemoveAll(v => v == null || !v.Exists() || !v.IsAlive);
        if (vehicles.Count >= needed) return;

        if (!Function.Call<bool>(Hash.HAS_MODEL_LOADED, vehicleModel.Hash))
            vehicleModel.Request(500);

        Vector3 basePos = playerVeh.Position;
        Vector3 back = -playerVeh.ForwardVector;

        while (vehicles.Count < needed)
        {
            int idx = vehicles.Count;
            float distBehind = 9f + idx * 8f;

            Vector3 spawnPos = basePos + back * distBehind;
            spawnPos.Z = World.GetGroundHeight(spawnPos) + 0.2f;

            Vehicle v = World.CreateVehicle(vehicleModel, spawnPos, playerVeh.Heading);
            if (v == null || !v.Exists()) break;

            v.IsInvincible = true;
            v.PlaceOnGround();
            vehicles.Add(v);
        }
    }

    private void SeatGuardsIntoVehicles()
    {
        VehicleSeat[] seats = new VehicleSeat[]
        {
            VehicleSeat.Driver,
            VehicleSeat.Passenger,
            VehicleSeat.LeftRear,
            VehicleSeat.RightRear
        };

        int guardIdx = 0;
        foreach (var v in vehicles)
        {
            if (v == null || !v.Exists()) continue;

            foreach (var seat in seats)
            {
                if (guardIdx >= guards.Count) return;
                if (!v.IsSeatFree(seat)) continue;

                Ped g = guards[guardIdx++];
                if (g == null || !g.Exists() || !g.IsAlive) continue;

                if (!g.IsInVehicle(v))
                    g.SetIntoVehicle(v, seat);
            }
        }
    }

    private void EngageEnemies(Ped player)
    {
        Ped[] nearby = World.GetNearbyPeds(player.Position, EngageRadius);

        foreach (var ped in nearby)
        {
            if (ped == null || !ped.Exists() || !ped.IsAlive) continue;
            if (ped == player) continue;
            if (guards.Contains(ped)) continue;

            bool hostile = Function.Call<bool>(Hash.IS_PED_IN_COMBAT, ped.Handle, player.Handle);

            if (!hostile)
            {
                foreach (var g in guards)
                {
                    if (g != null && g.Exists() &&
                        Function.Call<bool>(Hash.IS_PED_IN_COMBAT, ped.Handle, g.Handle))
                    {
                        hostile = true;
                        break;
                    }
                }
            }

            if (!hostile) continue;

            foreach (var g in guards)
            {
                if (g == null || !g.Exists() || !g.IsAlive) continue;
                if (Function.Call<bool>(Hash.IS_PED_IN_COMBAT, g.Handle, ped.Handle)) continue;

                Function.Call(Hash.TASK_COMBAT_PED, g.Handle, ped.Handle, 0, 16);
            }
        }
    }
}
