#!/bin/bash
set -eu
export TMPDIR=/dev/shm
gcc -O0 -I.. -fsanitize=address,undefined -no-pie replay.c -lz -lm -o /dev/shm/verify-journey
for file in walk.inputs fire.inputs water.inputs; do
 echo "$file"
 /dev/shm/verify-journey "$file"
done
