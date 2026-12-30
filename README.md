# Journey for Nintendo 3DS

**Experimental native build.** Read [the handoff](NEXT_AGENT.md) and [implementation notes](platform/native/README.txt) before working on gameplay. The [older atlas](ATLAS.md) and root Makefile are separate prototypes.

From a devkitPro shell with devkitARM, libctru, 3ds-zlib and 3DS tools installed, run

```sh
cd platform/native
bash build.sh
```

Copy JourneyNative.3dsx to the SD card's 3ds directory. RomFS is embedded. Back up existing saves in 3ds/JourneyNative before testing. No hardware verification yet.
