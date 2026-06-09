typedef array<ref TFloatArray> TDMTeamSpawnPointArray;

class TDMTeamSpawnConfig
{
    string arena;
    ref TDMTeamSpawnPointArray red = new TDMTeamSpawnPointArray();
    ref TDMTeamSpawnPointArray blue = new TDMTeamSpawnPointArray();
}

class TDMSettings
{
    private static ref TDMSettings s_settings;

    bool enabled = true;
    bool preventFriendlyFire = false;
    bool announceScoreOnKill = true;
    string redName = "Red";
    string blueName = "Blue";
    string redArmband = "Armband_Red";
    string blueArmband = "Armband_Blue";
    ref array<ref TDMTeamSpawnConfig> teamSpawns = new array<ref TDMTeamSpawnConfig>();

    void TDMSettings()
    {
        s_settings = this;
    }

    static TDMSettings Instance()
    {
        return s_settings;
    }

    void Load()
    {
        if (FileExist(TDMFilenames.SETTINGS_JSON))
        {
            DMJSONLoader<ref TDMSettings>.LoadFile(TDMFilenames.SETTINGS_JSON, this);
        }
        else
        {
            this.Generate();
        }

        if (redName == "") redName = "Red";
        if (blueName == "") blueName = "Blue";
        if (redArmband == "") redArmband = "Armband_Red";
        if (blueArmband == "") blueArmband = "Armband_Blue";

        PrintFormat("Team Deathmatch enabled: %1", enabled.ToString());
        PrintFormat("Team Deathmatch friendly fire prevention: %1", preventFriendlyFire.ToString());
        PrintFormat("Team Deathmatch configured team-spawn arenas: %1", teamSpawns.Count());
    }

    void Generate()
    {
        MakeDirectory(TDMFilenames.DIRECTORY);

        FileHandle fh = OpenFile(TDMFilenames.SETTINGS_JSON, FileMode.WRITE);
        FPrintln(fh, "{");
        FPrintln(fh, "  \"enabled\": true,");
        FPrintln(fh, "  \"preventFriendlyFire\": false,");
        FPrintln(fh, "  \"announceScoreOnKill\": true,");
        FPrintln(fh, "  \"redName\": \"Red\",");
        FPrintln(fh, "  \"blueName\": \"Blue\",");
        FPrintln(fh, "  \"redArmband\": \"Armband_Red\",");
        FPrintln(fh, "  \"blueArmband\": \"Armband_Blue\",");
        FPrintln(fh, "  \"teamSpawns\": []");
        FPrintln(fh, "}");
        CloseFile(fh);
    }

    TDMTeamSpawnConfig GetSpawnConfig(string arenaName)
    {
        foreach (TDMTeamSpawnConfig config : teamSpawns)
        {
            if (config.arena == arenaName)
            {
                return config;
            }
        }

        return null;
    }
}

