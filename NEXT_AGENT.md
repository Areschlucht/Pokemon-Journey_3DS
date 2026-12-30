# Continue the native Journey port

Work from Areschlucht/Pokemon-Journey_3DS main. Start in platform/native, read README.txt, main.c, world.h and replay.c, and keep the headers one directory up. The root Makefile builds an older atlas. Do not switch to an emulator or Emerald. Target Journey v1.0.3. Keep every 3DSX self-contained. Never commit the raw ROM, personal saves or credentials.

The latest checkpoint adds quit.h, Start confirmation while idle in the field, touch or physical controls and verification of the Hall trailer in progress.h. Keep existing save compatibility. The generated romfs directory is sufficient for building. Extraction scripts may need the user's original GBA file and local paths. Never assume a previous temporary workspace exists.

## First session

1. Build with bash build.sh in platform/native. On Linux with GCC, zlib and executable /dev/shm run bash verify.sh. It uses shared scratch paths, so run campaigns serially. For the quit test run
   ```sh
   gcc -O0 -I.. -fsanitize=address,undefined -no-pie quittest.c -lz -lm -o /dev/shm/quitcheck
   /dev/shm/quitcheck
   ```
2. Compare against campaign-results.txt. Three scripted routes reach the Hall, return home and reload. All reach level 100 with 317–395 rematches. That does not establish normal playability or story parity. Audit progression first. Trace the first divergence from original events, dialogue, trainer gates and rewards in routes.h, read.h, travel.h and team.h. Add a regression test and fix the underlying trigger or data. Do not bypass gates to make a replay pass.
3. Audit map reachability including interiors, story flags, NPC scripts, team battles, species coverage, abilities, moves, evolution, items, audio and save recovery. Known gaps include partial scripted story, only 540 imported species, incomplete ability effects, trading and music. Verify against user-provided material. Track unsupported features explicitly. Never claim completion from a successful compile.
4. Prioritize native gameplay before replacing test UI, then work on extras. Preserve 2D mode. Title and options stay on top. Battles keep HP and prompts on top, actions and moves below with touch and physical controls, animated corner cursors and touch Back. Keep language and voxel settings together with shaders disabled in 2D. Test both Old and New 3DS before claiming 60 FPS or audio latency. Show each new building for review.
5. Make substantial batches, run tests, push changes and report exact remaining gaps. Avoid spending the user's limited tokens on repetitive plans. No real 3DS hardware tests were performed for this checkpoint.
