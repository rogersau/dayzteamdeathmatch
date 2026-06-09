modded class MissionBaseWorld
{
    override void OnRoundStart(DMArena arena)
    {
        super.OnRoundStart(arena);

        TDMManager.Instance().OnRoundStart(arena);
    }

    override void OnRoundEnd(DMArena arena)
    {
        TDMManager.Instance().OnRoundEnd(arena);

        super.OnRoundEnd(arena);
    }
}

