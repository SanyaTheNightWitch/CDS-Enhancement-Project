# CDS Enhancement Project

[![Discord: unirse al servidor](https://img.shields.io/badge/Discord-unirse%20al%20servidor-5865F2?logo=discord&logoColor=white)](https://discord.gg/nyTPv7aUPQ) para preguntas y para avisar de errores, si prefiere no escribir en GitHub (en inglés).

**Mejoras y cooperativo en línea para *Conflict: Desert Storm* (2002): juega la campaña en línea con hasta tres amigos, cada uno en su PC o Steam Deck, o a solas con tanques, vehículos, sandbox y mejores gráficos.** Antes el proyecto se llamaba CDS Online Co-op.

Esta página es la versión corta en español. La tradujo una IA y todavía no la ha revisado ningún hablante nativo: las correcciones son bienvenidas. La versión completa está en inglés: [README.md](README.md) e [INSTRUCTIONS.md](INSTRUCTIONS.md).

Es un mod de aficionados, no oficial y sin terminar. Cuente con que haya errores.

## Qué necesita
- Su propia copia de Conflict: Desert Storm, la **versión de Steam o la de GOG**. No se incluye ningún archivo del juego.
- Para el cooperativo, de dos a cuatro personas que tengan el juego y la misma versión del mod.

Solo se ha probado en Windows 11 y en una Steam Deck. En el cooperativo en línea se han terminado hasta ahora 13 de las 15 misiones (todas menos la 11A y la 11B), 11 de ellas entre tres jugadores. El estado de cada misión está en GitHub, en la [hoja de ruta](ROADMAP.md) (en inglés). La versión de GOG le funciona a un jugador, pero nosotros no la tenemos. **Otras versiones del juego no están probadas.** Si el instalador no reconoce su copia, lo dice y no cambia nada. No hace falta una versión española: los textos y las voces de las misiones ya están en la versión de Steam.

## Instalar
La versión actual es la **0.6.0 beta**, marcada como «Latest» en [Releases](../../releases). Es más nueva que la 0.26: ahora las versiones tienen tres números. Todos los que jueguen juntos necesitan la 0.6.0.

**Windows**
1. Descargue el archivo ZIP y descomprímalo.
2. Cierre el juego, abra `DesertStormModSetup.exe` y pulse **Install**. La versión de Steam se encuentra sola; con GOG, elija la carpeta del juego con **Browse**. Puede que Windows avise de que el programa no está firmado: **Más información > Ejecutar de todas formas**.
3. Inicie el juego como siempre.

**Steam Deck**
1. Mantenga pulsado el botón de encendido, cambie al escritorio, descargue el mismo ZIP y descomprímalo.
2. Haga doble clic en **Install on Steam Deck** en la carpeta.
3. Inicie el juego como siempre, en el modo Juego o en el modo Escritorio.

## Elegir el idioma
Antes del juego se abre una ventana pequeña. Pulse **Settings** y elija «Español» abajo a la derecha, en **Game language**. A partir de ahí el juego, las páginas del mod y las voces de las misiones están en español. Los diálogos de las escenas de vídeo y los objetivos hablados siguen en inglés, porque la versión de Steam solo tiene esos sonidos en inglés. En el cooperativo cada jugador puede usar su idioma.

## Jugar juntos
**Con una invitación de Steam**
1. El anfitrión elige **MULTIJUGADOR > COOPERATIVO EN LÍNEA > CREAR UNA PARTIDA**. La misión se elige en la fila **JUEGO**. En la fila **INVITAR** elige a un amigo y pulsa Intro, y lo repite para cada amigo.
2. Los amigos aceptan la invitación en el chat de Steam, mejor desde el menú principal del juego.
3. Cada amigo pone **LISTO** en **SÍ**.
4. El anfitrión elige **EMPEZAR LA PARTIDA**.

**En la red de casa (LAN) o por dirección IP**
1. El anfitrión crea la partida como arriba y da su dirección a los amigos. Cuál es depende de cómo jueguen:
   - **En la misma red de casa:** la que muestra el juego en la fila **JUEGO**, en **SU DIRECCIÓN**.
   - **Por Internet con un programa de VPN** como Radmin VPN, Tailscale o ZeroTier (lo más fácil): la que muestra el programa de VPN para el PC del anfitrión. Todos entran ahí en la misma red.
   - **Por Internet sin VPN:** la dirección IP pública del anfitrión (busque «what is my IP» en Internet). Además, el anfitrión tiene que redirigir el puerto UDP 41700 del router a su PC.
2. Los amigos eligen **UNIRSE A UNA PARTIDA**, escriben esa dirección (o Ctrl+V) y eligen **CONECTAR**.
3. Si Windows pregunta por el cortafuegos, permita las redes privadas.
4. Cada amigo pone **LISTO** en **SÍ**, y el anfitrión elige **EMPEZAR LA PARTIDA**.

Dé su dirección solo a personas de confianza. Lo más seguro es unirse solo a personas de confianza, incluso por Steam: el PC del anfitrión decide en parte lo que ocurre en su juego. En **BUSCAR UNA PARTIDA** el anfitrión puede ser un desconocido.

## Jugar solo
**JUGADOR > CAMPAÑAS PERSONALIZADAS > CAMPAÑA CON VEHÍCULOS** tiene las 15 misiones con los vehículos, los tanques que se apuntan con el ratón y el sandbox.

| Tecla | Qué hace |
|---|---|
| F5 | Trainer: llamar vehículos, trampas, tanque, misiones |
| F6 | Cámara libre; con ella, F5 abre el sandbox |
| F7 | Cambiar el equipamiento del pelotón |
| M | Zoom del minimapa |
| X (mantener) | Aguantar la respiración con la mira |
| F11 | Imágenes por segundo, y el ping en cooperativo |

Con mando: mantenga View (Share) y pulse la cruceta hacia arriba para abrir el trainer.

## Conviene saber
- En el cooperativo en línea **no se puede guardar**. El anfitrión puede elegir cualquier misión.
- Hasta cuatro jugadores en línea (misiones 1 y 2: solo dos). Se puede entrar en una misión en curso, también tras una desconexión. Si alguien se va, los demás siguen jugando. Ya se ha jugado con tres personas; con cuatro jugadores reales aún no lo ha probado nadie.
- Nuevo en la 0.6.0: ocho uniformes de camuflaje para el SAS y la Delta, **BOTIQUINES** (de 0 a 20 por soldado) y **EQUIPO** (visión nocturna, prismáticos) en la pantalla de equipamiento. La **HORA DEL DÍA** es ahora un control deslizante en todas las misiones. Nueva trampa: **EXPERIENCIA MÁXIMA**. La puntería y la cámara ya no se atascan junto a las paredes, y en línea la vista ya no se traba al mirar rápido arriba y abajo. A los artilleros de los tanques ya no los ciegan sus propios disparos. En Windows, el juego ahora se cierra del todo.
- Nuevo en la 0.5.1: la misión se detiene mientras elige su equipamiento. Antes seguía detrás de la pantalla y los enemigos podían herir a su pelotón. La nueva pestaña **EQUIPAMIENTOS** tiene cinco ranuras para guardar y el **EQUIPO NORMAL** de la misión. Además, el juego ya no se cierra tras la última misión en el cooperativo en línea.
- Nuevo en la 0.5.0: dos dificultades más, **EXTREMO** y **HARDCORE** (sin indicadores de salud ni mapa). **BUSCAR UNA PARTIDA** muestra una lista de partidas abiertas; con **QUIÉN PUEDE UNIRSE** el anfitrión elige entre jugadores invitados, amigos o todos, y puede quitar a un jugador también durante una misión (Esc). Nueva trampa: vehículos invencibles. Unirse desde la lista aún no se ha probado entre dos cuentas reales de Steam.
- Nuevo en la 0.4.2: en el PC de un jugador, el lanzador olvidaba sus ajustes en cada inicio, también el idioma. Ahora se guardan además en un segundo lugar. Si aún ocurre, avísenos. El lanzador ya no se queda por encima de todas las demás ventanas.
- Nuevo en la 0.4.1: en cooperativo, en línea y a pantalla dividida, los enemigos se comportan como en un jugador. En el juego original, cuantos más jugadores había, antes te descubrían y más precisas eran sus granadas.
- Nuevo en la 0.4.0: el campo de visión se ajusta para los soldados y para los vehículos (**OPCIONES > CONTROLES > CAMPO DE VISIÓN**). Mirar los objetivos en línea ya no detiene la partida para todos. Un PC lento o un límite de imágenes por segundo ya no frena a los demás: solo ese jugador ve menos imágenes. El Land Rover tiene su propia ametralladora delante y el Milan detrás, cada uno con su asiento. Si quieres, añade el paquete HD (una descarga aparte con dos mods, 620 MB: [Descargar](https://drive.google.com/file/d/1Pv3amrC6LxfE2DWo_HbTwP_-g4iThkoj/view?usp=sharing)): descomprímelo en la carpeta del juego y actívalos o desactívalos en **MODS**. **HD Textures** trae imágenes más nítidas; en cooperativo cada uno elige. **HD Models + Enhancements** trae modelos nuevos, por ahora el M1A1 Abrams y la ametralladora de calibre .50; en cooperativo tiene que estar activado para todos o para nadie. Con **F5 > TRAMPAS > Trayectoria de granadas**, una línea muestra dónde caerá la granada mientras mantienes el disparo; suelta para lanzarla. Los vehículos tienen pinturas a elegir (F5), el launcher es nuevo y cómodo con el mando, A / Cruz (Enter) salta y B / Círculo (Esc) solo vuelve atrás. Una campaña nueva vuelve a preguntar SAS o US Delta Force. En línea, las trampas, los vehículos y la cámara libre son solo del anfitrión, hasta que las permita a todos (**F5 > TRAMPAS > Trampas para**). En la misión 8 el SAS recibe su Land Rover.
- Antes de una pausa larga pulse Esc (Start): en pausa el juego espera a los demás todo el tiempo que haga falta, aunque una Steam Deck esté en reposo. Sin pausa, uno sale de la partida tras 10 segundos sin conexión.
- La pantalla dividida y el modo versus no están probados con este mod.

## Avisar de un problema
[Abra un «issue»](../../issues), en español si quiere: la misión, qué ha pasado y el archivo `DesertStormFix.log` de la carpeta del juego (en cooperativo, el de cada PC). Revíselo antes de publicarlo, puede contener nombres de Steam y direcciones de red. Si la instalación falla, el instalador dice por qué y guarda `CDS-setup-log.txt` a su lado: envíe ese archivo.

## Avisos del antivirus
Algunos antivirus señalan el instalador. Creemos que son falsas alarmas: el programa es nuevo, no está firmado y cambia unos bytes del juego. Los detalles están en la [versión inglesa](README.md#antivirus-warnings). No desactive su antivirus por esto. Si no se siente cómodo, no lo instale; es totalmente comprensible.

## Quitar el mod
Abra otra vez el instalador y pulse **Remove the mod**; en Steam Deck, **Remove from Steam Deck**. El juego vuelve a estar como antes y sus partidas guardadas se conservan.

## Créditos
Basado en DesertStormFix y PivotalModKit de eSKylezZ. Todos los autores y licencias: [CREDITS.md](CREDITS.md). Conflict: Desert Storm pertenece a sus propietarios; este proyecto no tiene relación con ellos ni con Valve.

**Hecho con IA:** el código propio de este mod, sus pruebas y sus textos los escribió una IA (Claude, de Anthropic), dirigida por una persona que también probó el mod jugando y revisó el código.
