# cross compile c source to binaries compatible w kindle-4b (001-H303_yoshi-354363)
mkdir -p build/bin

# linux-armv7l-musl

# fetch image
docker pull dockcross/linux-armv7l-musl

# create script to execute arbitrary commands within the corresponding container
docker run --rm dockcross/linux-armv7l-musl > build/bin/dockcross-armv7l-musl
chmod a+x build/bin/dockcross-armv7l-musl
