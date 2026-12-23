# DmC Debug Menu

A cheat and debug menu for **DmC: Devil May Cry** on PC, made for a controller. It is inspired by the Xbox 360 debug menu, opens with **Back + Start**, and uses the developer commands that are still inside the PC game.

![Dante next to a crowd of enemies called in from the menu](docs/army.jpg)

[**Download**](https://github.com/RFC12/DmC-Debug-Menu/releases/latest) · [Video](https://github.com/RFC12/DmC-Debug-Menu/releases/download/v1.0/DmC-Debug-Menu-demo.mp4) · [Nexus Mods](https://www.nexusmods.com/dmcdevilmaycry/mods/428) · [En español](#en-español)

## What it does

| Tab | Options |
|---|---|
| **Dante** | Invulnerable, one-hit kills, quadruple damage, infinite Devil Trigger, infinite Overdrive, fill either one |
| **Time** | Game speed from 0.1x to 3x, freeze everyone else, hide the HUD, field of view, no combat cameras, no hit pause |
| **Enemies** | Spawn any of 18 enemies, kill all, stop them from attacking |
| **Arsenal** | Unlock everything, or each weapon on its own |
| **Orbs** | Red and white orbs, upgrade points, gold orbs, more health, more Devil Trigger |
| **Travel** | Training room, any mission, main menu |
| **Settings** | 10 languages, Xbox or PlayStation buttons |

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

- **Enemies need a mission.** The training room doesn't include their data. All 18 were spawned in the mission used for testing, and the menu tells you if one isn't available where you are. Aim the camera at the floor, because that's where they appear.
- **1.0 was tested on both Steam versions of the game**, the regular package and the Japanese one (build 18562629), at 2560x1080. Everything was tried on the Japanese one. On the regular one: opening the menu, going to a mission, giving orbs and spawning. If the menu doesn't recognize your version, it changes nothing.
- It isn't the Xbox 360 menu itself. The interface is new, and no file from the console version is used.
- **Languages:** automatic detection was tested in the game with Spanish and Japanese, and with the text files of all ten outside it. On the game screen, eight were checked: English, Spanish, German, French, Italian, Russian, Portuguese and Japanese.
- **Options that did nothing:** in 1.0 and 1.1, with the game in Japanese, the menu said to start playing first even during a mission. Fixed in 1.2. If it happens to you, update.
- Vergil's Downfall and unlocking weapons one by one haven't been tested.
- If something fails, open an issue with `Binaries\Win32\DmC-Debug-Menu.log`.

## How it works

The plugin finds Unreal Engine's object and name tables in memory, takes the player controller and calls `ConsoleCommand` with commands such as `God`, `SpawnEnemy` or `Slomo`, always on the game's own thread. Switches show the game's real state where it can be read, and are set again after a loading screen. The menu is drawn on Direct3D 9 just before each frame is shown.

To build it, install mingw-w64 and run `./build.sh`. It leaves the plugin in `build/`.

## En español

Un menú de trucos y depuración para **DmC: Devil May Cry** en PC, pensado para jugar con mando. Se abre con **Select + Start** o **F1** y usa las órdenes de desarrollo que siguen dentro del juego.

![El menú en español](docs/es.jpg)

**Instalar:** cierra el juego, abre [DmC-Debug-Menu-Setup.exe](https://github.com/RFC12/DmC-Debug-Menu/releases/latest) y elige Instalar. Encuentra el juego solo y también sirve para desinstalar. No está firmado, así que Windows puede preguntarte antes de abrirlo. Si prefieres hacerlo a mano, descarga el zip y copia su carpeta `Binaries` dentro de la carpeta `DmC Devil May Cry`.

- **Idioma:** se abre solo en el idioma de tu juego. Tiene los diez que el juego ofrece en Steam, y también se cambia en Ajustes.
- **Tu partida:** las opciones marcadas «Se guarda» la cambian para siempre. El menú pide confirmación y antes hace una copia en `Binaries\Win32\DmC-Debug-Menu backups`.
- **Enemigos:** hace falta estar en una misión; la sala de entrenamiento no trae sus datos. Apunta la cámara al suelo.

## Credits

- [Ultimate ASI Loader](https://github.com/ThirteenAG/Ultimate-ASI-Loader) by ThirteenAG (MIT), included in the download.
- Fonts: Barlow Condensed, Big Shoulders Stencil, Roboto Condensed and Noto Sans JP (SIL Open Font License), embedded under other names.
- The code, this text and the design were made with AI assistance. Screenshots are from the real game.

MIT License. This is a fan project, not affiliated with Capcom or Ninja Theory. DmC: Devil May Cry is a trademark of Capcom.
