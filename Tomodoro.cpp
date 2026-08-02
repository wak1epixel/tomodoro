#include <chrono>
#include <iostream>
#include <string>
#include <sys/ioctl.h>
#include <thread>
#include <unistd.h>

const std::string ANSI_digits[10][6] // 10 arrays, 6 elements each
    {
        {" ██████╗ ", "██╔═████╗", "██║██╔██║", "████╔╝██║", "╚██████╔╝",
         " ╚═════╝ "},

        {"   ██╗   ", "  ███║   ", "  ╚██║   ", "   ██║   ", "   ██║   ",
         "   ╚═╝   "},

        {"██████╗  ", "╚════██╗ ", " █████╔╝ ", "██╔═══╝  ", "███████╗ ",
         "╚══════╝ "},

        {"██████╗  ", "╚════██╗ ", " █████╔╝ ", " ╚═══██╗ ", "██████╔╝ ",
         "╚═════╝  "},
        {"██╗  ██╗ ", "██║  ██║ ", "███████║ ", "╚════██║ ", "     ██║ ",
         "     ╚═╝ "},
        {"███████╗ ", "██╔════╝ ", "███████╗ ", "╚════██║ ", "███████║ ",
         "╚══════╝ "},

        {" ██████╗ ", "██╔════╝ ", "███████╗ ", "██╔═══██╗", "╚██████╔╝",
         " ╚═════╝ "},

        {"███████╗ ", "╚════██║ ", "    ██╔╝ ", "   ██╔╝  ", "   ██║   ",
         "   ╚═╝   "},

        {" █████╗  ", "██╔══██╗ ", "╚█████╔╝ ", "██╔══██╗ ", "╚█████╔╝ ",
         " ╚════╝  "},

        {" █████╗  ", "██╔══██╗ ", "╚██████║ ", " ╚═══██║ ", " █████╔╝ ",
         " ╚════╝  "},

    };

const std::string colon[6]{"   ", "██╗", "╚═╝", "██╗", "╚═╝", "   "};

void draw_time(int minutes, int seconds, int start_row, int start_col) {

  for (int row = 0; row < 6; ++row) {
    std::cout << "\033[" << (start_row + row) << ";" << start_col << "H";
    std::cout << ANSI_digits[minutes / 10][row]
              << ANSI_digits[minutes % 10][row] << colon[row]
              << ANSI_digits[seconds / 10][row]
              << ANSI_digits[seconds % 10][row];
  }
}

using namespace std::chrono_literals;
int main() {
  struct winsize w;
  ioctl(STDOUT_FILENO, TIOCGWINSZ, &w);
  int term_rows = w.ws_row;
  int term_cols = w.ws_col;
  int start_col = (term_cols - 39) / 2;
  int start_row = (term_rows - 6) / 2;
  int raw_minutes{};
  std::cout << "Enter the working time (minutes): " << "\n";
  std::cin >> raw_minutes;

  std::cout << "\033[2J\033[H"; // clears the terminal after user input
  std::cout << "\033[?25l";     // hides the blinking cursor
  int raw_seconds{raw_minutes * 60};
  std::cout << "\033[38;2;104;157;106m"; // colors the timer green

  while (raw_seconds > 0) {
    ioctl(STDOUT_FILENO, TIOCGWINSZ, &w);
    if (w.ws_row != term_rows || w.ws_col != term_cols) {
      term_rows = w.ws_row;
      term_cols = w.ws_col;
      start_col = (term_cols - 39) / 2;
      start_row = (term_rows - 6) / 2;
      std::cout << "\033[2J";
    }
    std::this_thread::sleep_for(1s);
    raw_seconds--;
    int minutes{raw_seconds / 60};
    int seconds{raw_seconds % 60};
    draw_time(minutes, seconds, start_row, start_col);
    std::cout << std::flush;
  }

  std::cout << "\033[0m"; // Color Reset
  std::cout << "Insert Rest Timer here." << "\n";

  return 0;
}
