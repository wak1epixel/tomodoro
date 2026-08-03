#include <chrono>
#include <cstdlib>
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
void countdown(int total_minutes) {
  // CENTERING
  struct winsize w;
  ioctl(STDOUT_FILENO, TIOCGWINSZ, &w);
  int term_rows = w.ws_row;
  int term_cols = w.ws_col;
  int start_col = (term_cols - 39) / 2;
  int start_row = (term_rows - 6) / 2;

  // the real countdown
  int raw_seconds{total_minutes * 60};
  while (raw_seconds > 0) {
    // DYNAMIC CENTERING FOR WM ENJOYERS
    ioctl(STDOUT_FILENO, TIOCGWINSZ, &w);
    if (w.ws_row != term_rows || w.ws_col != term_cols) {
      term_rows = w.ws_row;
      term_cols = w.ws_col;
      start_col = (term_cols - 39) / 2;
      start_row = (term_rows - 6) / 2;
      std::cout << "\033[2J";
    }
    // the real countdown part 2
    std::this_thread::sleep_for(1s);
    raw_seconds--;
    int minutes{raw_seconds / 60};
    int seconds{raw_seconds % 60};
    draw_time(minutes, seconds, start_row, start_col);
    std::cout << std::flush;
  }
}

void notify_work_timer_done() {
#ifdef __APPLE__
  std::system("osascript -e 'display notification \"Rest Timer started\" with "
              "title \"Tomodoro\" sound name \"Glass\"'");
#else
  std::system("notify-send 'Tomodoro' 'Rest Timer started'");
  std::system("paplay /usr/share/sounds/freedesktop/stereo/bell.oga");
#endif
}

void notify_rest_timer_done() {
#ifdef __APPLE__
  std::system("osascript -e 'display notification \"Work Timer started\" with "
              "title \"Tomodoro\" sound name \"Glass\"'");
#else
  std::system("notify-send 'Tomodoro' 'Work Timer started'");
  std::system(
      "paplay /usr/share/sounds/freedesktop/stereo/window-attention.oga");
#endif
}

int main() {
  std::cout << "Work Timer (minutes): ";
  int work_minutes{};
  std::cin >> work_minutes;
  if (std::cin.fail()) {
    std::cout << "Please enter a number.\n";
    return 1;
  }

  std::cout << "Rest Timer (minutes): ";
  int rest_minutes{};
  std::cin >> rest_minutes;
  if (std::cin.fail()) {
    std::cout << "Please enter a number.\n";
    return 1;
  }

  if (work_minutes > 100 || rest_minutes > 100) {
    std::cout << "The limit for both timers is 100 minutes." << "\n";
    return 1;
  } else if (work_minutes < 1 || rest_minutes < 1) {
    std::cout << "Choose a time higher than 0." << "\n";
    return 2;
  }

  std::cout << "\033[2J\033[H"; // clears the terminal
  std::cout << "\033[?25l";     // removes blinking cursor

  while (true) {
    // colors for the work timer
    // std::cout << "\033[38;2;104;157;106m"; // dim aqua
    std::cout << "\033[38;2;142;192;124m"; // bright aqua
    // std::cout << "\033[38;2;78;201;176m"; // teal green
    // std::cout << "\033[38;2;215;153;33m";  // bright yellow
    // std::cout << "\033[38;2;235;214;150m"; // cream
    // std::cout << "\033[38;2;137;207;240m"; // baby blue
    // std::cout << "\033[38;2;98;114;164m"; // dracula night

    countdown(work_minutes);

    notify_work_timer_done();

    std::cout << "\033[38;2;137;207;240m"; // baby blue

    countdown(rest_minutes);

    notify_rest_timer_done();
  }
  return 0;
}
