class TDMManager
{
    private static ref TDMManager s_instance;

    private ref TDMSettings m_settings = new TDMSettings();
    private ref TDMScoreboard m_scoreboard = new TDMScoreboard();
    private ref map<string, TDMTeam> m_playerTeams = new map<string, TDMTeam>();
    private DMArena m_currentArena;

    void TDMManager()
    {
        m_settings.Load();
    }

    static TDMManager Instance()
    {
        if (!s_instance)
        {
            s_instance = new TDMManager();
        }

        return s_instance;
    }

    bool IsEnabled()
    {
        return m_settings.enabled;
    }

    bool PreventFriendlyFire()
    {
        return m_settings.preventFriendlyFire;
    }

    void OnRoundStart(DMArena arena)
    {
        m_currentArena = arena;
        m_scoreboard.Reset();

        if (m_settings.enabled && arena)
        {
            DMChat.Announce(string.Format(
                "Team Deathmatch started: %1 vs %2",
                m_settings.redName, m_settings.blueName));
        }
    }

    void OnRoundEnd(DMArena arena)
    {
        if (!m_settings.enabled) return;

        DMChat.Announce(this.GetScoreText());

        int redKills = m_scoreboard.GetKills(TDMTeam.RED);
        int blueKills = m_scoreboard.GetKills(TDMTeam.BLUE);

        if (redKills > blueKills)
        {
            DMChat.Announce(string.Format("%1 team wins!", m_settings.redName));
        }
        else if (blueKills > redKills)
        {
            DMChat.Announce(string.Format("%1 team wins!", m_settings.blueName));
        }
        else
        {
            DMChat.Announce("Team Deathmatch ended in a draw");
        }

        m_currentArena = null;
    }

    TDMTeam GetTeam(PlayerIdentity identity)
    {
        if (!identity) return TDMTeam.NONE;

        TDMTeam team;
        if (m_playerTeams.Find(identity.GetId(), team))
        {
            return team;
        }

        return AssignTeam(identity);
    }

    TDMTeam GetTeamByPlayer(Man player)
    {
        if (!player) return TDMTeam.NONE;
        return GetTeam(player.GetIdentity());
    }

    TDMTeam AssignTeam(PlayerIdentity identity)
    {
        if (!identity) return TDMTeam.NONE;

        TDMTeam team = PickBalancedTeam();
        m_playerTeams.Set(identity.GetId(), team);

        DMChat.Announce(string.Format(
            "%1 joined %2 team",
            identity.GetName(), GetTeamName(team)));

        return team;
    }

    private TDMTeam PickBalancedTeam()
    {
        int red = 0;
        int blue = 0;

        for (int i = 0; i < m_playerTeams.Count(); i++)
        {
            TDMTeam team = m_playerTeams.GetElement(i);
            if (team == TDMTeam.RED) red++;
            if (team == TDMTeam.BLUE) blue++;
        }

        if (red <= blue) return TDMTeam.RED;
        return TDMTeam.BLUE;
    }

    string GetTeamName(TDMTeam team)
    {
        if (team == TDMTeam.RED) return m_settings.redName;
        if (team == TDMTeam.BLUE) return m_settings.blueName;
        return "No team";
    }

    void EquipTeamMarker(PlayerBase player)
    {
        if (!m_settings.enabled || !player || !player.GetIdentity()) return;

        HumanInventory inventory = player.GetHumanInventory();
        if (!inventory) return;

        TDMTeam team = GetTeam(player.GetIdentity());
        string marker;

        if (team == TDMTeam.RED) marker = m_settings.redArmband;
        if (team == TDMTeam.BLUE) marker = m_settings.blueArmband;

        if (marker != "")
        {
            inventory.CreateAttachment(marker);
        }
    }

    vector GetSpawnPosition(PlayerIdentity identity, vector fallback)
    {
        if (!m_settings.enabled || !m_currentArena || !identity)
        {
            return fallback;
        }

        TDMTeamSpawnConfig config = m_settings.GetSpawnConfig(m_currentArena.GetName());
        if (!config)
        {
            return fallback;
        }

        TDMTeam team = GetTeam(identity);
        TDMTeamSpawnPointArray spawns;

        if (team == TDMTeam.RED) spawns = config.red;
        if (team == TDMTeam.BLUE) spawns = config.blue;

        if (!spawns || spawns.Count() == 0)
        {
            return fallback;
        }

        return DMUtils.VectorFromArray(spawns.GetRandomElement());
    }

    bool AreFriendly(PlayerIdentity a, PlayerIdentity b)
    {
        if (!a || !b) return false;
        if (a.GetId() == b.GetId()) return false;

        TDMTeam teamA = GetTeam(a);
        TDMTeam teamB = GetTeam(b);

        return teamA != TDMTeam.NONE && teamA == teamB;
    }

    void RecordKill(PlayerIdentity killer, PlayerIdentity victim)
    {
        if (!m_settings.enabled || !killer || !victim) return;
        if (killer.GetId() == victim.GetId()) return;

        TDMTeam killerTeam = GetTeam(killer);
        TDMTeam victimTeam = GetTeam(victim);

        if (victimTeam != TDMTeam.NONE)
        {
            m_scoreboard.AddDeath(victimTeam);
        }

        if (killerTeam == TDMTeam.NONE)
        {
            return;
        }

        if (killerTeam == victimTeam)
        {
            m_scoreboard.AddTeamKill(killerTeam);
            DMChat.Announce(string.Format(
                "%1 team kill by %2",
                GetTeamName(killerTeam), killer.GetName()));
        }
        else
        {
            m_scoreboard.AddKill(killerTeam);
        }

        if (m_settings.announceScoreOnKill)
        {
            DMChat.Announce(this.GetScoreText());
        }
    }

    string GetScoreText()
    {
        return string.Format(
            "%1 %2 - %3 %4",
            m_settings.redName,
            m_scoreboard.GetKills(TDMTeam.RED),
            m_scoreboard.GetKills(TDMTeam.BLUE),
            m_settings.blueName);
    }

    string GetPersonalTeamText(PlayerIdentity identity)
    {
        return string.Format("You are on %1 team", GetTeamName(GetTeam(identity)));
    }
}

