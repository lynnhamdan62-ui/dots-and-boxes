#!/bin/sh
# Started by init on tty1: runs the game, and offers to play again afterwards.
cd /root/dots-and-boxes || exit 1
if [ ! -x ./dotsandboxes ]; then
    echo "The game is not built. Run make in /root/dots-and-boxes."
    sleep 30
    exit 1
fi
while true; do
    clear
    ./dotsandboxes
    echo
    echo "Press Enter to play again."
    read dummy || sleep 1
done
