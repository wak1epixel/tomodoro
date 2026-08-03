# Tomodoro

A minimal pomodoro timer that runs in the terminal for Linux and macOS.
Written in C++

## Work Timer

![Tomodoro](screenshot1.png)


## Rest Timer

![Tomodoro](screenshot2.png)


## To build/compile/run

```bash
git clone https://github.com/wak1epixel/tomodoro.git
cd tomodoro
g++ -std=c++23 Tomodoro.cpp -o tomodoro
mkdir -p ~/.local/bin 
cp tomodoro ~/.local/bin/   # Make sure ~/.local/bin is on your PATH

tomodoro   # to run
```

## Dependencies

**FOR LINUX**
- notify-send (libnotify) and paplay
- these two handle the notifications for when its time to  rest or work!

**FOR MAC**
- macOS uses osascript natively so no installations needed afaik 

**GENERAL**
- the program might not work properly in older terminals (e.g. default macOS terminal), so you might need to get a more modern terminal emulator like kitty, wezterm, alacritty, etc. (program was tested primarily on kitty)

## Usage

- After compiling with g++, copy the binary to ~/.local/bin/ then simply run it with tomodoro then you will be prompted to choose your timers 

- U might have a vim moment trying to exit the program but its just the standard Ctrl + C to end the program, since it runs on an infinite loop switching between timers, bad design on my part.

## Disclaimers

- This is my first C++ project and first repository

- The program runs on Linux and macOS ONLY

- The limit for both the work and rest timers that you can set is 100 minutes, SURELY that should suffice.

- Requires a terminal window size of at least > 39x6~. Any smaller than this and the timer will visually glitch A LOT, but rest assured that if you glitch it then resize the window, give it a second, and it will fix/recenter itself. 

- I am not cracked enough yet to implement multiple user arguments in the same line as when you run the program, so apologies for that.
- There is currently no function that lets the user reset the ongoing timer or add more time to it. Both timers are fixed from 1-100 minutes based on the prompt at the start.
