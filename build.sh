# compile armv7l-musl soft-float static-lib
mkdir -p bin

./build/bin/dockcross-armv7l-musl \
  bash -lc '$CC -O2 -static -s -marm -o bin/kbuttonmap kbuttonmap.c'
