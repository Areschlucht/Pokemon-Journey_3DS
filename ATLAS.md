# Journey Atlas for Nintendo 3DS

Extract the ZIP at the SD root and launch JourneyAtlas in the Homebrew Launcher. Update both JourneyAtlas.3dsx and journey.bin together. The atlas never opens game saves. This is a static map viewer without a playable story, battles, scripts, sound, multiplayer or stereoscopic rendering.

## Settings and navigation

Press SELECT or tap Option (bottom menu row), then LANGUAGE (fourth row). Tap ENGLISH, ITALIANO, ESPAÑOL, FRANÇAIS or DEUTSCH. The selection applies immediately and persists in sdmc:/3ds/JourneyAtlas/language.cfg. SD ! indicates a failed write. English is the fallback. Tap the Trainer row in Options or press A on that page to switch between Girl (pink) and Boy (blue). The atlas stores this preview separately in trainer.cfg. It does not read or modify a Journey save. Other settings reset on launch. Translation covers the atlas controls and location labels. Boot errors are in English. Amber Town translations are proposed names.

2D is the default. X or VOXEL toggles relief. Y or OPTION > LIGHT cycles day, sunset and night in voxel mode. Tap ANGLE or ZOOM in OPTION to cycle three camera positions or magnifications. SHADOWS switches baked shading on and off. These controls affect voxel mode only. These are manual lighting presets with precomputed directional shadows and palette shading. They do not use a real-time clock or programmable GPU shader.

Drag on the lower overview or use the D-pad. Hold B for faster movement. L/R and the arrows switch areas. AREAS opens the numbered selector. See coverage.txt for slot, location, ROM layout address and count of approximate building footprints. PIN and RECALL store and restore one camera position for this session. CENTER recenters the camera. SPEED toggles fast movement. OPTION also controls the FPS counter and 2D camera frame. START exits.

49 layouts include 20 named entries with 136 hand-specified footprints, including two Saffron layouts. This selection is based on ROM map headers and does not establish which locations are accessible from the starting menu. The remaining layouts use generic tree rules. Some structures are flat or misaligned. Trees, tiles, colors and shadows may be inaccurate. Empty margins may appear near boundaries.

## Rebuild

With Python 3, numpy and Pillow installed, run python3 pack.py "Pokemon Journey v1.0.3.gba" >coverage.txt. This verifies the ROM revision and writes journey.bin and source/locations.h. Run make in the devkitPro 3ds-dev environment. The Makefile is from devkitPro/3ds-examples templates/application. The bitmap font is derived from DejaVu Sans Mono Bold, see FONT-LICENSE. Regenerate with python3 font.py if necessary.

Compile the host checks with gcc -O2 -fsanitize=address,undefined source/main.c -o atlas-test and run ./atlas-test beside journey.bin. The test uses test-language.tmp and writes PPM previews. It checks language selection and reload, pin recall, voxel toggling, and rendering across the layouts, menus and lighting modes.

On Old and New 3DS, verify the language persists after reopening, pan across areas 01, 26 and 42 in both views, and check the FPS counter after load. The loop waits for VBlank. Sustained 60 FPS has not been verified.

Reference gallery https://emerald-3ds.com/gallery
Compression format https://github.com/rh-hideout/pokeemerald-expansion/blob/master/src/decompress.c

## Building renderer revision JAT2

Replace both the executable and journey.bin together. The packer now produces a separate roof texture plane. Even height codes describe terrain and roof surfaces. An odd code marks a vertical front wall sampled from the original sprite. The lighting pass precomputes shadows at pack time. Some footprints use estimated eaves and may still include scenery. These are fixed-view projected buildings, without modeled interiors or freely rotating geometry. The atlas and Journey Play are independent applications.

## Physical menu navigation

On the atlas map press A to focus the right menu. Use the D-pad or Circle Pad to move, A to select, B to back out. SELECT opens or closes Options. Tap controls directly with the stylus. L/R change maps. Press START to exit.
