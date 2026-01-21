# Button Map KUAL extension

A KUAL extension that exposes options in the KUAL GUI menu to enable and disable physical kindle buttons.
It functions as a wrapper of `bin/kbuttonmap`.

# Supported kindle models

- Kindle 4

# Supported kindle buttons

- Left previous page-turn
- Left next page-turn
- Right previous page-turn
- Right next page-turn
- Return/ back
- Keyboard
- Menu
- Home

Note that this list does not include the power/ lock button or central fiveway d-pad.

# Prerequisites for install

1. Kindle is a supported model.
1. Kindle is [jailbroken](https://kindlemodding.org/jailbreaking/index.html).
1. [KUAL](https://www.mobileread.com/forums/showthread.php?t=203326) (kindle unified app launcher) is installed on the kindle.

# Install

1. Access the kindle `/mnt/us/` exposed filesystem (ex. plug into computer with usb cable). If accessing from a computer file explorer, the mounted kindle volume is actually `/mnt/us/` within the kindle OS.
1. Extract `kual-kbuttonmap.tar.gz` and place the extracted `kual-kbuttonmap/` folder within `extensions/`.
1. Eject and disconnect the kindle.

The next time you open KUAL, the new menu options should appear.

# `bin/kbuttonmap`

The underlying compiled c program `kbuttonmap` not only blocks these buttons, but **can also remap them**.

To do so, we need full kindle filesystem access, as with [kossh](https://github.com/guo-yong-zhi/KOSSH). That allows us to run the program like so:

```shell
# from external computer
ssh root@000.000.000 -p 2222

# within kindle, run kbuttonmap with custom keymap file
/mnt/us/extensions/kual-kbuttonmap/bin/kbuttonmap --verbose /mnt/us/kbuttonmap.conf
```

It accepts the following arguments, all optional, which must be provided in the below order.

1. `--verbose`. If present, more logs are printed to the shell.
1. `<config-file>`, default `/mnt/us/kbuttonmap.conf`. Path to config file. If the path does not exist, no custom key maps are defined.
1. `<input-device>`, default `/dev/input/event0`. 

The program resets key maps to defaults, then sets custom key maps according to `<config-file>` if available.

The config file is a newline delimited list of `<scan-code>=<key-code>` entries.
In `kbuttonmap.c`, see `#define SCANCODE_...` for valid scan codes.
See `#define KEYCODE_...` for valid key codes.

To disable a key, set `<key-code>` to `0`.

# Build

Assumes you already have docker installed.

```shell
# creates a docker image container launch script in build/bin/
source prebuild.sh

# compiles kbuttonmap.c to bin/
source build.sh
```

# Package

```shell
# creates compressed .tar at dist/
source pack.sh
```

# References

- [github / kossh ssh server KUAL extension](https://github.com/guo-yong-zhi/KOSSH). Required to access full filesystem (ex. copy library from `/opt/amazon/ebook/lib/Kindle-<version>.jar`).
- [wiki / KUAL latest features](https://wiki.mobileread.com/wiki/KUAL_What%27s_New)
