#!/bin/bash

echo "=== Doom on a LCD Simulator ==="

echo "[1/4] Cleaning up before launch..."
rm -f /tmp/doom_pipe
rm -f /tmp/.X99-lock
sudo rm -f /tmp/.X11-unix/X99 
mkfifo /tmp/doom_pipe

trap "echo -e '\nShutting down pipeline...'; kill \$(jobs -p) 2>/dev/null; rm -f /tmp/doom_pipe; exit" SIGINT SIGTERM

echo "[2/4] Starting Virtual Display (:99)..."
Xvfb :99 -screen 0 640x480x24 &
sleep 2

echo "[3/4] Starting Chocolate DOOM (Background)..."
DISPLAY=:99 SDL_VIDEODRIVER=x11 SDL_RENDER_DRIVER=software LIBGL_ALWAYS_SOFTWARE=1 chocolate-doom -iwad doom1.wad -fullscreen -geometry 640x480 -nosound -nomusic > /dev/null 2>&1 &
sleep 3

echo "NOTE: xkvcomp warnings above are not of concern and will not cause issues"

echo "[4/4] Starting DOOM Capture..."
source myenv/bin/activate
DISPLAY=:99 python3 doomrunner.py &
sleep 1

echo "Starting Simulator!"
./main-lcd-simul &

echo "Streaming! Press Ctrl+C in the terminal to stop."
wait