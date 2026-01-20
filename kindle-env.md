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

`strings /lib/libc.so.6 2>/dev/null | head -n 5`

```
;$GQg
 M@ 
$H@p
P$      @@
8!4(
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

# verify hard-float vs soft-float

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
