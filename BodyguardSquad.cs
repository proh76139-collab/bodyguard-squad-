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
    private int lastSpawnTime = 0;
    private bool initialized = false;

    public BodyguardSquad()
    {
        Tick += OnTick;
        Interval = 0;
    }

    private bool IsModelReady(Model model)
    {
        if (!Function.Call<bool>(Hash.HAS_MODEL_LOADED, model.Hash))
        {
            Function.Call(Hash.REQUEST_MODEL, model.Hash);
            return false;
        }
        return true;
    }

    private void OnTick(object sender, EventArgs e)
    {
        try
        {
            if (Game.IsLoading) return;
            var player = Game.Player.Character;
            if (player == null || !player.Exists()) return;

            int now = Game.GameTime;

            if (!initialized)
            {
                Function.Call(Hash.SET_PED_AS_GROUP_LEADER, player.Handle);
                groupIndex = Function.Call<int>(Hash.GET_PED_GROUP_INDEX, player.Handle);
                if (groupIndex < 0) groupIndex = 0;
                initialized = true;
            }

            guards.RemoveAll(g => g == null || !g.Exists() || !g.IsAlive);

            if (guards.Count < GuardCount && now - lastSpawnTime > 200)
            {
                if (IsModelReady(guardModel))
                {
                    SpawnOneGuard(player);
                    lastSpawnTime = now;
                }
            }

            MaintainGuards(player);
            HandleFollowAndVehicles(player, now);
            EngageEnemies(player);
        }
        catch
        {
            // keep script thread alive on port hiccup
        }
    }

    private void SpawnOneGuard(Ped player)
    {
        int slot = guards.Count;
        double angle = slot * (Math.PI * 2.0 / GuardCount);
        Vector3 offset = new Vector3(
            (float)Math.Cos(angle) * FollowRadius,
            (float)Math.Sin(angle) * FollowRadius,
            0f);

        Vector3 pos = player.Position + offset;
        pos.Z = player.Position.Z;

        Ped ped = World.CreatePed(guardModel, pos, player.Heading);
        if (ped == null || !ped.Exists()) return;

        SetupGuard(ped);
        guards.Add(ped);
    }

    private void SetupGuard(Ped ped)
    {
        ped.IsInvincible = true;
        ped.MaxHealth = 200;
        ped.Health = 200;
        ped.Armor = 100;

        ped.Weapons.Give(guardWeapon, 9999, true, true);

        // iOS SHVDN build me Combat properties strongly-typed enums hain — native call se set
        Function.Call(Hash.SET_PED_COMBAT_ABILITY, ped.Handle, 2);
        Function.Call(Hash.SET_PED_COMBAT_MOVEMENT, ped.Handle, 2);
        Function.Call(Hash.SET_PED_COMBAT_RANGE, ped.Handle, 2);

        uint playerRel = (uint)Game.GenerateHash("PLAYER");
        Function.Call(Hash.SET_PED_RELATIONSHIP_GROUP_HASH, ped.Handle, playerRel);
        Function.Call(Hash.SET_PED_CAN_BE_TARGETTED_BY_PLAYER, ped.Handle, false);
        Function.Call(Hash.SET_CAN_ATTACK_FRIENDLY, ped.Handle, false, false);
        Function.Call(Hash.SET_PED_CAN_SWITCH_WEAPON, ped.Handle, false);
        Function.Call(Hash.SET_PED_DROPS_WEAPONS_WHEN_DEAD, ped.Handle, false);

        if (groupIndex >= 0)
        {
            Function.Call(Hash.SET_PED_AS_GROUP_MEMBER, ped.Handle, groupIndex);
            Function.Call(Hash.SET_PED_NEVER_LEAVES_GROUP, ped.Handle, true);
        }
    }

    private void MaintainGuards(Ped player)
    {
        foreach (var ped in guards)
        {
            if (ped == null || !ped.Exists() || !ped.IsAlive) continue;

            if (!ped.IsInvincible) ped.IsInvincible = true;
            if (ped.Health < 200) ped.Health = 200;
            if (ped.Armor < 100) ped.Armor = 100;

            if (groupIndex >= 0)
            {
                bool inGroup = Function.Call<bool>(Hash.IS_PED_GROUP_MEMBER, ped.Handle, groupIndex);
                if (!inGroup)
                    Function.Call(Hash.SET_PED_AS_GROUP_MEMBER, ped.Handle, groupIndex);
            }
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
        if (!IsModelReady(vehicleModel)) return;

        int idx = vehicles.Count;
        float distBehind = 9f + idx * 8f;
        Vector3 spawnPos = playerVeh.Position - playerVeh.ForwardVector * distBehind;
        spawnPos.Z = World.GetGroundHeight(spawnPos) + 0.5f;

        Vehicle v = World.CreateVehicle(vehicleModel, spawnPos, playerVeh.Heading);
        if (v == null || !v.Exists()) return;

        v.IsInvincible = true;
        v.PlaceOnGround();
        vehicles.Add(v);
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
        Ped[] nearby = World.GetNearbyPeds(player, EngageRadius);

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
