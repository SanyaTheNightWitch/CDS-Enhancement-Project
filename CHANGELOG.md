# Changes

## 0.6.0 beta
Everybody who plays together needs this version; it doesn't connect to 0.5.1 or older ones.

New
- **Eight camouflage uniforms** on the loadout screen, for each of the four soldiers: SAS WOODLAND, SAND, OLIVE and BLACK, DELTA DESERT, WOODLAND, NIGHT and BLACK. Hats, backpacks and pouches change with them. They are painted on your PC from the game's own uniforms, once at the first start (a few seconds)
- **MEDIKITS** on the loadout screen: how many each soldier carries, 0 to 20 (the game gives 6)
- **GEAR** on the loadout screen: night vision goggles and binoculars for any soldier, in any mission
- **TIME OF DAY** is a slider now, in steps of half an hour, in every mission: campaign, split screen, online (the host chooses), custom missions and boot camp
- New cheat **MAX EXPERIENCE**, in the CHEATS menu and under **F5 > CHEATS**: your soldiers have the highest rank and are trained with every weapon. In split screen and online each player has his own switch, for his own soldiers (online, guests only if the host allows cheats for everyone). What your soldiers have earned themselves stays as it is

Fixed
- Aiming got stuck near walls, most of all with rocket launchers and long rifles: as soon as the muzzle was close to something, you could not aim higher or lower or turn further. Now you can
- The camera behind your soldier jumped back and forth along walls and looked into them. It now keeps some distance, comes in at once and goes out again slowly, and the view no longer tips down
- Online: looking up and down quickly, the view got stuck and then jumped back. It now moves the way it does when you play alone
- The gunner of a tank or another tracked vehicle was blinded by a white screen with every shot, machine guns included. That is gone, and in the first person view from a seat you no longer see your own muzzle flash and smoke. The other players still do
- The drive wheels at the back of the Abrams wobbled when it drove. They were up to 2 cm off their axle. Also with the HD Pack
- Windows: after you closed the game, it could stay behind without a window, so Steam thought it was still running, or crash while closing
- The Skorpion hurt and killed the soldier who fired it: its barrel is so short that the shots hit his own left hand
- Steam Deck and Linux: the game stood still for several seconds at the first picture and when the loadout screen opened for the first time, and online everybody had to wait
- Online: typing your name or an address also moved the menu. Press Enter on the row, type, and press Enter again; Esc leaves it as it was
- Keyboard: Shift in a sniper scope opened the weapon list. In the scope it now holds your breath, like X, and the list stays shut. Outside the scope it opens the list as before
- Two anti-tank mines could be chosen, one of them huge. Only the normal one is left
- The difficulty screen showed only three rows, so EXTREME and HARDCORE were hidden in single player and split screen. Reported in our Discord
- The chosen time of day now also works in online missions, split screen and custom missions
- Long uniform names no longer run out of the squad list

## 0.5.1 beta
Everybody who plays together needs this version; it doesn't connect to 0.5.0 or older ones.

New
- Loadout screen: new tab **LOADOUTS** with five slots to save your squad's loadout in and take it from, before a mission and with F7 during one. On the squad page, R (Triangle / Y) opens it. In co-op a slot is for your own soldiers. The slots stay on your PC
- **DEFAULT LOADOUT** on the same tab gives your soldiers what the mission itself gives them, as in the original game. The next missions then start with theirs, too

Fixed
- The mission no longer goes on behind the loadout screen. Enemies could see and hit your squad while you were still choosing, before a mission and with F7. Now everything stands still until you start (online: until everybody is ready), also while the mission's overview film plays
- Online co-op: the game crashed after the last mission (12B), when the closing film began. Now the film plays and everybody gets back to the main menu. Reported by a group of three who had played from mission 3 to the end

Changed
- SAVED LOADOUT and UNDO on the squad page are gone. The last loadout you used is on the LOADOUTS tab as LAST USED

