# DayZ Team Deathmatch

An Enfusion script mod that layers team deathmatch behavior over Crimson Zamboni Deathmatch.

This repository intentionally excludes `referenceMod/`. The reference mod is used locally for
investigation only and must be installed separately on the server.

## MVP Scope

- Depend on `CrimsonZamboniDeathmatch`.
- Assign players to Red or Blue teams.
- Track team kills, deaths, and team kills separately from Crimson's individual scoreboard.
- Support optional per-arena team spawn points from `$profile:teamdeathmatch/settings.json`.
- Apply simple team armbands on spawn.
- Add `/team` and `/teamscore` chat commands.

## Local Reference

Place the reference mod under `referenceMod/` locally if you want to inspect it while developing.
That folder is ignored by git.

