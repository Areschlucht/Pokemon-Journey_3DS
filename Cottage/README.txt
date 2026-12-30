Viridian • single cottage study
Copy the 3ds folder to the SD root and open Viridian via Homebrew Launcher.
This is a standalone 3D viewer for one building. There are no saves, player, NPCs, scripts, live game or music.

A enters the room. B returns to the street. X switches between the original 2D tiles and the model. The D-pad rotates and tilts. L and R zoom. START exits.
On the blank lower screen, drag in the upper area to orbit. Tap the bottom third at left, center or right for exterior, 2D/3D or interior.

The Viridian warp at tile 32,18 points to group 39, map 0. Furniture is modeled from that map. The original artwork supplies the visible textures. Side walls, concealed surfaces, lighting and depth are inferred. Camera angles are limited to the front and sides. The courtyard background is illustrative.
Build with devkitARM, libctru and make. The provided tiles.h is sufficient. To regenerate it use python3 art.py "/path/to/Journey.gba" with numpy and Pillow installed. Source targets the specific uploaded 1.0.3 ROM. Native preview build on Linux with gcc -O2 source/main.c -lm -o preview && ./preview writes six PPM views.
