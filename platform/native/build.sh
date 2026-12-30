set -eu
$DEVKITARM/bin/arm-none-eabi-gcc -O3 -march=armv6k -mtune=mpcore -mfloat-abi=hard -mtp=soft -mword-relocations -ffunction-sections -fdata-sections -I.. -I/opt/devkitpro/portlibs/3ds/include -I/opt/devkitpro/libctru/include -D__3DS__ -specs=3dsx.specs main.c -L/opt/devkitpro/libctru/lib -L/opt/devkitpro/portlibs/3ds/lib -lz -lctru -lm -Wl,--gc-sections -o native.elf
smdhtool --create JourneyNative "Journey native wild battles" Journey icon.png native.smdh
3dsxtool native.elf JourneyNative.3dsx --smdh=native.smdh --romfs=romfs
