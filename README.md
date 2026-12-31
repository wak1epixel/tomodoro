# Tomodoro

A minimal pomodoro timer that runs in the terminal for Linux, macOS, and Windows.
Written in C++

## Work Timer

![Tomodoro](screenshot1.png)


## Rest Timer

![Tomodoro](screenshot2.png)


## To build/compile/run

**On Linux and macOS:**

```bash
git clone https://github.com/wak1epixel/tomodoro.git
cd tomodoro
g++ -std=c++23 Tomodoro.cpp -o tomodoro
mkdir -p ~/.local/bin 
cp tomodoro ~/.local/bin/   # Make sure ~/.local/bin is on your PATH

tomodoro   # to run
```

**On Windows** (needs g++, e.g. from MSYS2), in PowerShell:

```powershell
git clone https://github.com/wak1epixel/tomodoro.git
cd tomodoro
g++ -std=c++23 Tomodoro.cpp -o tomodoro.exe
.\tomodoro.exe   # to run
```

## Dependencies

**FOR LINUX**
- notify-send (libnotify) and paplay
- these two handle the notifications for when its time to  rest or work!

**FOR MAC**
- macOS uses osascript natively so no installations needed afaik 

**FOR WINDOWS**
- no dependencies needed, but the popup won't show if you have notifications off (the sound still plays)

**GENERAL**
- the program might not work properly in older terminals (e.g. default macOS terminal), so you might need to get a more modern terminal emulator like kitty, wezterm, alacritty, etc. (program was tested primarily on kitty)
- edit: seems to work fine on powershell 7.6.7 upon adding windows support

## Usage

- After compiling with g++, copy the binary to ~/.local/bin/ then simply run it with tomodoro then you will be prompted to choose your timers 

- Ctrl + c to exit (to be fixed)

- The limit for both the work and rest timers that you can set is 100 minutes

