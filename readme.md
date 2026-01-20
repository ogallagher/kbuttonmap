# Button Map KUAL extension.

Compile a cli command that is accessible from the KUAL menu.

# Project settings

- App name: Button Map
- Package: com.nom.ButtonMap
- Vendor: Owen Gallagher
- Version: 0.1.0
- Minimum firmware: 1.4.1
- Target devices: Kindle 4 (black) and later if compatible

# Kindle environment

```shell
cat /etc/version.txt
```

```txt
System Software Version: 001-H303_yoshi-354363
Thu May 30 11:05:42 UTC 2019
```

## Java version

```shell
/usr/java/bin/cvm -version
```

```txt
Product: Sun CDC Java Embedded Client phoneme_advanced-Core-1.3-b03 A2Z-SOW2-CR2-20100225-b01 (built on 30/May/2019 10:56 UTC)µ
Profile: Personal Basis Profile (Security Optional Package) 1.1.2 (Specification 1.1.2)
JVM:      phoneme_advanced-Core-1.3-b03 A2Z-SOW2-CR2-20100225-b01 (mixed mode)
```

## Input devices

```shell
cat /proc/bus/input/devices
```

```txt
I: Bus=0019 Vendor=0000 Product=0000 Version=0000
N: Name="tequila-keypad"
P: Phys=
S: Sysfs=/devices/platform/tequila-keypad/input/input1
U: Uniq=
H: Handlers=kbd event0 
B: EV=13
B: KEY=2 80000000 40000800 2140 0 0 20000000
B: MSC=10
  /dev/input/event0

I: Bus=0019 Vendor=0000 Product=0000 Version=0000
N: Name="fiveway"
P: Phys=
S: Sysfs=/devices/virtual/input/input2
U: Uniq=
H: Handlers=kbd event1 
B: EV=3
B: KEY=4 0 0 1680 0 0 0
  /dev/input/event1

I: Bus=0019 Vendor=0000 Product=0000 Version=0000
N: Name="volume"
P: Phys=
S: Sysfs=/devices/virtual/input/input3
U: Uniq=
H: Handlers=kbd event2 
B: EV=3
B: KEY=c0000 0 0 0
```

### `tequila-keypad`

```shell
# view input events for device 0 "tequila-keypad"
evtest /dev/input/event0
```

```txt
Input driver version is 1.0.0
Input device ID: bus 0x19 vendor 0x0 product 0x0 version 0x0
Input device name: "tequila-keypad"
Supported events:
  Event type 0 (Sync)
  Event type 1 (Key)
    Event code 0 (Reserved)
    Event code 29 (LeftControl)
    Event code 102 (Home)
    Event code 109 (PageDown)
    Event code 139 (Menu)
    Event code 158 (Back)
    Event code 191 (F21)
    Event code 193 (F23)
  Event type 4 (Misc)
    Event code 4 (ScanCode)
```

