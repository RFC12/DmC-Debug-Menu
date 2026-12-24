# DmC Debug Menu

A cheat and debug menu for **DmC: Devil May Cry** on PC, made for a controller. It is inspired by the Xbox 360 debug menu, opens with **Back + Start**, and uses the developer commands that are still inside the PC game.

![Two clones of Dante fighting four Elite Stygians beside the player](docs/allies.jpg)

[**Download**](https://github.com/RFC12/DmC-Debug-Menu/releases/latest) · [Video](https://github.com/RFC12/DmC-Debug-Menu/releases/download/v1.0/DmC-Debug-Menu-demo.mp4) · [Nexus Mods](https://www.nexusmods.com/dmcdevilmaycry/mods/428) · [En español](#en-español)

## What it does

| Tab | Options |
|---|---|
| **Dante** | Invulnerable, one-hit kills, quadruple damage, infinite Devil Trigger, infinite Overdrive, fill either one |
| **Characters** | Play as any of 13 characters or 20 monsters, with a picture of each, and go back to normal |
| **Allies** | Clones of Dante and Vergil, or any monster, that follow you and fight your enemies. Up to 8 |
| **Time** | Game speed from 0.1x to 3x, freeze everyone else, hide the HUD, field of view, no combat cameras, no hit pause |
| **Enemies** | Spawn any of 20 enemies in front, behind, to a side or all around, up to 8 at once. Make their blows hurt each other, change the enemy of the training room, kill all, stop them from attacking |
| **Arsenal** | Unlock everything, or each weapon on its own |
| **Orbs** | Red and white orbs, upgrade points, gold orbs, more health, more Devil Trigger |
| **Travel** | Training room, any mission, main menu |
| **Scenes** | Skip the scene that is playing, always skip scenes, skip the logos when the game opens |
| **Settings** | 10 languages, Xbox or PlayStation buttons |

## Characters and monsters

![Choosing Vergil in the Characters tab](docs/characters.jpg)

- **Characters:** Dante, white hair, classic, Dark Dante, Neo Dante, Hollow Dante, Vergil and two more of his looks, Kat, Phineas and Mundus in human form. Dante and Vergil fight with their own moves. Those who don't have any (Kat, Phineas and Mundus) fight like Vergil.
- **Without DLC:** Vergil, Kat, Phineas and Mundus also work without Vergil's Downfall. They all use the Vergil from the last fight, with his Yamato and his moves. The costumes and Vergil's other looks do need their DLC, and the menu says which one.
- **Monsters:** you move with the left stick or WASD and attack with the monster's own moves. The main button chains its attacks and each of the others goes straight to one. Many have more moves than buttons: change group to reach all of them. The camera moves back for the big ones.

| Attack | Xbox | PlayStation | Keyboard and mouse |
|---|---|---|---|
| Chain | Y | △ | Left click |
| Second to eighth | B, X, A, RB, LB, RT, LT | ○, □, ✕, R1, L1, R2, L2 | Right click, F, Space, E, Q, R, C |
| Next or previous group of moves | D-pad right / left | D-pad right / left | X / Z |

![Kat with allies, Vergil from the last fight in mission 2, the fight of mission 20 and Phineas](docs/v14.jpg)

If the monster dies, you go back to being Dante. The pictures are read from your own copy of the game while you play. None is included in the download.

## Allies

![Calling two clones of Dante](docs/call.jpg)

Each ally chooses its own target, spreads out from the others, waits for its chance, and comes back to your side afterwards. It works whoever you're playing as, so you can be a monster with two Dantes behind you. Enemies turn on whoever is closest, and the blows count on both sides. Your attacks don't hurt your allies, and theirs don't hurt you.

Calling in enemies, then clearing them all at once:

![Calling in enemies and killing them all](docs/army.gif)

| | |
|---|---|
| ![Dante tab](docs/dante.jpg) | ![Time tab](docs/time.jpg) |
| ![Arsenal tab](docs/arsenal.jpg) | ![Fighting a crowd](docs/fight.gif) |

## Languages

English, Spanish, German, French, Italian, Russian, Brazilian Portuguese, Polish, Dutch and Japanese: the ones the game has on Steam.

![The menu in six languages](docs/languages.jpg)

The menu opens in the language of your game, by itself. It recognizes the text file the game has just loaded by what it says, so it's also right with language mods and with text files replaced by hand. If it can't, it asks Steam, and then Windows. You can choose another one in Settings.

Enemies, weapons, orbs and moves have the names the game uses in each language. The rest was translated with AI assistance and not checked by native speakers. If you see a mistake, open an issue.

## Controls

| | Controller | Keyboard | Mouse |
|---|---|---|---|
| Open or close | Back + Start (Share + Options, Select + Start) | F1 | |
| Move | D-pad or left stick | Arrows or WASD | Pointer or wheel |
| Change tab | LB / RB (L1 / R1) | Q / E | Click the tab |
| Select | A (✕) | Enter | Click |
| Change a value | Left / right | Left / right | Click either side |
| Back | B (○) | Esc | Right click |

The game doesn't receive your input while the menu is open. Button icons follow the controller you connect. A PlayStation controller needs Steam Input or a similar tool, as the game itself does.

## Install

**With the installer:** close the game, run [DmC-Debug-Menu-Setup.exe](https://github.com/RFC12/DmC-Debug-Menu/releases/latest) and choose Install. It finds the game through Steam, doesn't replace files from other mods, and can uninstall too. It isn't signed, so Windows may ask before opening it.

**By hand:** close the game, download the zip and copy its `Binaries` folder into the `DmC Devil May Cry` folder. In Steam: right click DmC > Manage > Browse local files. To uninstall, delete `DmC-Debug-Menu.asi` and `.ini` from `Binaries\Win32`, and `dinput8.dll` if no other mod uses it.

Then play and press Back + Start or F1.

## Your save

Options marked **Saves** change your save for good: weapons, upgrades, orbs and starting a mission. The menu asks you to press twice, and before the first one it copies your save to `Binaries\Win32\DmC-Debug-Menu backups`. It never deletes those copies. If the copy fails, nothing is changed.

![Confirmation before changing the save](docs/save.jpg)

Everything else lasts until you close the game.

## Good to know

- **What was tried in 1.4:** every character and every move of the 20 monsters, one after another, in the training room and again inside mission 2. Also the fight with Vergil in mission 20 as Dante, as Kat and as a monster. This was done on the Japanese package. On the regular one, everything was done in the training room, with and without the DLC. Monsters were tested with the menu's own test tool, keyboard and mouse. The controller uses the same code but nobody has told me yet how it goes.
- **Bosses keep their own rules.** The Vergil of mission 20 blocks nearly everything until he's open, whoever you are.
- **The Wisp from Vergil's Downfall is gone from the list.** Out of its mission it closed the game now and then just by appearing, even without playing as it.
- **Scenes:** skipping was tested with the ones that open mission 2, which are made in real time. Filmed scenes are skipped the same way as the logos, but no mission with one was played.
- **During a scene** you can't change character or call anybody: the menu asks you to wait or skip it. If you're a monster, you become Dante while it lasts.
- **The giants aren't in the list** (Poison, Bob Barbas and Mundus as a demon), and neither is the Imprisoner. They only work in their own arenas, and the last one closed the game.
- **Boss fights** with allies have hardly been tested. Bosses only pay attention to you, although their blows also reach whoever is close.
- **1.0 was tested on both Steam versions of the game**, the regular package and the Japanese one (build 18562629), at 2560x1080. Everything was tried on the Japanese one. On the regular one: opening the menu, going to a mission, giving orbs and spawning. If the menu doesn't recognize your version, it changes nothing.
- It isn't the Xbox 360 menu itself. The interface is new, and no file from the console version is used.
- **Languages:** automatic detection was tested in the game with Spanish and Japanese, and with the text files of all ten outside it. On the game screen, eight were checked: English, Spanish, German, French, Italian, Russian, Portuguese and Japanese.
- **Options that did nothing:** in 1.0 and 1.1, with the game in Japanese, the menu said to start playing first even during a mission. Fixed in 1.2. If it happens to you, update.
- The missions of Vergil's Downfall and unlocking weapons one by one haven't been tested.
- If something fails, open an issue with `Binaries\Win32\DmC-Debug-Menu.log`.

## How it works

The plugin finds Unreal Engine's object and name tables in memory, takes the player controller and calls `ConsoleCommand` with commands such as `God` or `Slomo`, or the game's own functions for characters and enemies, always on the game's own thread. Switches show the game's real state where it can be read, and are set again after a loading screen. The menu is drawn on Direct3D 9 just before each frame is shown.

To build it, install mingw-w64 and run `./build.sh`. It leaves the plugin in `build/`.

## En español

Un menú de trucos y depuración para **DmC: Devil May Cry** en PC, pensado para jugar con mando. Se abre con **Select + Start** o **F1** y usa las órdenes de desarrollo que siguen dentro del juego.

![El menú en español](docs/es.jpg)

**Instalar:** cierra el juego, abre [DmC-Debug-Menu-Setup.exe](https://github.com/RFC12/DmC-Debug-Menu/releases/latest) y elige Instalar. Encuentra el juego solo y también sirve para desinstalar. No está firmado, así que Windows puede preguntarte antes de abrirlo. Si prefieres hacerlo a mano, descarga el zip y copia su carpeta `Binaries` dentro de la carpeta `DmC Devil May Cry`.

- **Idioma:** se abre solo en el idioma de tu juego. Tiene los diez que el juego ofrece en Steam, y también se cambia en Ajustes.
- **Tu partida:** las opciones marcadas «Se guarda» la cambian para siempre. El menú pide confirmación y antes hace una copia en `Binaries\Win32\DmC-Debug-Menu backups`.
- **Personajes:** juega con 13 personajes o 20 monstruos, cada uno con su imagen. Los que no tienen golpes propios pelean como Vergil.
- **Aliados:** clones de Dante y Vergil, o cualquier monstruo, que te siguen y pelean por su cuenta contra tus enemigos.
- **Enemigos:** salen delante, detrás, a un lado o alrededor, también en la sala de entrenamiento, donde además puedes cambiar el enemigo.
- **Escenas:** salta la que se está viendo, sáltalas siempre o quita los logos al abrir el juego.

## Credits

- [Ultimate ASI Loader](https://github.com/ThirteenAG/Ultimate-ASI-Loader) by ThirteenAG (MIT), included in the download.
- Fonts: Barlow Condensed, Big Shoulders Stencil, Roboto Condensed and Noto Sans JP (SIL Open Font License), embedded under other names.
- The code, this text and the design were made with AI assistance. Screenshots are from the real game.

MIT License. This is a fan project, not affiliated with Capcom or Ninja Theory. DmC: Devil May Cry is a trademark of Capcom.
