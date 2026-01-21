General information about the kindle-4 (black) gathered during development.

# Kindle OS version

```shell
cat /etc/version.txt
```

```txt
System Software Version: 001-H303_yoshi-354363
Thu May 30 11:05:42 UTC 2019
```

# Input devices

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

## `tequila-keypad`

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

## `fiveway`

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

## `volume`

> Pending. Power/ lock button?

# verify libc/ dynamic loader 

`ls -l /lib/ld-* /lib/ld-linux* /lib/ld-uClibc* 2>/dev/null`

```
-rwxr-xr-x    1 root     root       101792 May 25  2012 /lib/ld-2.12.1.so
lrwxrwxrwx    1 root     root           12 May 26  2012 /lib/ld-linux.so.3 -> ld-2.12.1.so
lrwxrwxrwx    1 root     root           12 May 26  2012 /lib/ld-linux.so.3 -> ld-2.12.1.so
```

`ls -l /lib/libc.so* /usr/lib/libc.so* 2>/dev/null`

```
lrwxrwxrwx    1 root     root           14 May 26  2012 /lib/libc.so.6 -> libc-2.12.1.so
-rw-r--r--    1 root     root          243 May 25  2012 /usr/lib/libc.so
```

`/bin/busybox | head -n 2`

```
BusyBox v1.7.2 (2019-05-30 10:46:06 UTC) multi-call binary
Copyright (C) 1998-2006  Erik Andersen, Rob Landley, and others.
```

`strings /lib/libuClibc* 2>/dev/null | head -n 5`

no output.

# search for any compiler/ linker

`ls -l /usr/bin/*gcc* /usr/local/bin/*gcc* /opt/*/bin/*gcc* 2>/dev/null`

no output.

`ls -l /usr/bin/*cc* /usr/local/bin/*cc* /opt/*/bin/*cc* 2>/dev/null`

no output.

`ls -l /usr/bin/ld /usr/bin/as 2>/dev/null`

no output.

# verify uinput headers

`ls -l /usr/include/linux/uinput.h /usr/include/linux/input.h 2>/dev/null`

no output.

`ls -l /usr/include/uinput.h /usr/include/input.h 2>/dev/null`

no output.

# verify libc ABIs

`getconf GNU_LIBC_VERSION 2>/dev/null || /lib/libc.so.6 2>/dev/null`

```
GNU C Library (Ubuntu EGLIBC 2.12.1-0ubuntu6) stable release version 2.12.1, by Roland McGrath et al.
Copyright (C) 2010 Free Software Foundation, Inc.
This is free software; see the source for copying conditions.
There is NO warranty; not even for MERCHANTABILITY or FITNESS FOR A
PARTICULAR PURPOSE.
Compiled by GNU CC version 4.4.5 20100909 (prerelease).
Compiled on a Linux 2.6.35 system on 2010-09-10.
Available extensions:
        crypt add-on version 2.1 by Michael Glad and others
        GNU Libidn by Simon Josefsson
        Native POSIX Threads Library by Ulrich Drepper et al
        Support for some architectures added on, not maintained in glibc core.
        BIND-8.2.3-T5B
libc ABIs: UNIQUE
For bug reporting instructions, please see:
<http://www.debian.org/Bugs/>.
```

`ls -l /lib | grep -E 'ld-linux|ld-2'`

```
lrwxrwxrwx    1 root     root           12 May 26  2012 ld-linux.so.3 -> ld-2.12.1.so
```

`which readelf 2>/dev/null && readelf -A /bin/busybox | head -n 40`

`readelf` not found.

... later confirmed to be **soft-float**.

# confirm glibc and versioned

`strings -a /lib/libc.so.6 2>/dev/null | grep -m1 'GNU C Library'`

```
GNU C Library (Ubuntu EGLIBC 2.12.1-0ubuntu6) stable release version 2.12.1, by Roland McGrath et al.
```

# cpu architecture

`cat /proc/cpuinfo`

```
Processor       : ARMv7 Processor rev 5 (v7l)
BogoMIPS        : 159.90
Features        : swp half thumb fastmult vfp edsp neon vfpv3 
CPU implementer : 0x41
CPU architecture: 7
CPU variant     : 0x2
CPU part        : 0xc08
CPU revision    : 5

Hardware        : Amazon.com MX50 YOSHI Board
Revision        : 50011
Serial          : "90231701246510A2"
BoardId         : "0031701124660565"
```

# whether kernel reports `AT_HWCAP`

`od -An -tx4 /proc/self/auxv 2>/dev/null | head -n 20`

no output; `od` is not found.

# Java version

```shell
/usr/java/bin/cvm -version
```

```txt
Product: Sun CDC Java Embedded Client phoneme_advanced-Core-1.3-b03 A2Z-SOW2-CR2-20100225-b01 (built on 30/May/2019 10:56 UTC)µ
Profile: Personal Basis Profile (Security Optional Package) 1.1.2 (Specification 1.1.2)
JVM:      phoneme_advanced-Core-1.3-b03 A2Z-SOW2-CR2-20100225-b01 (mixed mode)
```