```txt
# left page-prev
Event: time 1768760694.701156, type 4 (Misc), code 4 (ScanCode), value 04
Event: time 1768760694.701297, type 1 (Key), code 193 (F23), value 1

Event: time 1768760694.847476, type 4 (Misc), code 4 (ScanCode), value 04
Event: time 1768760694.847499, type 1 (Key), code 193 (F23), value 0

# left page-next
Event: time 1768760840.249503, type 4 (Misc), code 4 (ScanCode), value 05
Event: time 1768760840.249645, type 1 (Key), code 104 (PageUp), value 1

Event: time 1768760840.270602, type 4 (Misc), code 4 (ScanCode), value 05
Event: time 1768760840.270693, type 1 (Key), code 104 (PageUp), value 0

# right page-prev
Event: time 1768760855.538535, type 4 (Misc), code 4 (ScanCode), value 02
Event: time 1768760855.538677, type 1 (Key), code 109 (PageDown), value 1

Event: time 1768760855.647490, type 4 (Misc), code 4 (ScanCode), value 02
Event: time 1768760855.647513, type 1 (Key), code 109 (PageDown), value 0

# right page-next
Event: time 1768760864.149618, type 4 (Misc), code 4 (ScanCode), value 03
Event: time 1768760864.149757, type 1 (Key), code 191 (F21), value 1

Event: time 1768760864.297488, type 4 (Misc), code 4 (ScanCode), value 03
Event: time 1768760864.297511, type 1 (Key), code 191 (F21), value 0

# return
Event: time 1768760908.129796, type 4 (Misc), code 4 (ScanCode), value 07
Event: time 1768760908.129937, type 1 (Key), code 158 (Back), value 1

Event: time 1768760908.277548, type 4 (Misc), code 4 (ScanCode), value 07
Event: time 1768760908.277573, type 1 (Key), code 158 (Back), value 0

# keyboard
Event: time 1768760922.267654, type 4 (Misc), code 4 (ScanCode), value 00
Event: time 1768760922.267744, type 1 (Key), code 29 (LeftControl), value 1

Event: time 1768760922.437615, type 4 (Misc), code 4 (ScanCode), value 00
Event: time 1768760922.437686, type 1 (Key), code 29 (LeftControl), value 0

# menu
Event: time 1768760987.777622, type 4 (Misc), code 4 (ScanCode), value 01
Event: time 1768760987.778168, type 1 (Key), code 139 (Menu), value 1

Event: time 1768760987.957565, type 4 (Misc), code 4 (ScanCode), value 01
Event: time 1768760987.957751, type 1 (Key), code 139 (Menu), value 0

# home
Event: time 1768760945.518294, type 4 (Misc), code 4 (ScanCode), value 06
Event: time 1768760945.518433, type 1 (Key), code 102 (Home), value 1

Event: time 1768760945.637560, type 4 (Misc), code 4 (ScanCode), value 06
Event: time 1768760945.637586, type 1 (Key), code 102 (Home), value 0

```

### `fiveway`

```shell
# view input events for device 1 "fiveway"
evtest /dev/input/event1
```

```txt
Input driver version is 1.0.0
Input device ID: bus 0x19 vendor 0x0 product 0x0 version 0x0
Input device name: "fiveway"
Supported events:
  Event type 0 (Sync)
  Event type 1 (Key)
    Event code 103 (Up)
    Event code 105 (Left)
    Event code 106 (Right)
    Event code 108 (Down)
    Event code 194 (F24)
```

```txt
# up
Event: time 1768948849.751367, type 1 (Key), code 103 (Up), value 1
Event: time 1768948849.944718, type 1 (Key), code 103 (Up), value 0

# right
Event: time 1768948853.330028, type 1 (Key), code 106 (Right), value 1
Event: time 1768948853.542545, type 1 (Key), code 106 (Right), value 0

# down
Event: time 1768948858.075495, type 1 (Key), code 108 (Down), value 1
Event: time 1768948858.264666, type 1 (Key), code 108 (Down), value 0

# left
Event: time 1768948872.051559, type 1 (Key), code 105 (Left), value 1
Event: time 1768948872.251379, type 1 (Key), code 105 (Left), value 0

# center
Event: time 1768948875.462248, type 1 (Key), code 194 (F24), value 1
Event: time 1768948875.642284, type 1 (Key), code 194 (F24), value 0
```

### `volume`

> Pending. Power/ lock button?

# References

- [github / kossh ssh server KUAL extension](https://github.com/guo-yong-zhi/KOSSH). Required to access full filesystem (ex. copy library from `/opt/amazon/ebook/lib/Kindle-<version>.jar`).
- [wiki / KUAL latest features](https://wiki.mobileread.com/wiki/KUAL_What%27s_New)
- [wiki / Kindlet dev guide](https://wiki.mobileread.com/wiki/Kindlet_Developer_HowTo)
- [forum / how to write kindlets](https://www.mobileread.com/forums/showthread.php?t=102386)
