# CDS Enhancement Project

[![Discord: Server beitreten](https://img.shields.io/badge/Discord-Server%20beitreten-5865F2?logo=discord&logoColor=white)](https://discord.gg/nyTPv7aUPQ) für Fragen und Fehlermeldungen, falls Sie nicht auf GitHub schreiben möchten (auf Englisch).

**Erweiterungen und Online-Koop für *Conflict: Desert Storm* (2002): die Kampagne online mit bis zu drei Freunden spielen, jeder am eigenen PC oder Steam Deck, oder allein mit Panzern, Fahrzeugen, Sandbox und besserer Grafik.** Früher hieß das Projekt CDS Online Co-op.

Diese Seite ist die Kurzfassung auf Deutsch. Sie wurde von einer KI übersetzt und noch von keinem Muttersprachler geprüft: Hinweise auf Fehler sind willkommen. Vollständig ist die englische Fassung: [README.md](README.md) und [INSTRUCTIONS.md](INSTRUCTIONS.md).

Das ist eine unfertige, inoffizielle Fan-Mod. Rechnen Sie mit Fehlern.

## Was Sie brauchen
- Ihr eigenes Conflict: Desert Storm, die **Steam- oder die GOG-Version**. Es sind keine Spieldateien enthalten.
- Für den Koop zwei bis vier Personen, die alle das Spiel besitzen und dieselbe Version der Mod haben.

Getestet wurde nur unter Windows 11 und auf einem Steam Deck. Im Online-Koop wurden bisher 13 von 15 Einsätzen zu Ende gespielt (alle außer 11A und 11B), 11 davon zu dritt. Der Stand jedes Einsatzes steht auf GitHub im [Fahrplan](ROADMAP.md) (auf Englisch). Die GOG-Version funktioniert bei einem Spieler, wir selbst haben sie nicht. **Andere Versionen des Spiels, zum Beispiel die deutsche CD von 2002, sind nicht getestet.** Erkennt das Setup Ihr Spiel nicht, sagt es das und ändert nichts. Für Deutsch brauchen Sie keine deutsche Version: Die Texte und die Stimmen in den Einsätzen stecken schon in der Steam-Version.

## Installieren
Die aktuelle Version ist **0.6.0 beta**, unter [Releases](../../releases) mit „Latest“ markiert. Sie ist neuer als 0.26: Versionen haben jetzt drei Zahlen. Alle, die zusammen spielen, brauchen 0.6.0.

**Windows**
1. Die ZIP-Datei herunterladen und entpacken.
2. Das Spiel schließen, `DesertStormModSetup.exe` starten und **Install** drücken. Die Steam-Version wird von selbst gefunden; bei GOG wählen Sie den Ordner des Spiels mit **Browse**. Windows warnt vielleicht, weil das Programm nicht signiert ist: **Weitere Informationen > Trotzdem ausführen**.
3. Das Spiel wie gewohnt starten.

**Steam Deck**
1. Den Einschaltknopf gedrückt halten, zum Desktop wechseln, dieselbe ZIP-Datei herunterladen und entpacken.
2. Im entpackten Ordner **Install on Steam Deck** doppelt anklicken.
3. Das Spiel wie gewohnt starten, im Gaming-Modus oder im Desktop-Modus.

## Sprache einstellen
Vor dem Spiel öffnet sich ein kleines Fenster. Dort auf **Settings** klicken und unten rechts bei **Game language** „Deutsch“ wählen. Danach sind das Spiel, die Seiten der Mod und die Stimmen in den Einsätzen deutsch. Englisch bleiben die Sprache in den Zwischensequenzen und die gesprochenen Ziele, weil die Steam-Version diese Tondateien nur auf Englisch hat. Im Koop kann jeder seine eigene Sprache nehmen.

## Zusammen spielen
**Mit einer Steam-Einladung**
1. Der Host wählt **MULTIPLAYER > ONLINE-KOOP > SPIEL HOSTEN**. Den Einsatz stellt er in der Zeile **SPIEL** ein. In der Zeile **EINLADEN** wählt er einen Freund und drückt Eingabe, für jeden weiteren Freund noch einmal.
2. Die Freunde nehmen die Einladung im Steam-Chat an, am besten im Hauptmenü des Spiels.
3. Jeder Freund stellt **BEREIT** auf **JA**.
4. Der Host drückt **SPIEL STARTEN**.

**Im Heimnetz (LAN) oder über eine IP-Adresse**
1. Der Host hostet wie oben und nennt den Freunden seine Adresse. Welche das ist, hängt davon ab, wie Sie spielen:
   - **Im selben Heimnetz:** die Adresse, die das Spiel in der Zeile **SPIEL** unter **IHRE ADRESSE** zeigt.
   - **Über das Internet mit einem VPN-Programm** wie Radmin VPN, Tailscale oder ZeroTier (am einfachsten): die Adresse, die das VPN-Programm für den PC des Hosts zeigt. Alle treten darin demselben Netzwerk bei.
   - **Über das Internet ohne VPN:** die öffentliche IP-Adresse des Hosts (im Internet nach „what is my IP“ suchen). Der Host muss außerdem den UDP-Port 41700 im Router an seinen PC weiterleiten.
2. Die Freunde wählen **SPIEL BEITRETEN**, geben die Adresse ein (oder Strg+V) und drücken **VERBINDEN**.
3. Fragt Windows nach der Firewall, private Netzwerke erlauben.
4. Jeder Freund stellt **BEREIT** auf **JA**, und der Host drückt **SPIEL STARTEN**.

Geben Sie Ihre Adresse nur Leuten, denen Sie vertrauen. Am sichersten ist es, nur Spielen von Leuten beizutreten, denen Sie vertrauen, auch über Steam: Der PC des Hosts bestimmt mit, was in Ihrem Spiel geschieht. Unter **SPIEL SUCHEN** können auch Unbekannte hosten.

## Allein spielen
**EINZELSPIELER > EIGENE KAMPAGNEN > KAMPAGNE MIT FAHRZEUGEN** enthält alle 15 Einsätze mit den Fahrzeugen, den Panzern mit Maussteuerung und der Sandbox.

| Taste | Wirkung |
|---|---|
| F5 | Trainer: Fahrzeuge rufen, Cheats, Panzer, Einsätze |
| F6 | Freie Kamera; F5 öffnet dann die Sandbox |
| F7 | Ausrüstung des Trupps ändern |
| M | Minikarte zoomen |
| X (halten) | Im Zielfernrohr die Luft anhalten |
| F11 | Bildrate, im Koop auch der Ping |

Mit dem Controller: View (Share) halten und Steuerkreuz nach oben öffnet den Trainer.

## Gut zu wissen
- Im Online-Koop kann man **nicht speichern**. Der Host kann aber jeden Einsatz wählen.
- Es spielen bis zu vier Leute online (Einsatz 1 und 2: nur zwei). Freunde können in einen laufenden Einsatz einsteigen, auch wer herausgefallen ist. Geht einer, spielen die anderen weiter. Zu dritt wurde schon gespielt, mit vier echten Spielern hat es noch niemand ausprobiert.
- Neu in 0.6.0: Acht Tarnuniformen für SAS und Delta, **MEDIKITS** (0 bis 20 je Soldat) und **AUSRÜSTUNG** (Nachtsichtgerät, Fernglas) auf dem Ausrüstungsbildschirm. Die **TAGESZEIT** ist jetzt in jedem Einsatz ein Schieberegler. Neuer Cheat: **MAXIMALE ERFAHRUNG**. Zielen und Kamera bleiben an Wänden nicht mehr hängen, und online hakt der Blick nicht mehr, wenn man schnell nach oben und unten schaut. Panzerschützen werden von ihren eigenen Schüssen nicht mehr geblendet. Unter Windows schließt sich das Spiel jetzt ganz.
- Neu in 0.5.1: Der Einsatz steht still, solange Sie Ihre Ausrüstung wählen. Vorher lief er dahinter weiter, und Gegner konnten Ihren Trupp treffen. Der neue Reiter **AUSRÜSTUNGEN** hat fünf Plätze zum Speichern und die **STANDARDAUSRÜSTUNG** des Einsatzes. Und nach dem letzten Einsatz stürzt das Spiel im Online-Koop nicht mehr ab.
- Neu in 0.5.0: Zwei schwerere Stufen, **EXTREM** und **HARDCORE** (ohne Anzeigen für Leben und Karte). **SPIEL SUCHEN** zeigt eine Liste offener Koop-Spiele; der Host legt mit **WER BEITRETEN KANN** fest, ob nur eingeladene Spieler, Freunde oder alle hineinkommen, und kann Spieler auch im Einsatz entfernen (Esc). Neuer Cheat: unzerstörbare Fahrzeuge. Der Beitritt über die Liste wurde noch nicht zwischen zwei echten Steam-Konten ausprobiert.
- Neu in 0.4.2: Auf dem PC eines Spielers vergaß der Launcher bei jedem Start seine Einstellungen, auch die Sprache. Sie werden jetzt zusätzlich an einem zweiten Ort gespeichert. Falls es trotzdem noch passiert, sagen Sie uns bitte Bescheid. Der Launcher bleibt außerdem nicht mehr vor allen anderen Fenstern.
- Neu in 0.4.1: Gegner sind im Koop, online und im geteilten Bildschirm, wie im Einzelspieler. Im Original bemerkten sie einen schneller und warfen Granaten genauer, je mehr Spieler dabei waren.
- Neu in 0.4.0: Das Sichtfeld lässt sich für Soldaten und Fahrzeuge einstellen (**OPTIONEN > STEUERUNG > SICHTFELD**). Wer sich online die Ziele ansieht, hält das Spiel nicht mehr für alle an. Ein langsamer PC oder eine Begrenzung der Bildrate bremst die anderen nicht mehr: Nur dieser Spieler sieht weniger Bilder. Der Land Rover hat vorn ein eigenes Maschinengewehr und hinten die Milan mit eigenem Platz. Wer möchte, kann das HD-Paket dazunehmen (ein eigener Download mit zwei Mods, 620 MB: [Herunterladen](https://drive.google.com/file/d/1Pv3amrC6LxfE2DWo_HbTwP_-g4iThkoj/view?usp=sharing)): in den Spielordner entpacken, ein- und ausschalten unter **MODS**. **HD Textures** bringt schärfere Bilder, im Koop entscheidet jeder selbst. **HD Models + Enhancements** bringt neue Modelle, bisher den M1A1 Abrams und das .50-MG; im Koop muss es bei allen an sein oder bei keinem. Unter **F5 > CHEATS > Granaten-Flugbahn** zeigt eine Linie, wo eine Granate landet, solange Sie Feuer halten; beim Loslassen fliegt sie dorthin. Fahrzeuge haben wählbare Anstriche (F5), der Launcher ist neu und gut mit dem Controller zu bedienen, A / Kreuz (Enter) überspringt, B / Kreis (Esc) geht nur zurück. Eine neue Kampagne fragt wieder nach SAS oder US Delta Force. Cheats, Fahrzeuge und freie Kamera kann online nur der Host benutzen, bis er sie für alle freigibt (**F5 > CHEATS > Cheats für**). In Einsatz 8 bekommt der SAS seinen Land Rover.
- Vor einer längeren Unterbrechung Esc (Start) drücken: In der Pause wartet das Spiel beliebig lange auf die anderen, auch wenn ein Steam Deck schläft. Ohne Pause ist man nach 10 Sekunden ohne Verbindung aus dem Spiel.
- Geteilter Bildschirm und Versus sind mit dieser Mod nicht getestet.

## Ein Problem melden
Bitte [ein Issue öffnen](../../issues), gern auf Deutsch: welcher Einsatz, was passiert ist, und dazu `DesertStormFix.log` aus dem Ordner des Spiels (im Koop von allen PCs). Sehen Sie die Datei vorher durch, sie kann Steam-Namen und Netzwerkadressen enthalten. Klappt die Installation nicht, sagt das Setup warum und speichert `CDS-setup-log.txt` neben sich: Bitte diese Datei schicken.

## Virenwarnungen
Manche Virenscanner melden das Setup. Wir halten das für Fehlalarme: Das Programm ist neu, nicht signiert und ändert ein paar Bytes der Spieldatei. Einzelheiten stehen in der [englischen Fassung](README.md#antivirus-warnings). Schalten Sie Ihren Virenschutz dafür bitte nicht ab. Wenn Sie ein ungutes Gefühl haben, lassen Sie es einfach.

## Entfernen
Das Setup noch einmal starten und **Remove the mod** drücken, auf dem Steam Deck **Remove from Steam Deck**. Das Spiel ist dann wieder wie vorher, Ihre Spielstände bleiben.

## Wer es gemacht hat
Aufgebaut auf DesertStormFix und PivotalModKit von eSKylezZ. Alle Beteiligten und Lizenzen: [CREDITS.md](CREDITS.md). Conflict: Desert Storm gehört seinen Eigentümern; dieses Projekt steht in keiner Verbindung zu ihnen oder zu Valve.

**Mit KI gemacht:** Der eigene Code, die Tests und die Texte dieser Mod stammen von einer KI (Claude von Anthropic), geleitet, im Spiel getestet und geprüft von einem Menschen.