## 0.5.0 beta
Made from the suggestions in our Discord. Everybody who plays together needs this version; it doesn't connect to 0.4.2 or older ones.

New
- Two more difficulties, alone, in split screen and online: **EXTREME** (enemies do 1.7 times the damage, HARD is 1.3) and **HARDCORE** (2 times, and no HUD: no health, no map, no compass, no health bars on vehicles). You still see your weapons when you change them, and you can still open the inventory and the objectives
- **FIND A GAME** under ONLINE CO-OP: a list of open games with host, mission, difficulty and players. You can also join while they play. Needs Steam, and the same version and mods as the host
- **WHO CAN JOIN**, for the host: INVITED PLAYERS (as it starts), FRIENDS or EVERYBODY
- The host can remove a player during a mission, in the pause menu. Whoever was removed can't come back into that game through Steam
- New cheat **Invincible vehicles**: **F5 > CHEATS** and the CHEATS menu. For vehicles on your side; the soldiers in them can still be hurt

## 0.4.2 beta
A small fix for 0.4.1. Everybody who plays together needs this version; it doesn't connect to 0.4.1 or older ones.

Fixed
- On one player's PC the launcher forgot its settings, the language among them, at every start. They are now kept in a second place too. We couldn't make it happen here, so please tell us if it still does. `DesertStormFix.log` now shows what was saved and what was read
- The launcher no longer stays on top of all other windows. The original game's launcher did that

## 0.4.1 beta
A small fix for 0.4.0. Everybody who plays together needs this version; it doesn't connect to 0.4.0 or older ones.

Fixed
- Enemies in co-op, online and in split screen, now behave as in single player. The original game made them harder with every player: they noticed you faster (two players: twice as fast) and their grenades landed closer to you. Bullets were never affected

## 0.4.0 beta
The project has a new name: **CDS Enhancement Project**. It was called CDS Online Co-op before.

Made from 0.3.3 beta. Everybody who plays together needs this version; it doesn't connect to 0.3.3 or older ones.

