# Infinite-MineSweeper
An inifnite version of the classic microsoft minesweeper game.

# Build
Things I used to build this project:
  - On Windows 11:
    - compiler: `gcc version 15.1.0 (x86_64-posix-seh-rev0, Built by MinGW-Builds project)`
    - build tool: `GNU Make 4.4.1 Built for Windows32`

  - On Linux Ubuntu VM:
    - compiler: `gcc version 13.3.0 (Ubuntu 13.3.0-6ubuntu2~24.04.1)`
    - build tool: `GNU Make 4.3 Built for x86_64-pc-linux-gnu`
##
`make debug` to build with debug informations
<br>
`make release` to build in release distributable mode
<br>
`make` to build both

# Raylib
The raylib implementation was not modified in any way.
Please read the Raylib License for details on redistribution of that part of the software

# Raylib build
#### On Windows 11:
- Nothing more to do than what the Makefile does

#### On Linux Ubuntu VM:
- I had to install some libraries by following the raylib documentation here https://github.com/raysan5/raylib/wiki/Working-on-GNU-Linux
```
sudo apt install libasound2-dev libx11-dev libxrandr-dev libxi-dev libgl1-mesa-dev libglu1-mesa-dev libxcursor-dev libxinerama-dev libwayland-dev libxkbcommon-dev
```
- I have no idea which of these was actually necessary though :p