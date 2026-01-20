# compile armv7l-musl soft-float static-lib
./build/bin/dockcross-armv7l-musl \
  bash -lc '$CC -O2 -static -s -marm -o dist/kbuttonmap kbuttonmap.c'
