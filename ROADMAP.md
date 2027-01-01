# Roadmap and testing

[Back to the main page](README.md)

How far online co-op has come, what was tested, and what you can try. Click a line to open it.

## Missions finished in online co-op: 13 of 15 (87 %)

`█████████████░░`

**Finished: all but 11A and 11B. The goal is 15 of 15.**

Three people played from mission 3 to the last one with 0.5.0. The game went from mission 10 straight to 12A, so 11A and 11B are still open. Three people also played missions 3 to 9 with test builds of 0.6.0, in step to the end.

<details>
<summary><b>Every mission, and how it went</b></summary>

"Finished" means that people played the mission together to its end. Automatic tests don't count here: every mission has run in those, but they don't play like people do.

| Mission | Played by people | How it went |
|---|---|---|
| 1 | Finished, also with 0.3.3 | In step to the end |
| 2 | Finished | In step to the end |
| 3 | Finished, several times, also by three | In step to the end |
| 4 | Finished, also by three | In step to the end. Vehicles were black in its night film on the Steam Deck, fixed in 0.26 |
| 5A | Finished, also by three | In step to the end |
| 5B | Finished by three with 0.5.0 | In step to the end |
| 6 | Finished by three with 0.5.0 | In step to the end. With an older version the ending hadn't come, because a pilot stopped on his way |
| 7 | Finished by three with 0.5.0 | In step to the end |
| 8 | Finished by three with 0.5.0 | In step to the end |
| 9 | Finished by three with 0.5.0 | In step to the end |
| 10 | Finished by three with 0.5.0 | In step to the end |
| 11A | Not yet | |
| 11B | Not yet | |
| 12A | Finished by three with 0.5.0 | In step to the end |
| 12B | Finished by three with 0.5.0 | In step to the end. Then the game crashed when the closing film began, fixed in 0.5.1 |

</details>

## What was tested, and what wasn't
Two people have played over the internet, by Steam invite and with a Steam Deck, and it worked. Three people have played by Steam invite, for almost three hours, and stayed in step.
**Four real people: not yet.** Four players have only been tried by automatic players.

<details>
<summary><b>The full list of tests</b></summary>

"Tested" means, unless it says something else: automatic players in up to four copies of the game on one PC, for about a minute or two at a time. Every copy was compared with the
others the whole time.

| | State |
|---|---|
| Four players | Tested in missions 3, 4, 5A, 5B, 8, 12A and 12B |
| Three players | Tested in missions 6 and 11A |
| Two players | Tested in missions 1, 2, 5B, 6, 8 and 9 |
| Joining later | Tested in missions 1, 4, 5A, 5B, 6, 8 and 10, up to 2 minutes into the mission |
| Leaving, crashing, coming back in | Tested |
| Restarting a mission: looks and weapons kept | Tested (new in 0.3.2) |
| Sharing out and handing over soldiers | Tested with two and three players (new in 0.3.2) |
| Special slots and amounts: placing and setting off C4, placing a mine, restart | Tested with two players in mission 6 (new in 0.3.3) |
| **Loading a saved game with C4, or taking it into the next mission** | **Not yet** |
| The trainer on a real controller after a restart | Tested by a player, works |
| Pause, films, briefing, next mission, vehicles, sandbox | Tested |
| A bad internet line | Tested with an imitated one |
| Two players over the internet, a Windows PC and a Steam Deck | Played by people, works, also with 0.3.3. Missions 1 to 5A finished with older versions |
| Windows PC and Steam Deck on a home network | Tried with automatic players for under a minute, in mission 1 |
| Two players at about 130 ms ping | Played once, works |
| Steam invites with two players | Tested by players, works |
| Three on real PCs | Played by people with 0.5.0, 11 missions from 3 to 12B, in step to the end |
| **Four on real PCs** | **Not yet** |
| Steam invites with three players | Tested by players, works |
| **Steam invites with four players** | **Not yet** (only with a stand-in for Steam) |
| People playing on a Steam Deck | Tested by players with 0.3.3, works |
| New in 0.4.0: vehicle paints, Land Rover, host-only cheats, HD Pack | Tested with two automatic players: missions 2, 3, 6, 8 and 10, about 10 seconds to a minute each |
| New in 0.4.1: enemies in co-op as in single player | Measured in mission 3 online and in split screen. Kept in step in missions 3, 5A and 7, one of them with a Steam Deck and one with four automatic players |
| New in 0.4.2: launcher settings kept in two places, launcher not always on top | Tested on the PC, off screen. The player who reported the lost settings hasn't tried it yet |
| New in 0.5.0: Extreme and Hardcore, invincible vehicles | Tested with two automatic players: missions 3, 5B and 6, up to a minute each. Loading saves of both difficulties: tried |
| New in 0.5.0: list of games, joining from it, removing a player during a mission | Tested with a stand-in for Steam, two players in a game |
| **Joining from the list between real Steam accounts** | **Not yet** |
| New in 0.5.1: the mission stands still behind the loadout screen, loadout slots | Tested with automatic players: missions 2, 3, 6 and 7, online with four in mission 6. Not yet with a controller on the new tab |
| New in 0.5.1: the closing film after the last mission | Tested with three automatic players: the film plays, or is skipped, and then the main menu comes |
| New in 0.6.0: camouflage uniforms, medikits, gear, time of day, max experience | Tested with automatic players, online and alone |
| Test builds of 0.6.0, three on real PCs and a Steam Deck | Played by people, missions 3 to 9, in step to the end |
| **The last fixes of 0.6.0 played by people** (view online, gunner's white screen, Abrams' back wheels, closing the game on Windows) | **Not yet**, only tried with automatic players on a Steam Deck |
| **Playing a whole mission** with four | **Not yet** |
| CONTINUE after a finished mission with three | Tested by players, works |
| **CONTINUE** after a finished mission with four | **Not yet** |
| Coming back in after 2 minutes | Tested by two players, works |
| **Joining after more than 2 minutes** with three or four | **Not yet** |