New
- Field of view: one slider for soldiers and one for vehicles, 50 to 100 (the game's own is 70). **OPTIONS > CONTROLS > FIELD OF VIEW**, in co-op also in the pause menu. They stay as you set them
- Online, looking at the objectives doesn't stop the game any more. They open on your own screen only
- The SAS Land Rover you can call with F5 has a .50 cal at the front, on its curved rail, with its own seat. The Milan at the back has its own seat and 10 missiles, with the damage of the Humvee's TOW. The driver sits on the right
- Grenade arcs, off to begin with: **F5 > CHEATS > Grenade arcs**. Hold fire with a grenade to see where it will land, let go to throw it there. In co-op each player can choose
- **HD Pack**, an optional add-on in a separate download ([Download](https://drive.google.com/file/d/1Pv3amrC6LxfE2DWo_HbTwP_-g4iThkoj/view?usp=sharing)), switched on and off on the MODS page. **HD Textures**: sharper pictures; in co-op each player can choose. **HD Models + Enhancements**: new vehicle models that also change the game, such as new seats and weapons; in co-op it has to be on for everybody or for nobody
- The first vehicle in HD Models + Enhancements: a new M1A1 Abrams with round wheels, a detailed turret and hatches, worn paint in sand and woodland, and a loader's hatch with an M240B machine gun you can use. The .50 cal is new too, on every vehicle and bunker that has one
- The main menu shows this mod's name and version
- Vehicle paints in the F5 menu and the sandbox: M1 Abrams in woodland, M2 Bradley in green, T-62 in training green, Ural truck in civilian blue, all from the original game, and a green Humvee made by the mod
- New launcher, easy to use with a controller, a mouse or the keyboard
- A new campaign asks for your side again, SAS or US Delta Force, also the custom campaign. It starts with the mission's own weapons, your saved loadout is one press away
- Looking through a scope shows which button zooms in
- Mission 8: the SAS get their Land Rover, US Delta Force the Humvee with the TOW
- Online, cheats, vehicles, missions, the free camera and the sandbox belong to the host. The host can allow them for everyone: settings of **HOST A GAME**, row **CHEATS**, or **F5 > CHEATS > Cheats for**. Grenade arcs, tank settings and loadout are always each player's own

Better
- A slow PC, a frame rate limiter, V-Sync or a slow screen no longer slows the game down for everybody online. That player sees fewer pictures, the game runs on at full speed
- Loading no longer waits for the screen at every single file. On a Steam Deck mission 5B took about 3 seconds in our test, instead of 18
- The Steam Deck has less work with each picture

Changed
- A / Cross (Enter, Space) skips films and briefings, B / Circle (Esc) only goes back
- Enemies are equally dangerous at any frame rate, in every campaign and in co-op. In the original game they aimed better at 30 frames a second than at 60, and the machine guns of tanks shot faster the higher it was. Now it is always as at 60, on foot and in vehicles
- Enemy hits online do the original game's full damage again, as in single player. Until now they did half. EASY and NORMAL are there if it gets too hard

Fixed
- Every menu can be left with the controller, KEY ASSIGNMENT too
- Free camera: A / Cross teleports in single player too
- A crash when a vehicle was called near the middle of a map
- The custom campaign's briefings show the mission's name
- LOCAL CO-OP: with a Steam Deck and many other controllers there was no way back out of the screen
- The view stayed narrow after changing seat or gun in a tank while zoomed in
- The music played the same bit again and again while a co-op game was paused
- What comes from the other players' PCs is checked more strictly
- When two players don't have the same mods switched on, the message says what to do

## 0.3.3 beta
Released on 28 December 2026. It stays available in case the newer version gives you trouble. It was first out as "0.3.3 test" on 26 December: the same version, the two can play together. Versions have three numbers now, so 0.3.3 is newer than 0.26.

Made from 0.3.2 test. Everybody who plays together needs this version; it doesn't connect to 0.3.2 or older ones.

New
- Loadout screen: two special slots, C4 (with its detonator) or anti-tank mines, in any mission
- Loadout screen: choose how many magazines, grenades, rockets and charges each soldier carries (Square / X or Space)

## 0.3.2 test (26 December 2026)
Made from 0.3.1 test. Everybody who plays together needs this version; it doesn't connect to 0.3.1 or older ones.

New
- Whoever joins a running game gets a fair share of the soldiers: with two players, two each
- The host can give soldiers to other players during a mission: pause menu, **WHO PLAYS WHOM**

Fixed
- After a restart the trainer opens again by controller
- After a restart the loadout screen comes back with the looks and weapons chosen before
- Cutscenes can be skipped after the others have left
- A crash when a mission restarted while the loadout screen was open

## 0.3.1 test (26 December 2026)
Made from 0.3.0 test. Everybody who plays together needs this version; it doesn't connect to 0.3.0 or older ones.

Fixed
- **YOUR ADDRESS** on the host's settings page now shows every address of the PC, not just one. Left and right choose, Enter copies it. This helps when a VPN program is running and the home network's address was missing
- Joining a running game is more robust: a late packet from the mission before no longer stops the catch-up

## 0.3.0 test (26 December 2026)
Made from 0.26 beta. Everybody who plays together needs this version; it doesn't connect to 0.26 or older ones.

New
- Up to four players online instead of two. Missions 1 and 2 stay for two players
- Joining while the game is running. The new player's PC catches up by itself, then they take over a free soldier. The host can turn this off: **OTHERS CAN JOIN LATER**
- The host can start alone and invite Steam friends from the pause menu
- The host chooses who plays which soldier: **WHO PLAYS WHOM**
- A new lobby that shows each player's name, soldiers, connection, ping and whether they are ready. The host can remove a player
- Friends by Steam and friends by address in the same game
- You can type a name for yourself, for playing without Steam

Changed
- If a player leaves or crashes, the others play on together and get that player's soldiers. If the host leaves, everybody plays on alone
- Pause, skipping films, READY in the briefing, vehicles, sandbox and free camera work for up to four players
- Games that drift apart are put right with three and four players too
- Enemies don't notice three or four players any faster than two
- Long texts on the co-op pages have a box of their own and no longer run over the menu
- Versions now have three numbers: 0.3.0

Not in it yet
- Saving in online co-op
- Another player taking over as host

## 0.26 beta
Both players need this version: 0.26 does not join 0.24 or the multi-language test. It has everything the multi-language test brought (see below), and fixes for what went wrong in our longest co-op session so far: missions 1 to 5A, a Windows PC and a Steam Deck, one in English and one in German.

New
- [Roadmap](ROADMAP.md): which missions have been finished in online co-op so far, and what comes next

Fixed
- Online co-op: a long pause no longer ends the game together. Pause and go and eat: the game waits as long as it takes. If nothing comes from the other PC, a Steam Deck that has gone to sleep for example, the menu says so and the game goes on when it is back. LEAVE THE CO-OP GAME ends the waiting. (Before, the mod didn't look after the Steam connection during a pause, and 10 seconds of silence ended co-op.) A Windows PC doesn't go to sleep by itself during a pause
- Online co-op, mission 1: the two games could go apart when the bridge blew up, because smoke and debris used up different random numbers on the two PCs
- Online co-op: putting the two games back in step didn't work when the players used different languages
- Online co-op: a moment after the games had been put back in step, player 2's game could crash
- Online co-op: when the two games had gone apart and could not be put right, the host was told BACK IN STEP all the same. Both players now see the same message
- Mission 4, the film in night vision: vehicles were black on the Steam Deck. A mistake in the original game; on Windows this mod's graphics settings hide it
- Co-op pause menu, OPTIONS: MUSIC VOLUME changed the sound effects and FX VOLUME the music

Known
- The two games can't always be put back in step: once they have made different things, say an enemy only one PC has, it isn't possible. The message says so; restart the mission together then

## Multi-language test (test version, made from 0.24 beta)
A test version for trying out the languages, since replaced by 0.26.

New
- Game language: English, French, German, Spanish, Italian or Polish. Choose it in the window that opens before the game: Settings > Game language. The Steam version is sold in English only, but the others were in its files all along; nothing extra is downloaded
- French, German, Spanish and Italian: menus, briefings, objectives, weapon names and the soldiers' voices in the missions
- Polish: text only, as the game has no Polish voices. It is shown without its special letters (l for ł), which the game's font doesn't have
- Everything this mod adds is translated too: main menu, online co-op, loadout and briefing, trainer, sandbox, controller, statistics, the co-op pause menu, all messages, and the window before the game. (The first upload of this test still had these in English)
- Polish: about 110 texts the game itself had left in English, such as the list of controls and the graphics settings, are translated now
- Readmes in French, German, Spanish, Italian and Polish, on GitHub and in the download
- The mod's translations were made by AI and no native speaker has checked them yet. If something reads wrong, please tell us
- In online co-op each player can use their own language
- If the setup can't install or remove the mod, it says why and saves `CDS-setup-log.txt` next to itself. Send that file with your report. It lists the reason, your Windows version and the files in the game's folder, without your Windows user name. It stays on your PC unless you send it

Still in English
- The speech in cutscenes and spoken objectives: the Steam version has those sound files in English only
- The setup program, the log files and the Discord status

Fixed
- Three French texts showed wrong letters, a mistake of the original game
- The F5 / F6 / F7 hint at the start of a mission covered the soldiers' names on the loadout screen; it waits until the mission starts now
- Long messages, such as the help on the online co-op page, go on in a second line instead of running off a narrow screen, and long objective names no longer run into OPEN in the co-op pause menu

Changed
- The setup recognises the old version on CD, which the mod isn't made for or tested on, and says what to do
- The readme and the setup now say Steam or GOG version. Other versions of the game, such as a separate German one, aren't tested

## 0.24 beta
Both players need this version: 0.24 does not join 0.23.

Fixed
- The mouse was locked on the briefing and loadout screens and could hardly be used there. In every menu, the briefing, the pause and films it now moves freely and can leave the window; it is only held while you control your soldier
- Mission 1: the helicopter that takes off flies away and disappears. In the original game it stays in the air at the edge of the map for the rest of the mission

Changed
- START MISSION, READY and BACK TO THE MISSION react when the mouse button is let go, so that the same click can't fire a shot

## 0.23 beta
Both players need this version: 0.23 does not join 0.22.

Fixed
- Mission 1: Foley no longer has weapons from the loadout screen while he is a prisoner. His weapon rows say NONE - PRISONER and the loadout key is refused until he is out of his cell. The weapons you chose for him are kept for mission 2
- STATISTICS: soldiers who were given another SOLDIER on the loadout screen were not counted (shots, hits, kills)

Changed
- The log says what your squad picks up during a mission, such as the C4 in mission 1, and no longer fills up with one message of the game repeated every frame

## 0.22 beta
Both players need this version: 0.22 does not join 0.21.

New
- Mini map: the level's map turns inside the compass. Soldiers are arrows that show where they look, open objectives are numbered, and the name and distance of the nearest one is under it
- Mini map zoom: M steps through 30 m, 50 m (the default), 80 m and as far as the radar sees. On a controller: hold View (Share) and press D-pad down. Your choice is kept
- Hold breath and mini map zoom can be put on any key or mouse button (KEY ASSIGNMENT, page COMBAT) and any controller button (CONTROLLER screen). Hold breath stays on X and the left stick's press; the CLASSIC layout has no button for it until you choose one, as its left stick press zooms

Fixed
- M1 Abrams: using the coaxial machine gun took the roof .50 cal away from the gunner. They are two separate guns now, which can fire at the same time, and the coax does not run out of ammunition
- M2 Bradley: the coax no longer depends on another vehicle being free

Changed
- The installer now names its product and version properly in Windows. Some antivirus programs flag it; the README explains why we believe these are false positives, and how to check

## 0.21 beta
Both players need this version: 0.21 does not join 0.2.

New
- Hold breath: hold X (controller: press the left stick) while looking through a sniper scope and the sway almost stops. In the Classic controller layout the left stick is already Zoom, so there it is the keyboard only

Fixed
- Vehicles: "no room" everywhere in Mission 4, in the open too. The search for ground began at an object that mission does not have
- Sniper rifles: the recoil was missing whenever you moved or turned in the moment of the shot, and the view could even drop. Every shot now kicks upwards, also when you fire quickly, and the view comes back down sooner
- SHOOT WHILE MOVING: machine guns, sniper rifles and rocket launchers were not raised to aim while you walked, so the shot often did not come. Now it does

Removed
- The old K, L, J and B keys for vehicles. The F5 trainer does all of it: Enter calls a vehicle, Delete sends it away

## 0.2 beta
Both players need this version: 0.2 does not join 0.1.

Fixed
- Online co-op: both players could be stuck on "WAITING FOR THE OTHER PLAYER" when a mission began. Moving the mouse quickly on the loadout screen caused it
- Gunshots and other sounds went missing in busy fights, most of all with two players. The game could only play 6 sounds at once; now it is 32. This helps single player too

New
- SHOOT WHILE MOVING, in the CHEATS menu and on the CHEATS page of the F5 trainer: machine guns, sniper rifles and other heavy weapons fire while you walk or strafe. Off by default, as in the original game. In online co-op the host's choice counts for both
- The log of the time before is kept as `DesertStormFix-previous.log`, and the log says more when one game waits for the other

## 0.1 beta
First public version.
- Online co-op for two over Steam or by address, on Windows and Steam Deck
- Vehicle spawner, one-person tanks, sandbox, free camera, wider loadouts
