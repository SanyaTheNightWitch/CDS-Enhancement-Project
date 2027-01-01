# CDS Enhancement Project

[![Discord: join our server](https://img.shields.io/badge/Discord-join%20our%20server-5865F2?logo=discord&logoColor=white)](https://discord.gg/nyTPv7aUPQ) for questions and bug reports, if you'd rather not post on GitHub.

**Read this in:** English · [Français](README.fr.md) · [Deutsch](README.de.md) · [Español](README.es.md) · [Italiano](README.it.md) · [Polski](README.pl.md)

**A mod for *Conflict: Desert Storm* (2002). Play the campaign in online co-op with up to three friends.** It also adds drivable tanks and vehicles, a sandbox, HD textures and new vehicle models, and works in single player.

*Formerly CDS Online Co-op.*

![The host's lobby with four players. Each row shows a name, a soldier, Steam or IP, the ping, and who is ready](docs/lobby.jpg)
*The host's screen with four players. The names are made up.*

**Current version: 0.6.0 beta.** An unfinished, unofficial fan mod, so expect bugs. Three people have played it online from mission 3 to the end with 0.5.0, and missions 3 to 9 with test builds of 0.6.0. Nobody has played with four real people yet.

### 📋 [Roadmap and testing](ROADMAP.md)
Which missions are finished, what was tested and what wasn't, and what you can try for us.

## What you get
**Online co-op**
- **Up to four players**, each on their own PC or Steam Deck, by Steam invite or IP address
- **Find open games** in a list, or open your own to friends or everybody (new in 0.5.0, needs Steam)
- **Friends can join while you are already playing.** If somebody leaves, the others play on
- **The host chooses who plays which soldier**, and who may use cheats and vehicles

**Enhancements**, in single player and co-op
- **Two harder difficulties**: Extreme, and Hardcore without a HUD (new in 0.5.0)
- **Save loadouts** in five slots, or take the mission's default one (new in 0.5.1)
- **Camouflage uniforms, medikits and gear** for each soldier, and the time of day for every mission (new in 0.6.0)
- **Call vehicles into any mission** and choose their paint. Tanks are aimed with the mouse
- **Sandbox, free camera, weapon choice, mini map**, and C4 or mines in any mission
- **Field of view, widescreen, controller support and a new launcher** (field of view and launcher are new in 0.4.0)
- **Optional [HD Pack](#hd-pack-optional)**: sharper pictures and new vehicle models (new in 0.4.0)
- **Six languages**

What changed in each version: [CHANGELOG.md](CHANGELOG.md).

## Install
You need your own copy of the game, the **Steam or GOG version**. No game files are included here.

**Windows**
1. Download `CDS-Enhancement-Project-0.6.0-beta.zip` from [Releases](../../releases) (marked "Latest") and unzip it.
2. Close the game, run `DesertStormModSetup.exe` and press **Install** (or **Update / repair** if you already have the mod).
   It finds the Steam version by itself; for GOG, choose the game's folder with **Browse**.
3. Start the game as usual.

Windows may warn that the program isn't signed: **More info > Run anyway**. Only do that if you trust where you got it from.

**Steam Deck**
1. Hold the power button, choose **Switch to Desktop**, download the same zip and extract it.
2. Double-click **Install on Steam Deck** in the unpacked folder.
3. Start the game as usual. It works in Gaming Mode and in Desktop Mode.

<details>
<summary><b>Good to know before you install: versions, removing the mod, other copies of the game</b></summary>

- **Everybody who plays together needs this same version.** It doesn't connect to 0.5.1 or any other version.
- **Trouble with 0.6.0?** 0.3.3 beta stays on the [Releases](../../releases) page. To go back: press **Remove the mod** in the 0.6.0 setup, delete `HD Textures`
  and `HD Models + Enhancements` from the game's `Mods` folder if you added them, then install 0.3.3. Everybody you play with has to go back too, and games saved with
  0.4.0 or newer may not load.
- It takes the place of the version you have now. Your saved games and settings stay.
- **Remove the mod completely:** run the setup again and press **Remove the mod**, or use **Remove from Steam Deck**. The game goes back to how it was.
- **Other versions of the game**, such as separate German ones sold on CD, are not tested. If the setup doesn't recognise your copy, it tells you and
  changes nothing. We don't have the GOG version ourselves; Steam invites may not work without the game on Steam, joining by address does.

</details>

## HD Pack (optional)
An add-on for the mod. It is not part of the main download, and the mod works without it. It has HD Textures and HD Models + Enhancements.

**[Download](https://drive.google.com/file/d/1Pv3amrC6LxfE2DWo_HbTwP_-g4iThkoj/view?usp=sharing)** `CDS-HD-Pack.zip` (620 MB, on Google Drive). Google says it is too big for its virus scan: press **Download anyway**.
SHA-256: `7ac3baa39d05b3b283439207c21c6a8a88224c35d6283fc522a767f1315db9fe`

You can scan the files yourself if you want. False positives do happen with mods like this one. More about that: [Antivirus warnings](#antivirus-warnings).

Install the ones you want: unzip it into the game's folder, then switch them on or off in the main
menu under **MODS**.

| Mod | What it does | In co-op |
|---|---|---|
| **HD Textures** | Sharper pictures of the world, soldiers, vehicles, menus and text | Each player chooses |
| **HD Models + Enhancements** | New vehicle models, and changes to the game that go with them. So far the M1A1 Abrams, with a new loader's seat and an M240B you can fire, and the .50 cal | On for **everybody or nobody**, otherwise the game doesn't connect |

It needs 0.4.0 or newer and about 1 GB of space.

## Play together
**Everybody needs this same version of the mod.** One player is the host, the others connect to the host's PC.

**With Steam invites (easiest)**
1. Everybody starts the game from Steam.
2. The host: **MULTIPLAYER > ONLINE CO-OP > HOST A GAME**. On the row **INVITE**, choose a friend with left and right and press Enter. Do the
   same for the next friend.
3. The friends accept the invite in Steam's chat, best while they are in the game's main menu.
4. Each friend sets **READY** to **YES**.
5. The host presses **START THE GAME**.

Missions 1 and 2 are for two players only. With three or four, start with mission 3.

**Click to open:**

<details>
<summary><b>Find a game, or let others find yours (new in 0.5.0)</b></summary>

- **Find one:** **MULTIPLAYER > ONLINE CO-OP > FIND A GAME**. The list shows the host, the mission, the difficulty, how many are in it, and whether
  they are waiting or already playing. Games of your Steam friends are green. Press Enter on one to join.
- **Let others in:** on the host's screen, **WHO CAN JOIN** is set to **INVITED PLAYERS**. With **FRIENDS** your Steam friends see your game in the
  list, with **EVERYBODY** all players do.
- **Remove somebody:** Enter on their row before the start, or Esc and **REMOVE** during a mission. They can't come back into that game through Steam.
- The list needs Steam. A game marked **OTHER MODS** has other mods switched on than you.
- **You don't know the people in open games.** The host's PC has a say in what happens in your game. The mod checks what other PCs send and lets a
  host you don't know do less, but if you want to be sure, only play with people you know.
- If your game drifts apart from such a host's, you leave and join again by yourself.

</details>

<details>
<summary><b>Join by IP address, VPN program or home network</b></summary>

1. The host finds the right IP address (see the table) and tells it to the friends.
2. The host: **HOST A GAME**.
3. The friends: **JOIN A GAME**, type the host's address or paste it with Ctrl+V, then **CONNECT**.
4. Everybody sets **READY** to **YES**, and the host presses **START THE GAME**.

**Which IP address?** Always the **host's**. Which one it is depends on how you play together:

| You play | The address the friends type |
|---|---|
| With **Radmin VPN**, Tailscale, ZeroTier or another VPN program (the easy way over the internet) | The one the **VPN program** shows for the host's PC. Everybody installs the same program and joins the same network in it first |
| Over the internet **without a VPN program** | The host's public IP address: the host searches the web for **"what is my IP"**. The host also has to forward **UDP port 41700** in the router. Some internet providers don't allow that; use a VPN program then |
| In the **same home**, on the same network | The one the game shows: **HOST A GAME**, open the row **GAME**, look at **YOUR ADDRESS** |

- **YOUR ADDRESS** in the game is never the public one, so it only helps at home or with a VPN program. It now shows every address of the PC:
  left and right choose, Enter copies. If a VPN program is running, the game may show that program's address first; choose the home one with left
  and right. At home, you can also use the one from Windows: Settings > Network & internet > your Wi-Fi or Ethernet > **IPv4 address**.
- If Windows asks about the firewall, allow the game.
- Only give your address to people you trust. It is safest to join only people you trust, over Steam as well: the host's PC has a say in what happens in your game.

</details>

<details>
<summary><b>The host's screen</b></summary>

- **A player's row:** press Enter on it to change who plays whom, or to remove that player.
- **GAME:** opens the settings: mission, difficulty, team, **OTHERS CAN JOIN LATER**, your address, your name.
- **WHO CAN JOIN:** invited players, friends or everybody. See "Find a game" above.
- **INVITE:** your Steam friends.

Playing without Steam? Type a name on the settings page, or you are just called PLAYER 2, PLAYER 3 and so on.

</details>

<details>
<summary><b>Who plays which soldier</b></summary>

There are four soldiers: Bradley, Foley, Connors and Jones.

| Players | Soldiers, unless the host changes it |
|---|---|
| 2 | Two each |
| 3 | The host has two, the others one each |
| 4 | One each |

The host can change this: press Enter on a player's row and open **WHO PLAYS WHOM**. Left and right give a soldier to another player. Everybody
keeps at least one. With two players, Bradley and Foley can't both belong to the same player.

During a mission the host presses Esc and opens **WHO PLAYS WHOM**. The soldier somebody is controlling at that moment stays with them.

- Key **1** is your first soldier, key **2** your second, if you have one.
- Your orders only move your own soldiers.
- A tag over a soldier shows who is playing him. You can turn the tags off in the pause menu.

**Missions 1 and 2 are for two players only.** With three or four, start with mission 3.

</details>

<details>
<summary><b>Join a game that is already running</b></summary>

The host decides this with **OTHERS CAN JOIN LATER** on the settings page. It is on from the start.

1. Join as always: accept the Steam invite, choose the game under **FIND A GAME**, or use **JOIN A GAME** with the host's address.
2. You see a black screen with a bar. Your PC is playing through the mission so far, very fast, to catch up. The others just play on.
3. Then you take over a soldier that nobody is controlling at that moment. If all are taken, you wait until one is free.
4. The soldiers are then shared out by themselves: with two players, two each. The host can change that in the pause menu.

**How long does it take?** In our tests, 5 to 12 seconds for every minute already played. Joining a mission that has been running for 20 minutes could
take 2 to 4 minutes. We haven't tried one that long yet.

- **Start alone:** the host presses **START THE GAME** twice and plays. Friends can come in later.
- **Invite while playing:** the host presses Esc and uses the row **INVITE**.
- **Changed your mind?** Esc brings you back to the menu while you are catching up.
- **The host starts another mission meanwhile?** Then you catch up with the new one by yourself, with nothing to press.

</details>

<details>
<summary><b>When somebody leaves</b></summary>

- **A friend leaves:** everybody else plays on and gets that friend's soldiers.
- **A friend's game crashes or the connection breaks:** the game waits 10 seconds, then the others play on.
- **They want to come back:** they can join again, see above.
- **The host leaves:** co-op ends. Everybody can play on, but alone.

</details>

<details>
<summary><b>Pause, films, briefing and keys</b></summary>

- **Pause:** Esc pauses for everybody. Each player has their own menu. The game goes on when nobody's menu is open any more. A pause can last as long
  as you like.
- **Going away? Pause first.** Without a pause you are out of the game after 10 seconds without a connection, for example when a Steam Deck goes
  to sleep.
- **Films:** a film is skipped when everybody has pressed Enter, Space or A / Cross once. The votes are shown at the bottom right.
- **Briefing:** each player chooses weapons for their own soldiers. The mission stands still until all have pressed **READY**. The tab **LOADOUTS** has five slots to save loadouts in, and **DEFAULT LOADOUT** for the mission's own.
- **Cheats, vehicles, missions, free camera, sandbox:** only the host can use them, unless they allow it for everyone: settings of **HOST A GAME**, row **CHEATS**, or in a mission **F5 > CHEATS > Cheats for**. Tank settings, grenade arcs and the loadout are always each player's own.

| Key | What it does |
|---|---|
| F5 | Trainer menu: vehicles, cheats, tank settings, missions |
| F6 | Free camera; F5 while it is on opens the sandbox |
| F7 | Change your soldiers' weapons |
| F11 | Frame rate, ping, and who is in the game |
| M | Zoom the mini map |

Controller, tanks, sandbox and everything else: [INSTRUCTIONS.md](INSTRUCTIONS.md).

</details>

<details>
<summary><b>Saving, delay and messages on the screen</b></summary>

- **No saving in online co-op.** Play a mission through in one go. The host can pick any mission, so finished ones don't have to be played again.
- **A small delay is normal.** Looking around answers at once. Walking and shooting come a little later, because the PCs wait for each other. With three
  or four players it is more than with two, because everything goes through the host's PC. On a bad line it was about 0.17 seconds in our tests.
- **Who should host?** The friend with the best internet connection. That helps everybody.
- **"THE TWO GAMES DIFFERED - BACK IN STEP":** the games had drifted apart and were put right by themselves. Everything stands still for about a
  second. Just play on, but please tell us.
- **"THE TWO GAMES NO LONGER MATCH":** that didn't work this time. Restart the mission together.

</details>

<details>
<summary><b>Play alone, offline</b></summary>

No partner needed: **SINGLE PLAYER > CUSTOM CAMPAIGNS > Spawner Campaign** has all 15 missions with the vehicles, the mouse-aimed tanks
and the sandbox.

The keys are the same as in co-op, see "Pause, films, briefing and keys" above.

</details>

Everything else, like controller, tanks and sandbox: [INSTRUCTIONS.md](INSTRUCTIONS.md).

## Tell us about problems
Open an [issue](../../issues) and say it is about **0.6.0**. This helps us most:

- Which mission, how many players, and who was the host
- What happened, and what you did just before
- The file `DesertStormFix.log` **from every PC**. In Steam: right-click the game > Manage > Browse local files. Copy it before you start the game again

The log stays on your PC unless you send it. It can hold Steam names and network addresses, so look through it before you share it.

<details>
<summary><b>The game stutters, or the setup fails</b></summary>

**The game stutters?** Press **Ctrl + F11**, play on for 30 seconds, press it again, and send the newest `DesertStormFix-frames-....csv` from the
game's folder too.

**The setup fails?** It says why and saves `CDS-setup-log.txt` next to itself. Send us that file.

</details>

## Antivirus warnings
Some antivirus programs flag the installer. We believe these are **false positives**. Please don't turn your antivirus off for this. If you don't
feel comfortable running it, that's completely fine.

<details>
<summary><b>Why it happens, and how to check it yourself</b></summary>

What scanners report is usually a generic or machine-learning label, not a known virus.

Why it happens: the installer is new and not signed (a certificate costs money), it carries the mod's files inside itself, it changes a few
bytes of the game's exe, and the mod works by loading a DLL into the game. Some malware does things like that too, so automatic scanners guess.

You don't have to take our word for it:
- The mod's full source is in this repository, and [BUILD.md](BUILD.md) shows how to build the installer yourself.
- Only download from this repository's [Releases](../../releases). Each release shows its file's SHA-256 checksum, so you can check that
  your copy is the same.
- Scan it yourself. If a scanner names a specific virus rather than a generic label, please don't run it, and [tell us](SECURITY.md).

</details>

## Source and contributing
The full source is here. For playing, use the release above. If you would rather build it yourself, or change it,
[BUILD.md](BUILD.md) shows how, step by step. Valve's `steam_api.dll` and dgVoodoo are not in the source: BUILD.md says where to download
them. You're welcome to fork it and make it your own.

Fixes and ideas are welcome. **Please don't add game files or other copyrighted material**, in pull requests or in issues. What is okay and
what isn't: [CONTRIBUTING.md](CONTRIBUTING.md).

## Who made this
- [SanyaTheNightWitch](https://github.com/SanyaTheNightWitch): idea, direction, play testing and code review
- [Claude](https://claude.com/claude-code), Anthropic's AI: code, automatic tests and texts

Built on **DesertStormFix** and **PivotalModKit** by [eSKylezZ](https://github.com/eSKylezZ). Controller pictures by [Zacksly](https://zacksly.itch.io)
(CC BY 3.0, changed), button icons by [Kenney](https://www.kenney.nl) (CC0), dgVoodoo 2 by [Dege](http://dege.fw.hu/dgVoodoo2/). Everyone and every
licence: [CREDITS.md](CREDITS.md).

This is an unofficial fan mod. Conflict: Desert Storm belongs to its owners; they, Valve and the people above have nothing to do with it.
The mod's own code is under the [MIT licence](LICENSE).

## Made with AI
All of this mod's own code, tests and texts were written by AI: Claude, by Anthropic, directed, play tested and reviewed by the owner of this
repository. The projects it is built on (DesertStormFix, PivotalModKit, Lua) and the artwork are their authors' own work and are not
covered by this statement.
