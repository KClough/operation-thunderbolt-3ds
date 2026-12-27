#!/bin/sh
# tools/mame_ref.sh <game> <frame list a,b,c>: MAME reference pictures into ref/<game>_<n>.png.
# No window and no focus taken: SDL's dummy video driver, windowed mode, no video output.
G=$1 L=$2; cd "$(dirname "$0")/../ref" || exit 1
SDL_VIDEODRIVER=dummy TZ_PRESS="$TZ_PRESS" TZ_RAMDUMP="$TZ_RAMDUMP" TZ_GAME=$G TZ_SHOTS=$L mame "$G" -rompath ../roms -window -video none -sound none -nothrottle \
  -skip_gameinfo -nvram_directory /private/tmp/claude-501/s/290384763605/scratchpad/nv_$$ -cfg_directory /private/tmp/claude-501/s/290384763605/scratchpad/cfg_$$ -snapshot_directory . -snapname '%g/%i' -autoboot_script ../tools/mame_shots.lua >/dev/null 2>&1
