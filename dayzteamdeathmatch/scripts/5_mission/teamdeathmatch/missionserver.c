modded class MissionServer
{
    override PlayerBase CreateCharacter(
        PlayerIdentity identity,
        vector pos,
        ParamsReadContext ctx,
        string characterName)
    {
        vector fallback = m_deathmatch.GetRandomPlayerSpawnPosition();
        pos = TDMManager.Instance().GetSpawnPosition(identity, fallback);

        m_player = PlayerBase.Cast(g_Game.CreateObject(characterName, pos));

        g_Game.SelectPlayer(identity, m_player);

        return m_player;
    }
}

