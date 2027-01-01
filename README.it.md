# CDS Enhancement Project

[![Discord: entra nel server](https://img.shields.io/badge/Discord-entra%20nel%20server-5865F2?logo=discord&logoColor=white)](https://discord.gg/nyTPv7aUPQ) per domande e segnalazioni di bug, se preferisci non scrivere su GitHub (in inglese).

**Miglioramenti e co-op online per *Conflict: Desert Storm* (2002): gioca la campagna online con un massimo di tre amici, ognuno sul proprio PC o Steam Deck, oppure da solo con carri armati, veicoli, sandbox e grafica migliore.** Prima il progetto si chiamava CDS Online Co-op.

Questa pagina è la versione breve in italiano. È stata tradotta da un'IA e nessun madrelingua l'ha ancora controllata: le correzioni sono benvenute. La versione completa è in inglese: [README.md](README.md) e [INSTRUCTIONS.md](INSTRUCTIONS.md).

È una mod amatoriale, non ufficiale e non finita. Aspettati dei bug.

## Che cosa ti serve
- La tua copia di Conflict: Desert Storm, **versione Steam o GOG**. Non è incluso nessun file del gioco.
- Per la cooperativa, da due a quattro persone che possiedono tutte il gioco e hanno la stessa versione della mod.

La mod è stata provata solo su Windows 11 e su uno Steam Deck. In cooperativa online sono state finite finora 13 delle 15 missioni (tutte tranne 11A e 11B), 11 delle quali in tre. Lo stato di ogni missione è su GitHub, nella [tabella di marcia](ROADMAP.md) (in inglese). La versione GOG funziona per un giocatore, ma noi non l'abbiamo. **Le altre versioni del gioco non sono state provate.** Se il programma di installazione non riconosce la tua copia, lo dice e non cambia niente. Non serve una versione italiana: i testi e le voci delle missioni sono già nella versione Steam.

## Installare
La versione attuale è la **0.6.0 beta**, con la scritta "Latest" in [Releases](../../releases). È più nuova della 0.26: ora le versioni hanno tre numeri. Tutti quelli che giocano insieme hanno bisogno della 0.6.0.

**Windows**
1. Scarica il file ZIP ed estrailo.
2. Chiudi il gioco, avvia `DesertStormModSetup.exe` e premi **Install**. La versione Steam viene trovata da sola; per GOG scegli la cartella del gioco con **Browse**. Windows può avvisare che il programma non è firmato: **Ulteriori informazioni > Esegui comunque**.
3. Avvia il gioco come al solito.

**Steam Deck**
1. Tieni premuto il pulsante di accensione, passa al desktop, scarica lo stesso ZIP ed estrailo.
2. Fai doppio clic su **Install on Steam Deck** nella cartella.
3. Avvia il gioco come al solito, in modalità di gioco o in modalità desktop.

## Scegliere la lingua
Prima del gioco si apre una piccola finestra. Premi **Settings** e scegli "Italiano" in basso a destra, alla voce **Game language**. Il gioco, le pagine della mod e le voci delle missioni sono allora in italiano. I dialoghi dei filmati e gli obiettivi parlati restano in inglese, perché la versione Steam ha quei suoni solo in inglese. In cooperativa ognuno può usare la propria lingua.

## Giocare insieme
**Con un invito di Steam**
1. L'host sceglie **MULTIGIOCATORE > COOPERATIVA ONLINE > OSPITA UNA PARTITA**. La missione si sceglie alla riga **GIOCO**. Alla riga **INVITA** sceglie un amico e preme Invio, e ripete per ogni amico.
2. Gli amici accettano l'invito nella chat di Steam, meglio se dal menu principale del gioco.
3. Ogni amico mette **PRONTO** su **SÌ**.
4. L'host sceglie **AVVIA LA PARTITA**.

**Nella rete di casa (LAN) o con un indirizzo IP**
1. L'host ospita come sopra e dà il suo indirizzo agli amici. Quale, dipende da come giocate:
   - **Nella stessa rete di casa:** quello che il gioco mostra alla riga **GIOCO**, sotto **IL TUO INDIRIZZO**.
   - **Via Internet con un programma VPN** come Radmin VPN, Tailscale o ZeroTier (la cosa più semplice): quello che il programma VPN mostra per il PC dell'host. Tutti entrano lì nella stessa rete.
   - **Via Internet senza VPN:** l'indirizzo IP pubblico dell'host (cerca "what is my IP" su Internet). L'host deve anche inoltrare la porta UDP 41700 del router al proprio PC.
2. Gli amici scelgono **UNISCITI A UNA PARTITA**, scrivono quell'indirizzo (o Ctrl+V) e scelgono **CONNETTI**.
3. Se Windows chiede del firewall, consenti le reti private.
4. Ogni amico mette **PRONTO** su **SÌ**, e l'host sceglie **AVVIA LA PARTITA**.

Dai il tuo indirizzo solo a persone di cui ti fidi. La cosa più sicura è entrare solo nelle partite di persone di cui ti fidi, pure tramite Steam: il PC dell'host decide in parte che cosa succede nel tuo gioco. In **TROVA UNA PARTITA** l'host può essere uno sconosciuto.

## Giocare da solo
**GIOCATORE SINGOLO > CAMPAGNE PERSONALIZZATE > CAMPAGNA CON VEICOLI** ha tutte le 15 missioni con i veicoli, i carri che si puntano con il mouse e la sandbox.

| Tasto | Che cosa fa |
|---|---|
| F5 | Trainer: chiamare veicoli, trucchi, carro, missioni |
| F6 | Telecamera libera; con questa F5 apre la sandbox |
| F7 | Cambiare l'equipaggiamento della squadra |
| M | Zoom della minimappa |
| X (tieni premuto) | Trattenere il respiro nel mirino |
| F11 | Fotogrammi al secondo, e il ping in cooperativa |

Con il controller: tieni premuto View (Share) e premi la croce verso l'alto per aprire il trainer.

## Da sapere
- In cooperativa online **non si può salvare**. L'host può però scegliere qualsiasi missione.
- Fino a quattro giocatori online (missioni 1 e 2: solo due). Si può entrare in una missione in corso, anche dopo una disconnessione. Se qualcuno esce, gli altri continuano. In tre si è già giocato; con quattro giocatori veri non l'ha ancora provato nessuno.
- Novità della 0.6.0: otto uniformi mimetiche per SAS e Delta, **KIT MEDICI** (da 0 a 20 per soldato) e **DOTAZIONE** (visore notturno, binocolo) nella schermata dell'equipaggiamento. L'**ORA DEL GIORNO** ora è un cursore, in tutte le missioni. Nuovo trucco: **ESPERIENZA MASSIMA**. La mira e la telecamera non si bloccano più vicino ai muri, e online la visuale non si inceppa più quando guardi in fretta su e giù. Gli artiglieri dei carri non vengono più accecati dai propri colpi. Su Windows il gioco ora si chiude del tutto.
- Novità della 0.5.1: la missione si ferma mentre scegli l'equipaggiamento. Prima continuava dietro la schermata e i nemici potevano colpire la tua squadra. La nuova scheda **EQUIPAGGIAMENTI** ha cinque spazi per salvare e l'**EQUIPAGGIAM. BASE** della missione. Inoltre il gioco non va più in crash dopo l'ultima missione in cooperativa online.
- Novità della 0.5.0: altre due difficoltà, **ESTREMO** e **HARDCORE** (senza indicatori di salute né mappa). **TROVA UNA PARTITA** mostra un elenco delle partite aperte; con **CHI PUÒ UNIRSI** l'host sceglie tra giocatori invitati, amici o tutti, e può rimuovere un giocatore anche durante una missione (Esc). Nuovo trucco: veicoli invincibili. Entrare dall'elenco non è ancora stato provato tra due veri account Steam.
- Novità della 0.4.2: sul PC di un giocatore il launcher dimenticava le impostazioni a ogni avvio, anche la lingua. Ora vengono salvate anche in un secondo posto. Se succede ancora, faccelo sapere. Il launcher non resta più davanti a tutte le altre finestre.
- Novità della 0.4.1: in co-op, online e a schermo diviso, i nemici si comportano come in giocatore singolo. Nel gioco originale, più giocatori c'erano, prima ti notavano e più precise erano le loro granate.
- Novità della 0.4.0: il campo visivo si regola per i soldati e per i veicoli (**OPZIONI > COMANDI > CAMPO VISIVO**). Guardare gli obiettivi online non ferma più la partita per tutti. Un PC lento o un limite di fotogrammi non rallenta più gli altri: solo quel giocatore vede meno immagini. Il Land Rover ha una propria mitragliatrice davanti e il Milan dietro, ognuno con il suo posto. Se vuoi, aggiungi il pacchetto HD (un download a parte con due mod, 620 MB: [Scarica](https://drive.google.com/file/d/1Pv3amrC6LxfE2DWo_HbTwP_-g4iThkoj/view?usp=sharing)): estrailo nella cartella del gioco e attivale o disattivale in **MOD**. **HD Textures** porta immagini più nitide; in co-op ognuno sceglie. **HD Models + Enhancements** porta nuovi modelli, per ora l'M1A1 Abrams e la mitragliatrice calibro .50; in co-op deve essere attiva per tutti o per nessuno. Con **F5 > SEGRETI > Traiettoria granate** una linea mostra dove cadrà la granata finché tieni premuto fuoco; rilascia per lanciarla. I veicoli hanno colori a scelta (F5), il launcher è nuovo e comodo con il controller, A / Croce (Invio) salta, B / Cerchio (Esc) torna solo indietro. Una nuova campagna chiede di nuovo SAS o US Delta Force. Online i trucchi, i veicoli e la camera libera sono solo dell'host, finché non li permette a tutti (**F5 > SEGRETI > Trucchi per**). Nella missione 8 il SAS riceve la sua Land Rover.
- Prima di una lunga interruzione premi Esc (Start): in pausa il gioco aspetta gli altri quanto serve, anche se uno Steam Deck è in standby. Senza pausa, si esce dalla partita dopo 10 secondi senza connessione.
- Lo schermo diviso e la modalità versus non sono stati provati con questa mod.

## Segnalare un problema
[Apri una "issue"](../../issues), anche in italiano: la missione, che cosa è successo e il file `DesertStormFix.log` nella cartella del gioco (in cooperativa, quello di ogni PC). Controllalo prima di pubblicarlo: può contenere nomi di Steam e indirizzi di rete. Se l'installazione non riesce, il programma dice perché e salva `CDS-setup-log.txt` accanto a sé: invia quel file.

## Avvisi dell'antivirus
Alcuni antivirus segnalano il programma di installazione. Crediamo che siano falsi allarmi: è nuovo, non è firmato e cambia qualche byte del gioco. I dettagli sono nella [versione inglese](README.md#antivirus-warnings). Non disattivare l'antivirus per questo. Se non ti senti sicuro, non installarla: va benissimo così.

## Rimuovere la mod
Avvia di nuovo il programma di installazione e premi **Remove the mod**; su Steam Deck, **Remove from Steam Deck**. Il gioco torna com'era e i tuoi salvataggi restano.

## Crediti
Basata su DesertStormFix e PivotalModKit di eSKylezZ. Tutti gli autori e le licenze: [CREDITS.md](CREDITS.md). Conflict: Desert Storm appartiene ai suoi proprietari; questo progetto non è legato a loro né a Valve.

**Fatta con l'IA:** il codice proprio di questa mod, i test e i testi sono stati scritti da un'IA (Claude, di Anthropic), guidata da una persona che ha anche provato la mod giocando e controllato il codice.
