#include <chrono>
#include <cstdlib>
#include <iostream>
#include <string>
#ifdef _WIN32
  #include <windows.h>
#else
  #include <sys/ioctl.h>
#endif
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

struct terminal_size{
  int rows;
  int cols;
};

terminal_size get_terminal_size(){
  #ifdef _WIN32
    CONSOLE_SCREEN_BUFFER_INFO info;
    GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &info);
    int rows = info.srWindow.Bottom - info.srWindow.Top + 1;
    int cols = info.srWindow.Right - info.srWindow.Left + 1;
  #else
    struct winsize w;
    ioctl (STDOUT_FILENO, TIOCGWINSZ, &w);
    int rows = w.ws_row;
    int cols = w.ws_col;
  #endif
  return {rows, cols};
}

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

  terminal_size size = get_terminal_size();

  int term_rows = size.rows;
  int term_cols = size.cols;
  int start_col = (term_cols - 39) / 2;
  int start_row = (term_rows - 6) / 2;

  int raw_seconds{total_minutes * 60};
  while (raw_seconds > 0) {
    size = get_terminal_size();
    if (size.rows != term_rows || size.cols != term_cols) {
      term_rows = size.rows;
      term_cols = size.cols;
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
}

#ifdef _WIN32
void show_windows_notification(const std::string &message) {
  MessageBeep(MB_ICONASTERISK); // plays windows notif

  std::string command =
      "powershell -NoProfile -Command \""
      "[Windows.UI.Notifications.ToastNotificationManager, "
      "Windows.UI.Notifications, ContentType=WindowsRuntime] > $null; "
      "$manager = [Windows.UI.Notifications.ToastNotificationManager]; "
      "$xml = $manager::GetTemplateContent('ToastText02'); "
      "$text = $xml.GetElementsByTagName('text'); "
      "$text.Item(0).InnerText = 'Tomodoro'; "
      "$text.Item(1).InnerText = '" + message + "'; "
      "$audio = $xml.CreateElement('audio'); "
      "$audio.SetAttribute('silent', 'true'); "
      "$xml.DocumentElement.AppendChild($audio) > $null; "
      "$app = '{1AC14E77-02E7-4E5D-B744-2EB1AE5198B7}"
      "\\WindowsPowerShell\\v1.0\\powershell.exe'; "
      "$manager::CreateToastNotifier($app).Show($xml)\" > nul 2>&1";
  std::system(command.c_str());
}
#endif

void notify_work_timer_done() {
#ifdef __APPLE__
  std::system("osascript -e 'display notification \"Rest Timer started\" with "
              "title \"Tomodoro\" sound name \"Glass\"'");

#elif defined(_WIN32)
  show_windows_notification("Rest Timer started");

#else
  std::system("notify-send 'Tomodoro' 'Rest Timer started'");
  std::system("paplay /usr/share/sounds/freedesktop/stereo/bell.oga");
#endif
}

void notify_rest_timer_done() {
#ifdef __APPLE__
  std::system("osascript -e 'display notification \"Work Timer started\" with "
              "title \"Tomodoro\" sound name \"Glass\"'");

#elif defined(_WIN32)
  show_windows_notification("Work Timer started");

#else
  std::system("notify-send 'Tomodoro' 'Work Timer started'");
  std::system(
      "paplay /usr/share/sounds/freedesktop/stereo/window-attention.oga");
#endif
}

void setup_console(){
  #ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    HANDLE console = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD mode = 0;
    GetConsoleMode(console, &mode);
    SetConsoleMode(console, mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
  #endif
}

int main() {
  setup_console();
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

  std::cout << "\033[2J\033[H"; // clears terminal
  std::cout << "\033[?25l"; // removes blinking cursor (still need to find a better way to do this)

  while (true) {
    // colors for the work timer
    // std::cout << "\033[38;2;104;157;106m"; // dim aqua
    //  std::cout << "\033[38;2;142;192;124m"; // bright aqua
    std::cout << "\033[38;2;255;255;255m"; // white
    // std::cout << "\033[38;2;78;201;176m"; // teal green
    // std::cout << "\033[38;2;215;153;33m";  // bright yellow
    // std::cout << "\033[38;2;235;214;150m"; // cream
    // std::cout << "\033[38;2;137;207;240m"; // baby blue
    // std::cout << "\033[38;2;98;114;164m"; // dracula night

    countdown(work_minutes);

    notify_work_timer_done();

 //    std::cout << "\033[38;2;137;207;240m"; // baby blue
  std::cout << "\033[38;2;104;157;106m"; // dim aqua

    countdown(rest_minutes);

    notify_rest_timer_done();
  }
  return 0;
}
