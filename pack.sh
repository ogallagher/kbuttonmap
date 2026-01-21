# create compressed distributable extension archive
mkdir -p dist
tar -czf dist/kual-kbuttonmap.tar.gz \
  config.xml \
  menu.json \
  readme.md \
  res \
  bin/kbuttonmap
