# CDS Enhancement Project

[![Discord: dołącz do serwera](https://img.shields.io/badge/Discord-do%C5%82%C4%85cz%20do%20serwera-5865F2?logo=discord&logoColor=white)](https://discord.gg/nyTPv7aUPQ) jeśli masz pytania lub chcesz zgłosić błąd, a nie chcesz pisać na GitHubie (po angielsku).

**Ulepszenia i kooperacja online do *Conflict: Desert Storm* (2002): graj w kampanię online z maksymalnie trzema przyjaciółmi, każdy na swoim PC lub Steam Decku, albo sam, z czołgami, pojazdami, piaskownicą i lepszą grafiką.** Wcześniej projekt nazywał się CDS Online Co-op.

Ta strona to krótka wersja po polsku. Przetłumaczyła ją sztuczna inteligencja i nie sprawdził jej jeszcze nikt, dla kogo polski jest językiem ojczystym: poprawki są mile widziane. Pełna wersja jest po angielsku: [README.md](README.md) i [INSTRUCTIONS.md](INSTRUCTIONS.md).

To nieukończony, nieoficjalny mod fanowski. Spodziewaj się błędów.

## Czego potrzebujesz
- Własnej kopii Conflict: Desert Storm, **w wersji Steam lub GOG**. Mod nie zawiera żadnych plików gry.
- Do kooperacji: od dwóch do czterech osób, które mają grę i tę samą wersję moda.

Mod sprawdzono tylko w Windows 11 i na Steam Decku. W kooperacji online ukończono dotąd 13 z 15 misji (wszystkie oprócz 11A i 11B), w tym 11 we trzech graczy. Stan każdej misji jest na GitHubie, w [planie prac](ROADMAP.md) (po angielsku). Wersja GOG działa u jednego gracza, sami jej nie mamy. **Innych wersji gry nie sprawdzano.** Jeśli instalator nie rozpozna gry, powie o tym i niczego nie zmieni. Polska wersja gry nie jest potrzebna: polskie teksty są już w plikach wersji Steam.

## Instalacja
Aktualna wersja to **0.6.0 beta**, oznaczona „Latest” na stronie [Releases](../../releases). Jest nowsza niż 0.26: wersje mają teraz trzy liczby. Wszyscy, którzy grają razem, potrzebują wersji 0.6.0.

**Windows**
1. Pobierz plik ZIP i rozpakuj go.
2. Zamknij grę, uruchom `DesertStormModSetup.exe` i naciśnij **Install**. Wersja Steam zostanie znaleziona sama; dla GOG wskaż folder gry przyciskiem **Browse**. Windows może ostrzec, że program nie jest podpisany: **Więcej informacji > Uruchom mimo to**.
3. Uruchom grę jak zwykle.

**Steam Deck**
1. Przytrzymaj przycisk zasilania, przejdź do pulpitu, pobierz ten sam plik ZIP i rozpakuj go.
2. Kliknij dwa razy **Install on Steam Deck** w rozpakowanym folderze.
3. Uruchom grę jak zwykle, w trybie gry albo w trybie pulpitu.

## Wybór języka
Przed grą otwiera się małe okno. Naciśnij **Settings** i na dole po prawej, przy **Game language**, wybierz „Polski (tylko teksty)”. Gra i strony moda są wtedy po polsku. Głosy pozostają angielskie, bo gra nie ma polskich nagrań. Czcionka gry nie ma polskich liter, dlatego w grze widać na przykład „l” zamiast „ł”. Część tekstów, których gra nigdy nie przetłumaczyła, dodaliśmy sami. W kooperacji każdy może grać w swoim języku.

## Wspólna gra
**Przez zaproszenie Steam**
1. Gospodarz wybiera **GRA WIELOOSOBOWA > KOOPERACJA ONLINE > ZAŁÓŻ GRĘ**. Misję ustawia się w wierszu **GRA**. W wierszu **ZAPROŚ** wybiera znajomego i naciska Enter, i powtarza to dla każdego znajomego.
2. Znajomi przyjmują zaproszenie w czacie Steam, najlepiej będąc w menu głównym gry.
3. Każdy znajomy ustawia **GOTOWY** na **TAK**.
4. Gospodarz wybiera **ROZPOCZNIJ GRĘ**.

**W sieci domowej (LAN) lub przez adres IP**
1. Gospodarz zakłada grę jak wyżej i podaje znajomym swój adres. Który, zależy od tego, jak gracie:
   - **W tej samej sieci domowej:** ten, który gra pokazuje w wierszu **GRA**, przy **TWÓJ ADRES**.
   - **Przez internet z programem VPN**, takim jak Radmin VPN, Tailscale lub ZeroTier (najłatwiej): ten, który program VPN pokazuje dla komputera gospodarza. Wszyscy dołączają w nim do tej samej sieci.
   - **Przez internet bez VPN:** publiczny adres IP gospodarza (wyszukaj w internecie „what is my IP”). Gospodarz musi też przekierować w routerze port UDP 41700 na swój komputer.
2. Znajomi wybierają **DOŁĄCZ DO GRY**, wpisują ten adres (lub Ctrl+V) i wybierają **POŁĄCZ**.
3. Jeśli Windows zapyta o zaporę, zezwól na sieci prywatne.
4. Każdy znajomy ustawia **GOTOWY** na **TAK**, a gospodarz wybiera **ROZPOCZNIJ GRĘ**.

Podawaj swój adres tylko osobom, którym ufasz. Najbezpieczniej dołączać tylko do osób, którym ufasz, również przez Steam: komputer gospodarza współdecyduje o tym, co dzieje się w twojej grze. W **ZNAJDŹ GRĘ** gospodarzem może być ktoś nieznajomy.

## Gra w pojedynkę
**GRA JEDNOOSOBOWA > WŁASNE KAMPANIE > KAMPANIA Z POJAZDAMI** zawiera wszystkie 15 misji z pojazdami, czołgami celowanymi myszą i piaskownicą.

| Klawisz | Działanie |
|---|---|
| F5 | Trainer: pojazdy, ułatwienia, czołg, misje |
| F6 | Wolna kamera; wtedy F5 otwiera piaskownicę |
| F7 | Zmiana wyposażenia drużyny |
| M | Zoom minimapy |
| X (przytrzymaj) | Wstrzymanie oddechu przy lunecie |
| F11 | Liczba klatek, a w kooperacji także ping |

Na kontrolerze: przytrzymaj View (Share) i naciśnij krzyżak w górę, aby otworzyć trainer.

## Warto wiedzieć
- W kooperacji online **nie można zapisywać gry**. Gospodarz może jednak wybrać dowolną misję.
- Online gra do czterech graczy (misje 1 i 2: tylko dwóch). Do trwającej misji można dołączyć, także po utracie połączenia. Gdy ktoś wyjdzie, pozostali grają dalej. We trzech już grano, ale nikt jeszcze nie sprawdził gry z czterema prawdziwymi graczami.
- Nowość w 0.6.0: osiem mundurów maskujących dla SAS i Delty, **APTECZKI** (od 0 do 20 na żołnierza) i **WYPOSAŻENIE** (noktowizor, lornetka) na ekranie wyposażenia. **PORA DNIA** to teraz suwak, w każdej misji. Nowe ułatwienie: **MAKSYMALNE DOŚWIADCZENIE**. Celowanie i kamera nie blokują się już przy ścianach, a online widok nie zacina się przy szybkim patrzeniu w górę i w dół. Strzelców w czołgach nie oślepiają już własne strzały. W Windows gra zamyka się teraz całkowicie.
- Nowość w 0.5.1: misja stoi w miejscu, gdy wybierasz wyposażenie. Wcześniej toczyła się dalej za ekranem i wrogowie mogli trafić twoją drużynę. Nowa karta **ZESTAWY** ma pięć miejsc do zapisu oraz **DOMYŚLNY ZESTAW** misji. Poza tym w kooperacji online gra nie wyłącza się już z błędem po ostatniej misji.
- Nowość w 0.5.0: dwa trudniejsze poziomy, **EKSTREMALNY** i **HARDCORE** (bez wskaźników zdrowia i mapy). **ZNAJDŹ GRĘ** pokazuje listę otwartych gier; w wierszu **KTO MOŻE DOŁĄCZYĆ** gospodarz wybiera: zaproszeni gracze, znajomi albo wszyscy, i może usunąć gracza także w trakcie misji (Esc). Nowe ułatwienie: niezniszczalne pojazdy. Dołączania z listy nie sprawdzono jeszcze między dwoma prawdziwymi kontami Steam.
- Nowość w 0.4.2: na komputerze jednego z graczy launcher przy każdym uruchomieniu zapominał ustawienia, także język. Teraz są zapisywane również w drugim miejscu. Jeśli to się nadal zdarza, daj nam znać. Launcher nie pozostaje już na wierzchu wszystkich innych okien.
- Nowość w 0.4.1: w kooperacji, online i na podzielonym ekranie, wrogowie zachowują się jak w grze jednoosobowej. W oryginale im więcej było graczy, tym szybciej cię zauważali i tym celniej rzucali granatami.
- Nowość w 0.4.0: pole widzenia można ustawić osobno dla żołnierzy i pojazdów (**OPCJE > STEROWANIE > POLE WIDZENIA**). Podgląd celów w grze online nie zatrzymuje już gry wszystkim. Wolny komputer albo limit klatek nie spowalnia już pozostałych: tylko ten gracz widzi mniej obrazów. Land Rover ma z przodu własny karabin maszynowy, a z tyłu wyrzutnię Milan, każde z osobnym miejscem. Jeśli chcesz, dodaj paczkę HD (osobny plik do pobrania z dwoma modami, 620 MB: [Pobierz](https://drive.google.com/file/d/1Pv3amrC6LxfE2DWo_HbTwP_-g4iThkoj/view?usp=sharing)): rozpakuj ją do folderu gry, a włączysz je i wyłączysz w **MODY**. **HD Textures** daje ostrzejsze obrazy, w kooperacji każdy decyduje sam. **HD Models + Enhancements** daje nowe modele, na razie M1A1 Abrams i karabin maszynowy kalibru .50; w kooperacji musi być włączony u wszystkich albo u nikogo. Opcja **F5 > UŁATWIENIA > Tor lotu granatów** pokazuje linią, gdzie spadnie granat, dopóki trzymasz ogień; puść, by rzucić. Pojazdy mają malowania do wyboru (F5), launcher jest nowy i wygodny na padzie, A / Krzyżyk (Enter) pomija, B / Kółko (Esc) tylko cofa. Nowa kampania znów pyta o SAS albo US Delta Force. Online z ułatwień, pojazdów i wolnej kamery korzysta tylko gospodarz, dopóki nie udostępni ich wszystkim (**F5 > UŁATWIENIA > Ułatwienia dla**). W misji 8 SAS dostaje swojego Land Rovera.
- Przed dłuższą przerwą naciśnij Esc (Start): w pauzie gra czeka na pozostałych tak długo, jak trzeba, nawet gdy któryś Steam Deck jest uśpiony. Bez pauzy wypada się z gry po 10 sekundach bez połączenia.
- Podzielonego ekranu i trybu versus nie sprawdzano z tym modem.

## Zgłaszanie problemów
[Otwórz „issue”](../../issues), może być po polsku: jaka misja, co się stało, oraz plik `DesertStormFix.log` z folderu gry (w kooperacji z każdego komputera). Przejrzyj go przed publikacją, może zawierać nazwy ze Steam i adresy sieciowe. Jeśli instalacja się nie uda, instalator powie dlaczego i zapisze obok siebie `CDS-setup-log.txt`: wyślij ten plik.

## Ostrzeżenia antywirusa
Niektóre antywirusy oznaczają instalator. Uważamy, że to fałszywe alarmy: program jest nowy, niepodpisany i zmienia kilka bajtów gry. Szczegóły są w [wersji angielskiej](README.md#antivirus-warnings). Nie wyłączaj z tego powodu antywirusa. Jeśli masz wątpliwości, po prostu nie instaluj moda.

## Usuwanie
Uruchom instalator ponownie i naciśnij **Remove the mod**, a na Steam Decku **Remove from Steam Deck**. Gra wróci do poprzedniego stanu, a zapisy gry zostaną.

## Autorzy
Mod powstał na bazie DesertStormFix i PivotalModKit autorstwa eSKylezZ. Wszyscy autorzy i licencje: [CREDITS.md](CREDITS.md). Conflict: Desert Storm należy do swoich właścicieli; ten projekt nie jest związany z nimi ani z Valve.

**Zrobione z użyciem AI:** własny kod tego moda, testy i teksty napisała sztuczna inteligencja (Claude firmy Anthropic), a kierował nią, testował moda w grze i sprawdzał kod człowiek.
