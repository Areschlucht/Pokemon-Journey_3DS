# Journey Play for 3DS

Private test package for the supplied Journey v1.0.3 ROM. Extract the 3ds folder at the SD root. Launch JourneyPlay from Homebrew Launcher. Keep Journey.gba alongside JourneyPlay.3dsx in /3ds/JourneyPlay. Do not redistribute the supplied game. Back up saves before testing.

This is a custom mGBA 0.11.0 frontend. It runs the original GBA program. Use the D-pad and A/B/L/R/Start/Select. X opens the emulator menu. Y cycles display modes. 
## Touchscreen settings

On the overworld tap Option or press L + R + Select together. Use the D-pad and A to change a row or tap its left and right arrows. B or Back closes the panel. Voxel starts off for a new installation. Changes are saved to interface.cfg next to Journey.gba. Remove only interface.cfg to reset these preferences. Settings captures normal game input but the game clock continues.

Language changes the map and settings interface. English, Italian, Spanish, French and German are available. The ROM script, original menus and battle text remain in English.

On recognized maps tap Zoom to cycle magnification or tap a point to inspect it. Center follows the player at 2x. L + R with Up cycles zoom and L + R with Down centers. Pin marks your position or a selected point. Recall returns the map to that pin without moving the player. L + R with Left pins and L + R with Right recalls. Pins are temporary. Map closes Options. Menu sends Start and Back sends B outside Options. The lower arrows zoom the map or adjust the selected option. Frame shows the camera outline. Shadows toggles outdoor terrain shading in voxel mode. Zoom resets on a map change. The interface uses the Journey Atlas artwork and DejaVu pixel font. See FONT-LICENSE. Where a map is unavailable the left panel supports tap to confirm, hold to cancel and swipe to navigate. Use physical controls for walking and actions on a mapped area. The map shows local terrain. The marker is the player.

Use the game's save menu and exit cleanly. Journey.sav is the battery save. mGBA may create additional state files and use its shared settings. Save compatibility, sustained performance, audio and full progression are unverified on hardware. Expect slowdowns, particularly on Old 3DS. No BIOS, console keys or firmware are included.

## Source and credits

Based on mGBA by endrift and contributors, https://github.com/mgba-emu/mgba/tree/0.11.0 under MPL 2.0. See the accompanying JourneySettingsSource archive for the complete modified source. Changes include src/platform/3ds/main.c, journey-battle.h, a regression test and build instructions. Original dependencies retain their respective licenses.

Build from the source directory in devkitpro/devkitarm with the 3DS development tools installed.

    cmake -S . -B build -DCMAKE_TOOLCHAIN_FILE=src/platform/3ds/CMakeToolchain.txt -DCMAKE_BUILD_TYPE=Release
    bash rebuild

Place your own Journey v1.0.3 file in the above location, renamed Journey.gba. The ROM is excluded from the source archive.

## Split battle interface

Use a top-screen game display. During the recognized wild battle command prompt, the top screen retains the battlefield, health bars, catch indicator and nickname question. The touch screen shows only Fight, Bag, Pokémon and Run. Fight replaces the grid with the four move slots, PP and a single Back button. Tap Back once or press B to return to actions. L shows move info and A confirms. The same palette is used for both trainer choices. Press R for the original ball shortcut.

Use the physical D-pad or Circle Pad and A/B, or touch a different choice to move the highlight and tap the highlighted choice to confirm. The panel sends regular button events and never confirms a cursor move automatically. Individual GBA menus do not all have direct item hit testing.

The detector depends on the v1.0.3 palette and layout. Unknown layouts fall back to the original display. The test covered a single wild encounter. Doubles, special battles and unusual nickname lengths need further testing. The desktop regression test expects six unmodified RGB565 frames with 256 pixel stride in command order followed by the first two move slots.

    cc -I src/platform/3ds battle-test.c -o battle-test
    ./battle-test fight.rgb bag.rgb party.rgb run.rgb move1.rgb move2.rgb

When the move grid is active, the message bar reads “Choose a move.” The player sprite and HP panel retain their original game positions. The prompt uses a fixed pixel bitmap with lettering sampled and adapted from the Journey battle question.

## New game and trainer setup

In the default display mode, the title, opening menu, rules and Options appear on the upper screen. The lower screen stays black and accepts gestures. Tap to start or confirm, swipe to navigate and hold to cancel. In Options tap the upper corners for previous and next or Save. Physical controls still work. Trainer setup and naming use the gesture area or hardware buttons. Detection depends on the v1.0.3 palette and the tested pages.

The host test runs the original ROM with the touch handler directly connected to a desktop mGBA libretro core. Run in an empty test directory since it writes raw frame captures. Build with the paths to your libretro core and the included headers.

    cc -Isrc/platform/3ds -Isrc/platform/libretro setup-test.c /path/to/mgba_libretro.so -o verifysetup
    ./verifysetup /path/to/Journey.gba

## Experimental voxel mode

Keep field.bin alongside Journey.gba. Start in the default top-screen display mode. Enable Voxel in Options.

The renderer reads map and player coordinates from the emulated game and projects the terrain, buildings and sprites into a separate buffer. This release includes 31 standard Center and 22 standard Mart placements across 31 outdoor layouts, including alternate maps. It adds a separate two-window cottage model in Viridian City. The remaining five green cottages use the previous meshes. The kitchen and Route 28 are also supported. Other maps fall back to the original view. Some effects, map edges, menus and sprites can cause glitches or automatic fallback. Physical console speeds are untested.

Install the new field.bin and JourneyPlay.3dsx together. Keep Journey.sav and interface.cfg. No saves or preferences are included.

To regenerate map data and geometry from the supplied v1.0.3 ROM, run python3 services.py /absolute/path/to/Journey.gba then python3 build.py /absolute/path/to/Journey.gba from the buildings folder with NumPy and Pillow. Copy services.h into src/platform/3ds before compiling. Place field.bin alongside Journey.gba. To test the renderer from buildings, run cc -I../src/platform/3ds verify.c -lm -o verify and ./verify. The gallery drafts outside the service buildings and northern cottage are separate from the 3DS build.
