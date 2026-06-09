modded class Deathmatch
{
    override void StartingEquipSetup(PlayerBase player)
    {
        super.StartingEquipSetup(player);

        TDMManager.Instance().EquipTeamMarker(player);
    }

    override void InvokeOnConnect(PlayerBase player, PlayerIdentity identity)
    {
        TDMManager.Instance().GetTeam(identity);

        super.InvokeOnConnect(player, identity);

        DMChat.MessagePlayerDelayed(player, TDMManager.Instance().GetPersonalTeamText(identity), 5);
    }

    override void OnPlayerDeath(Man player)
    {
        PlayerIdentity victim = player.GetIdentity();
        PlayerIdentity killer = TDMFindKiller(player);

        super.OnPlayerDeath(player);

        TDMManager.Instance().RecordKill(killer, victim);
    }

    override void OnEvent(EventType eventTypeId, Param params)
    {
        if (eventTypeId != ChatMessageEventTypeID)
        {
            super.OnEvent(eventTypeId, params);
            return;
        }

        ChatMessageEventParams chatParams = ChatMessageEventParams.Cast(params);
        if (!chatParams || chatParams.param1 != 0)
        {
            super.OnEvent(eventTypeId, params);
            return;
        }

        if (TDMHandleChat(chatParams.param2, chatParams.param3))
        {
            return;
        }

        super.OnEvent(eventTypeId, params);
    }

    private bool TDMHandleChat(string playerName, string message)
    {
        DeathmatchSettings dmSettings = DeathmatchSettings.Instance();
        if (!dmSettings || message.Length() < 2)
        {
            return false;
        }

        string leader = dmSettings.commandCharacter;
        if (message.Substring(0, 1) != leader)
        {
            return false;
        }

        string command = message.Substring(1, message.Length() - 1);
        command.ToLower();

        DMPlayer source = DMPlayer.GetByPlayerName(dmSettings, playerName);
        if (!source)
        {
            return false;
        }

        if (command == "team")
        {
            DMChat.MessagePlayer(source, TDMManager.Instance().GetPersonalTeamText(source.GetIdentity()));
            return true;
        }
        else if (command == "teamscore")
        {
            DMChat.MessagePlayer(source, TDMManager.Instance().GetScoreText());
            return true;
        }

        return false;
    }

    private PlayerIdentity TDMFindKiller(Man player)
    {
        if (!player)
        {
            return null;
        }

        DMAttackRecord record;

        if (player.m_KillerData)
        {
            record = DMAttackRecord.FromKillerData(player, player.m_KillerData);
        }
        else
        {
            PlayerBase playerBase = PlayerBase.Cast(player);
            if (playerBase && playerBase.m_attackRecordForUncon)
            {
                record = playerBase.m_attackRecordForUncon;
            }
        }

        if (record && record.HaveAttacker())
        {
            return record.GetAttackerIdentity(DeathmatchSettings.Instance());
        }

        return null;
    }
}
