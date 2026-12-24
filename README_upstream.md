# reVita Extended

An extended and independently maintained fork of [reVita](https://github.com/MERLev/reVita), an input-remapping plugin for PlayStation Vita and PlayStation TV.

reVita Extended preserves the original plugin and its existing functionality while adding some new features I missed while playing and using the plugin myself. Check out below for more info!

The original reVita was developed by [MERLev](https://github.com/MERLev/reVita) as a continuation and kernel-plugin rewrite of [Rinnegatamante's remaPSV](https://github.com/Rinnegatamante/remaPSV).

> [!IMPORTANT]
> This is an unofficial fork of reVita. It is not an official release by MERLev.
>
> For problems involving features introduced by this fork, please use this repository's [issue tracker](../../issues).
>
> Also, AI usage in this project was limited to code analysis and bug diagnosis/fixing.

## Original reVita functionality

reVita Extended retains the functionality provided by the original project, including:

### Input remapping

* Buttons (combos too)
* Analog sticks
* Back and front touch zones
* Gyroscope movements

### Emulate

* Buttons (combos too)
* Analog sticks
* Touch presses and swipes

### Modifiers

* Sticky Buttons
* Turbo buttons

### System actions

* Reboot
* Sleep
* Power off
* Display off
* Kill current application
* Brightness control
* Savegames backup/restore

### Additional functionality

* Swap touchpads
* Display native and emulated touch pointers
* Disable Gyro's deadband for better sensivity
* Virtual DS4 controller
* External controllers support
* Per-game (in Adrenaline too) and global profiles
* Themes

## Extended features

These are the new featurs that were implemented  in this fork to power up your customization.

### Release-triggered remaps

All original triggers (except for gyroscope) now can be "release variant".
This will trigger when the button is actually released rather than pressed. For most emu actions (such as touch or button pressing), this will be sent to the game for about one frame. For touch swipe actions, it will perform the whole swipe animation!

### Wait-for-free swipes

If you got multiple remaps assigned to swipe actions, things can get messy  if you trigger them all at once. This feature  will ensure the Swipe Touch Emu Action waits for any other swipe emu that reVita triggered before will be concluded first. This is specially useful with the release trigger since you can have two swipe actions on press and on release, and the release action can be set to actually wait for the former to finish.

### Compound triggers

Owners of L2/R2 grips, you can now use the back touch together buttons.
In fact, now you can pretty much combo any kind of triggers. If you want  the gyroscope to be only enabled while holding another button, now you can do it.

### Display icons

A whole new emu section is available: Icons!
If you have multiple touch emulations to different zones, you can now configure to show little buttons on the screen, so you can place visual queues on your screen.
You can also configure other triggers to delete them.

### Limitations

* Compound triggers are limited to five clauses per rule.
* A queued swipe may be discarded when its timeout expires. The timeout can be set in the **settings** menu.

## Installation

Download the files from the [latest release](../../releases/latest).

- Copy **ioplus.skprx** to **ur0:/tai** folder, add **ioplus.skprx** into your **ur0:/config.txt** config file under ***KERNEL*** section.
- Copy **reVita.skprx** to **ur0:/tai** folder, add **reVita.skprx** into your **ur0:/config.txt** config file under ***KERNEL*** section. Should be installed **before** ***ds34vita***/***ds4touch*** in tai config.
- [Optional, to get Gyro support] Copy **reVitaMotion.suprx** to **ur0:/tai** folder, add **reVitaMotion.suprx** into your **ur0:/config.txt** config file under ***MAIN*** section.

Reboot the system after modifying `config.txt`.

> [!WARNING]
> If you ever have any problem booting up your vita after installing it, just power off your vita and power it on again while holding L button. This will disable all plugins and should start your vita just fine so you can undo anything you did to your **config.txt**.

## Updating from the original reVita

Before installing reVita Extended:

1. Back up `ur0:tai/config.txt`.
2. Back up your reVita profiles and configuration.
3. Replace the existing `reVita.skprx` with the extended build.
4. Replace `reVitaMotion.suprx` when the release includes an updated motion module.
5. Verify that reVita is loaded in the correct plugin order.
6. Reboot the system.

## Usage

Open the reVita menu using:

```text
START + SQUARE
```

From the menu, you can create or modify remap rules, manage profiles and configure plugin behavior.

### Configuring a compound trigger

1. Create or edit a remap rule.
2. Enable **Set extra trigger after this**.
3. Configure your trigger normally.
4. After you finish, you will be prompted to select another trigger.
5. Repeat as needed, up to five clauses.
6. If you dont want to add any more, just leave **Set extra trigger after this** to **Off**.

### Triggering on release

Right  before selecting a rule, just press **SQUARE**.

## Compatibility

The original reVita supports system software versions:

* 3.60
* 3.65

Also, compatibility from the original code is retained, including:

- **[X1Vita](https://github.com/Ibrahim778/X1Vita)** - full compatibility.
- **[MiniVitaTV](https://github.com/TheOfficialFloW/MiniVitaTV)** - full compatibility.
- **[ds34vita](https://github.com/MERLev/ds34vita)** - full compatibility. Should be installed **after** reVita in tai config.
- **[ds4touch](https://github.com/MERLev/ds4Touch)** - full compatibility. Should be installed **after** reVita in tai config.
- **[ds3vita](https://github.com/xerpi/ds3vita)** and **[ds4vita](https://github.com/xerpi/ds4vita)** - partial compatibility, use **[ds34vita](https://github.com/MERLev/ds34vita)** instead to get full support.
- **[DSMotion](https://github.com/OperationNT414C/DSMotion)** - not compatible, use **[DS34Motion](https://github.com/MERLev/DS34Motion)** instead to get full support.

### Compatibility with Apps

- Adrenaline - to get UI working, you need to change **Adrenaline Settings -> Graphics Filtering** to anything else **except** original.
- In some of hombrews and PSP/PS1 games GUI won't work - use **Shared profile** method for them. [[How To]](#known-issues).

## Known issues

- Menu not opening in Adrenaline
  - Change **Adrenaline Settings -> Graphics Filtering** to anything else **except** original.
- Menu not opening
  - Minimise app
  - Setup config you need while on LiveArea
  - Save it as Shared profile (Profile > Profile management > Save as Shared)
  - Go back to the game
  - Press **START**+**CROSS**(configurable under Settings > Hotkeys) to import Shared profile.
- "Buy more RAM" error popup on menu open - means there is not enough RAM for plugin to initialise it's menu. Seems to be caused by usage of other heavy plugins, especially ucdc and PSVShell.
- Crash, when closing the menu
  - update reVita and ds34vita to latest versions (from github) 

## Building

- Set up [VitaSDK](https://vitasdk.org/).
- Make install **[ds34vita](https://github.com/MERLev/ds34vita)**.
- Make install **[DS34Motion](https://github.com/MERLev/DS34Motion)**
- Make install kernel module
```bash
cd reVita
mkdir build
cd build
cmake ..
make install
```
- Make motion module
```bash
cd reVitaMotion
mkdir build
cd build
cmake ..
make
```

## Credits

### Original project

reVita Extended is based on [MERLev/reVita](https://github.com/MERLev/reVita).

The original project credits the following people and communities:

* [MERLev](https://github.com/MERLev) — original reVita author and maintainer
* [Rinnegatamante](https://github.com/Rinnegatamante) — remaPSV author and contributor
* [bosshunter](https://github.com/bosshunter) — testing and ideas
* [spectreseven1138](https://github.com/spectreseven1138) — secondary profile implementation
* [S1ngyy](https://github.com/S1ngyy) — analog and gyroscope support
* [pablojrl123](https://github.com/pablojrl123) — customizable activation buttons
* [Bythos](https://github.com/bythos14) — reversing, libk fixes, and general assistance
* [ellipticaldoor](https://github.com/ellipticaldoor) — testing
* [teakhanirons](https://github.com/teakhanirons) — assistance and advice
* [Princess-of-Sleeping](https://github.com/Princess-of-Sleeping) — reversing assistance
* Derpy (Cassie) — testing and PS TV configurations
* W0lfwang — testing
* [TheIronUniverse](https://github.com/TheIronUniverse) — testing
* mantixero — PS4Link testing
* [MightySashiman](https://github.com/mightysashiman) — testing
* Kiiro Yakumo — PS4Link testing
* Nino1026 — testing
* Vita Nuova community
* HENkaku community

See the [upstream README](https://github.com/MERLev/reVita/blob/master/README.md) for the original and authoritative credits list.

### Reused projects

* [reVita](https://github.com/MERLev/reVita)
* [remaPSV](https://github.com/Rinnegatamante/remaPSV)
* [PSVshell](https://github.com/Electry/PSVshell)
* [VitaShell](https://github.com/TheOfficialFloW/VitaShell)
* [DSMotion](https://github.com/OperationNT414C/DSMotion)
* [BetterTrackPlug](https://github.com/fmudanyali/BetterTrackPlug)
