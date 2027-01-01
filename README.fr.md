# CDS Enhancement Project

[![Discord: rejoindre le serveur](https://img.shields.io/badge/Discord-rejoindre%20le%20serveur-5865F2?logo=discord&logoColor=white)](https://discord.gg/nyTPv7aUPQ) pour vos questions et pour signaler des bugs, si vous préférez ne pas écrire sur GitHub (en anglais).

**Améliorations et coopération en ligne pour *Conflict: Desert Storm* (2002) : jouez la campagne en ligne avec un à trois amis, chacun sur son PC ou son Steam Deck, ou seul avec des chars, des véhicules, un bac à sable et de meilleurs graphismes.** Le projet s'appelait auparavant CDS Online Co-op.

Cette page est la version courte en français. Elle a été traduite par une IA et n'a pas encore été relue par une personne de langue française : vos corrections sont les bienvenues. La version complète est en anglais : [README.md](README.md) et [INSTRUCTIONS.md](INSTRUCTIONS.md).

C'est un mod de fans, non officiel et inachevé. Attendez-vous à des bugs.

## Ce qu'il vous faut
- Votre propre exemplaire de Conflict: Desert Storm, **version Steam ou GOG**. Aucun fichier du jeu n'est fourni.
- Pour la coopération, deux à quatre personnes qui possèdent toutes le jeu et ont la même version du mod.

Le mod n'a été testé que sous Windows 11 et sur un Steam Deck. En coopération en ligne, 13 des 15 missions ont été terminées jusqu'ici (toutes sauf 11A et 11B), dont 11 à trois joueurs. L'état de chaque mission est sur GitHub, dans la [feuille de route](ROADMAP.md) (en anglais). La version GOG fonctionne chez un joueur, mais nous ne l'avons pas nous-mêmes. **Les autres versions du jeu ne sont pas testées.** Si l'installateur ne reconnaît pas votre jeu, il le dit et ne change rien. Pas besoin d'une version française : les textes et les voix des missions se trouvent déjà dans la version Steam.

## Installer
La version actuelle est la **0.6.0 beta**, marquée « Latest » sous [Releases](../../releases). Elle est plus récente que la 0.26 : les versions ont maintenant trois nombres. Tous ceux qui jouent ensemble ont besoin de la 0.6.0.

**Windows**
1. Téléchargez le fichier ZIP et décompressez-le.
2. Fermez le jeu, lancez `DesertStormModSetup.exe` et cliquez sur **Install**. La version Steam est trouvée toute seule ; pour GOG, choisissez le dossier du jeu avec **Browse**. Windows peut afficher un avertissement, car le programme n'est pas signé : **Informations complémentaires > Exécuter quand même**.
3. Lancez le jeu comme d'habitude.

**Steam Deck**
1. Maintenez le bouton d'alimentation, passez au bureau, téléchargez le même ZIP et décompressez-le.
2. Double-cliquez sur **Install on Steam Deck** dans le dossier.
3. Lancez le jeu comme d'habitude, en mode Jeu ou en mode Bureau.

## Choisir la langue
Une petite fenêtre s'ouvre avant le jeu. Cliquez sur **Settings**, puis choisissez « Français » en bas à droite, à la ligne **Game language**. Le jeu, les pages du mod et les voix des missions sont alors en français. Les dialogues des cinématiques et les objectifs parlés restent en anglais, car la version Steam n'a ces sons qu'en anglais. En coopération, chacun peut garder sa langue.

## Jouer ensemble
**Avec une invitation Steam**
1. L'hôte choisit **MULTIJOUEURS > COOPERATION EN LIGNE > HEBERGER UNE PARTIE**. La mission se règle à la ligne **PARTIE**. À la ligne **INVITER**, il choisit un ami et appuie sur Entrée, puis recommence pour chaque ami.
2. Les amis acceptent l'invitation dans le chat de Steam, de préférence depuis le menu principal du jeu.
3. Chaque ami met **PRET** sur **OUI**.
4. L'hôte choisit **LANCER LA PARTIE**.

**Sur le réseau local (LAN) ou par adresse IP**
1. L'hôte héberge comme ci-dessus et donne son adresse à ses amis. Laquelle ? Cela dépend de votre façon de jouer :
   - **Sur le même réseau local :** celle que le jeu affiche à la ligne **PARTIE**, sous **VOTRE ADRESSE**.
   - **Par Internet avec un programme VPN** comme Radmin VPN, Tailscale ou ZeroTier (le plus simple) : celle que le programme VPN affiche pour le PC de l'hôte. Tout le monde y rejoint le même réseau.
   - **Par Internet sans VPN :** l'adresse IP publique de l'hôte (cherchez « what is my IP » sur Internet). L'hôte doit aussi rediriger le port UDP 41700 de son routeur vers son PC.
2. Les amis choisissent **REJOINDRE UNE PARTIE**, tapent cette adresse (ou Ctrl+V) et choisissent **CONNEXION**.
3. Si Windows pose une question sur le pare-feu, autorisez les réseaux privés.
4. Chaque ami met **PRET** sur **OUI**, puis l'hôte choisit **LANCER LA PARTIE**.

Ne donnez votre adresse qu'à des personnes de confiance. Le plus sûr est de ne rejoindre que des personnes de confiance, même par Steam : le PC de l'hôte décide en partie de ce qui se passe dans votre jeu. Sous **TROUVER UNE PARTIE**, l'hôte peut être un inconnu.

## Jouer seul
**UN JOUEUR > CAMPAGNES PERSONNALISEES > CAMPAGNE AVEC VEHICULES** contient les 15 missions avec les véhicules, les chars dirigés à la souris et le bac à sable.

| Touche | Effet |
|---|---|
| F5 | Trainer : appeler des véhicules, triches, char, missions |
| F6 | Caméra libre ; F5 ouvre alors le bac à sable |
| F7 | Changer l'équipement de l'escouade |
| M | Zoom de la mini-carte |
| X (maintenir) | Retenir sa respiration dans la lunette |
| F11 | Images par seconde, et le ping en coopération |

À la manette : maintenez View (Share) et appuyez sur la croix vers le haut pour ouvrir le trainer.

## Bon à savoir
- **Pas de sauvegarde** en coopération en ligne. L'hôte peut toutefois choisir n'importe quelle mission.
- Jusqu'à quatre joueurs en ligne (missions 1 et 2 : deux seulement). On peut rejoindre une mission en cours, aussi après une déconnexion. Si quelqu'un part, les autres continuent. On y a déjà joué à trois ; personne n'a encore essayé à quatre vrais joueurs.
- Nouveau dans la 0.6.0 : huit tenues de camouflage pour le SAS et la Delta, **KITS DE SOINS** (0 à 20 par soldat) et **ÉQUIPEMENT** (vision nocturne, jumelles) sur l'écran d'équipement. L'**HEURE DE LA JOURNEE** est maintenant un curseur, dans toutes les missions. Nouvelle triche : **EXPERIENCE MAXIMALE**. La visée et la caméra ne se bloquent plus près des murs, et en ligne la vue ne se coince plus quand on regarde vite en haut et en bas. Les tireurs des chars ne sont plus aveuglés par leurs propres tirs. Sous Windows, le jeu se ferme maintenant complètement.
- Nouveau dans la 0.5.1 : la mission s'arrête pendant que vous choisissez votre équipement. Avant, elle continuait derrière l'écran et les ennemis pouvaient toucher votre escouade. Le nouvel onglet **EQUIPEMENTS** a cinq emplacements de sauvegarde et l'**EQUIPEMENT NORMAL** de la mission. Et le jeu ne plante plus après la dernière mission en coopération en ligne.
- Nouveau dans la 0.5.0 : deux difficultés de plus, **EXTREME** et **HARDCORE** (sans affichage de la santé ni de la carte). **TROUVER UNE PARTIE** montre une liste des parties ouvertes ; avec **QUI PEUT REJOINDRE**, l'hôte choisit entre joueurs invités, amis ou tout le monde, et il peut retirer un joueur même pendant une mission (Échap). Nouvelle triche : véhicules invincibles. Rejoindre par la liste n'a pas encore été essayé entre deux vrais comptes Steam.
- Nouveau dans la 0.4.2 : sur le PC d'un joueur, le lanceur oubliait ses réglages à chaque démarrage, la langue aussi. Ils sont maintenant enregistrés aussi à un second endroit. Si cela arrive encore, dites-le-nous. Le lanceur ne reste plus au premier plan devant toutes les autres fenêtres.
- Nouveau dans la 0.4.1 : en coopération, en ligne et en écran partagé, les ennemis se comportent comme en solo. Dans le jeu original, plus il y avait de joueurs, plus ils vous remarquaient vite et plus leurs grenades étaient précises.
- Nouveau dans la 0.4.0 : le champ de vision se règle pour les soldats et pour les véhicules (**OPTIONS > COMMANDES > CHAMP DE VISION**). Regarder les objectifs en ligne n'arrête plus la partie pour tout le monde. Un PC lent ou une limite d'images par seconde ne ralentit plus les autres : seul ce joueur voit moins d'images. Le Land Rover a sa propre mitrailleuse à l'avant et le Milan à l'arrière, avec une place pour chacun. Si vous voulez, ajoutez le pack HD (un téléchargement à part avec deux mods, 620 MB: [Télécharger](https://drive.google.com/file/d/1Pv3amrC6LxfE2DWo_HbTwP_-g4iThkoj/view?usp=sharing)) : décompressez-le dans le dossier du jeu, puis activez ou désactivez-les sous **MODS**. **HD Textures** apporte des images plus nettes, en coopération chacun choisit. **HD Models + Enhancements** apporte de nouveaux modèles, pour l'instant le M1A1 Abrams et la mitrailleuse de calibre .50 ; en coopération il doit être activé chez tous ou chez personne. Avec **F5 > CHEATS > Trajectoire des grenades**, une ligne montre où la grenade va tomber tant que vous maintenez le tir ; relâchez pour lancer. Les véhicules ont plusieurs peintures (F5), le launcher est nouveau et pratique à la manette, A / Croix (Entrée) passe les films, B / Rond (Échap) ne fait que revenir. Une nouvelle campagne redemande SAS ou US Delta Force. En ligne, les cheats, les véhicules et la caméra libre sont réservés à l'hôte, tant qu'il ne les ouvre pas à tous (**F5 > CHEATS > Cheats pour**). Dans la mission 8, le SAS reçoit son Land Rover.
- Avant une longue interruption, appuyez sur Échap (Start) : en pause, le jeu attend les autres joueurs aussi longtemps qu'il le faut, même si un Steam Deck est en veille. Sans pause, on quitte la partie après 10 secondes sans connexion.
- L'écran partagé et le mode duel ne sont pas testés avec ce mod.

## Signaler un problème
[Ouvrez une « issue »](../../issues), en français si vous voulez : la mission, ce qui s'est passé, et le fichier `DesertStormFix.log` du dossier du jeu (en coopération, celui de chaque PC). Relisez-le avant de le publier, il peut contenir des noms Steam et des adresses réseau. Si l'installation échoue, l'installateur dit pourquoi et enregistre `CDS-setup-log.txt` à côté de lui : envoyez ce fichier.

## Alertes antivirus
Certains antivirus signalent l'installateur. Nous pensons que ce sont de fausses alertes : le programme est nouveau, non signé, et modifie quelques octets du jeu. Les détails sont dans la [version anglaise](README.md#antivirus-warnings). Ne désactivez pas votre antivirus pour autant. Si vous avez un doute, ne l'installez pas, c'est tout à fait compréhensible.

## Désinstaller
Relancez l'installateur et cliquez sur **Remove the mod** ; sur Steam Deck, **Remove from Steam Deck**. Le jeu redevient comme avant et vos sauvegardes sont conservées.

## Crédits
Basé sur DesertStormFix et PivotalModKit d'eSKylezZ. Tous les auteurs et toutes les licences : [CREDITS.md](CREDITS.md). Conflict: Desert Storm appartient à ses propriétaires ; ce projet n'est lié ni à eux ni à Valve.

**Fait avec une IA :** le code propre à ce mod, ses tests et ses textes ont été écrits par une IA (Claude, d'Anthropic), dirigée par une personne qui a aussi testé le mod en jeu et relu le code.
