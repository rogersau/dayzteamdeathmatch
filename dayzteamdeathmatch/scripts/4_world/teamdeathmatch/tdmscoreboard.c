class TDMTeamScore
{
    int kills;
    int deaths;
    int teamKills;

    void Reset()
    {
        kills = 0;
        deaths = 0;
        teamKills = 0;
    }
}

class TDMScoreboard
{
    private ref TDMTeamScore m_red = new TDMTeamScore();
    private ref TDMTeamScore m_blue = new TDMTeamScore();

    void Reset()
    {
        m_red.Reset();
        m_blue.Reset();
    }

    private TDMTeamScore GetScore(TDMTeam team)
    {
        if (team == TDMTeam.RED) return m_red;
        if (team == TDMTeam.BLUE) return m_blue;
        return null;
    }

    void AddKill(TDMTeam team)
    {
        TDMTeamScore score = GetScore(team);
        if (score) score.kills++;
    }

    void AddDeath(TDMTeam team)
    {
        TDMTeamScore score = GetScore(team);
        if (score) score.deaths++;
    }

    void AddTeamKill(TDMTeam team)
    {
        TDMTeamScore score = GetScore(team);
        if (score) score.teamKills++;
    }

    int GetKills(TDMTeam team)
    {
        TDMTeamScore score = GetScore(team);
        if (score) return score.kills;
        return 0;
    }

    int GetDeaths(TDMTeam team)
    {
        TDMTeamScore score = GetScore(team);
        if (score) return score.deaths;
        return 0;
    }

    int GetTeamKills(TDMTeam team)
    {
        TDMTeamScore score = GetScore(team);
        if (score) return score.teamKills;
        return 0;
    }
}

