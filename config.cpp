class CfgPatches
{
    class DayZTeamDeathmatch
    {
        requiredAddons[] = {"DZ_Scripts", "CrimsonZamboniDeathmatch"};
    };
};

class CfgMods
{
    class DayZTeamDeathmatch
    {
        type = "mod";
        defines[] = {"DAYZ_TEAM_DEATHMATCH"};

        class defs
        {
            class gameScriptModule
            {
                value = "";
                files[] = {"dayzteamdeathmatch/scripts/3_game"};
            };

            class worldScriptModule
            {
                value = "";
                files[] = {"dayzteamdeathmatch/scripts/4_world"};
            };

            class missionScriptModule
            {
                value = "";
                files[] = {"dayzteamdeathmatch/scripts/5_mission"};
            };
        };
    };
};

