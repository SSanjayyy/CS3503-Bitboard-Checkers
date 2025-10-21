CS 3503 – Bitboard Checkers Project
Author

Sanjay Ravikumar

Description

This project builds a working checkers game entirely using bitboard representation.
Each 64-bit integer models the 8×8 game board, letting every bit represent a square, just like how real chess engines do it!!

The program supports:

Core bit manipulation functions (SetBit, ClearBit, ToggleBit, etc.)

A playable two-player checkers game using only bitwise logic

Piece movement, captures, and king promotion

Save / load functionality for game states

A simple command-line UI (b6-a5, show, save, load, etc.)

Notes

The biggest challenge for me in this project was managing so many files at once, moving parts between headers and source files, keeping everything linked, and making sure the Makefile actually built everything together. Once that clicked, the logic started to make sense. Using bitwise shifts and masks to move pieces was also really cool once I saw it working!

Build Instructions

To compile and run on Windows (using MinGW gcc):

# Build everything using the Makefile
mingw32-make

# Run the game
.\checkers.exe


Or compile manually without the Makefile:

gcc -std=c11 -Wall -Wextra -O2 main.c bitops.c board.c moves.c io.c -o checkers.exe
.\checkers.exe

How to Play

Game Commands

Command	Example	Description

move:	b6-a5 or c3-e5	Move or capture (enter at the P1> or P2> prompt).

show:	show	Redraws the current board.

save:	save game.txt	Saves the current game state to a file.

load:	load game.txt	Loads a previously saved game.

bits:	bits	Displays the internal bitboard values in hex (debug).

help:	help	Shows a list of available commands.

quit:	quit	Exits the game.

In Other Words

This project took the bitwise logic we practiced earlier and turned it into something bigger: a full interactive game!