</details>

<details>
<summary><b>What it was played on: PC, Steam Deck, GOG, home network</b></summary>

| Together | State |
|---|---|
| Windows 11 PC (host) and Steam Deck, by Steam invite | Works. All the missions above, over the internet at 115 to 160 ms ping |
| One player in English, the other in German | Works. Missions 1 to 5A |
| By IP address through a VPN program (Radmin VPN) | Works. Mission 3, with version 0.1 |
| Steam Deck as the host | Hosted a short automatic test. Nobody has played like that yet |
| Three players, by Steam invite | Works. Missions 3 to 12B with 0.5.0, at about 45 and 110 ms ping, and 3 to 9 with test builds of 0.6.0 |
| Four players | Only automatic tests so far. Missions 1 and 2 are for two players only |
| Home network (LAN) | A short automatic test between a Windows PC and a Steam Deck worked. Nobody has reported playing it yet |
| GOG version | One player uses the mod with it alone. Nobody has tried co-op yet |

</details>

## What comes next
1. Finish missions 11A and 11B in co-op
2. See the closing film after mission 12B with real people
3. Play with four people, and join a mission that is already running
4. Try what nobody has tried: the Steam Deck as the host, two GOG players
5. Later, not started: saving in online co-op

## Please try this
Four friends, Steam invites, mission 3 from start to end: that would help us most.

<details>
<summary><b>More things to try</b></summary>

Whatever you try helps, and "it just worked" is worth telling us too.

1. Four friends, Steam invites, mission 3 from start to end
2. After the mission: **CONTINUE** to the next one
3. One friend joins 5, 10 or 20 minutes into a mission
4. Start alone and invite somebody from the pause menu
5. One friend leaves in the middle and comes back
6. One friend by Steam and one by address in the same game
7. A Steam Deck together with Windows PCs
8. Set **WHO CAN JOIN** to EVERYBODY and let somebody join through **FIND A GAME**
9. Any mission that is still open in the mission list above

</details>

Did you play a mission that is still open here? [Tell us](../../issues): which mission and version, how many you were and what you played on, whether it went well to
the end, and `DesertStormFix.log` from every PC. Look through the logs first, they can hold Steam names and network addresses.

*As of 1 January 2027, version 0.6.0 beta. The missions above were finished with older versions; mission 1 with 0.3.3.*
