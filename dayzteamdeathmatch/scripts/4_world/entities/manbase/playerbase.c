modded class PlayerBase
{
    override void EEHitBy(
        TotalDamageResult damageResult,
        int damageType,
        EntityAI source,
        int component,
        string dmgZone,
        string ammo,
        vector modelPos,
        float speedCoef)
    {
        super.EEHitBy(damageResult, damageType, source, component, dmgZone, ammo, modelPos, speedCoef);

        if (!TDMManager.Instance().PreventFriendlyFire())
        {
            return;
        }

        Man attacker = null;
        if (source)
        {
            attacker = source.GetHierarchyRootPlayer();
        }

        if (attacker && TDMManager.Instance().AreFriendly(GetIdentity(), attacker.GetIdentity()))
        {
            DMChat.MessagePlayer(this, "Friendly fire is disabled");
        }
    }
}

