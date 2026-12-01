#include "myconio.h"
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/ioctl.h>
#include <sys/select.h>
#include <termios.h>
#include <unistd.h>

static int cursor_x = 1;
static int cursor_y = 1;
static struct termios _conio_oldt;
static int _conio_initialized = 0;

static int _current_fg = 37;
static int _current_bg = 40;

void conio_init(void) {
  struct termios newt;

  if (_conio_initialized)
    return;
  if (tcgetattr(STDIN_FILENO, &_conio_oldt) == -1)
    return;

  newt = _conio_oldt;
  newt.c_lflag &= ~(ICANON | ECHO);
  newt.c_cc[VMIN] = 1;
  newt.c_cc[VTIME] = 0;

  if (tcsetattr(STDIN_FILENO, TCSANOW, &newt) == -1)
    return;

  atexit(conio_cleanup); // <- регистрира автоматично почистване
  _conio_initialized = 1;
}

void conio_cleanup(void) {
  if (!_conio_initialized)
    return;
  tcsetattr(STDIN_FILENO, TCSANOW, &_conio_oldt);
  _conio_initialized = 0;
}

void clrscr() {
  fflush(stdout);
  write(STDOUT_FILENO, "\033[0m\033[2J\033[H", 11); // ANSI reset

  cursor_x = 1;
  cursor_y = 1;
}

void gotoxy(int x, int y) {
  fflush(stdout);
  char buf[32];
  int len = snprintf(buf, sizeof(buf), "\033[%d;%dH", y, x);
  write(STDOUT_FILENO, buf, len);

  cursor_x = x;
  cursor_y = y;
}

int wherex(void) {
  char buf[32];
  int i = 0;
  int row, col;

  if (!_conio_initialized)
    conio_init();

  fflush(stdout);
  write(STDOUT_FILENO, "\033[6n", 4);

  // Чете отговора байт по байт докато не стигнем 'R'
  while (i < (int)sizeof(buf) - 1) {
    if (read(STDIN_FILENO, &buf[i], 1) != 1)
      break;
    if (buf[i] == 'R')
      break;
    i++;
  }
  buf[i] = '\0';

  // Форматът е \033[row;colR - парсираме от buf[1]
  if (sscanf(buf + 1, "[%d;%dR", &row, &col) != 2)
    return cursor_x;

  cursor_x = col;
  return cursor_x;
}

int wherey(void) {
  char buf[32];
  int i = 0;
  int row, col;

  if (!_conio_initialized)
    conio_init();

  fflush(stdout);
  write(STDOUT_FILENO, "\033[6n", 4);

  // Чети отговора байт по байт докато не стигнем 'R'
  while (i < (int)sizeof(buf) - 1) {
    if (read(STDIN_FILENO, &buf[i], 1) != 1)
      break;
    if (buf[i] == 'R')
      break;
    i++;
  }
  buf[i] = '\0';

  // Форматът е \033[row;colR - парсираме от buf[1]
  if (sscanf(buf + 1, "[%d;%dR", &row, &col) != 2)
    return cursor_x;

  cursor_y = row;
  return cursor_y;
}

void delline() {
  fflush(stdout);
  write(STDOUT_FILENO, "\033[M", 3);
}

void insline() {
  fflush(stdout);
  write(STDOUT_FILENO, "\033[L", 3);
}

void textcolor(int color) {
  if (color < 30 || color > 37) {
    return;
  }
  char buf[8];
  int len = snprintf(buf, sizeof(buf), "\033[%dm", color);
  fflush(stdout);
  write(STDOUT_FILENO, buf, len);
}

void textbackground(int color) {
  if (color < 40 || color > 47) {
    return;
  }
  char buf[8];
  int len = snprintf(buf, sizeof(buf), "\033[%dm", color);
  fflush(stdout);
  write(STDOUT_FILENO, buf, len);
}

void highvideo() {
  char buf[24];

  int len;
  fflush(stdout);
  len = snprintf(buf, sizeof(buf), "\033[0;1;%d;%dm", _current_fg, _current_bg);
  write(STDOUT_FILENO, buf, len);
}

void lowvideo() {
  char buf[24];
  int len;
  fflush(stdout);
  len = snprintf(buf, sizeof(buf), "\033[0;2;%d;%dm", _current_fg, _current_bg);
  write(STDOUT_FILENO, buf, len);
}

int kbhit(void) {
  int bytes = 0;
  if (!_conio_initialized) {
    conio_init();
  }

  if (ioctl(STDIN_FILENO, FIONREAD, &bytes) == -1) {
    return 0;
  }
  return bytes > 0;
}

int putch(int c) {
  unsigned char ch = (unsigned char)c;

  if (write(STDOUT_FILENO, &ch, 1) != 1)
    return -1;
  if (c == '\n') {
    cursor_y++;
    cursor_x = 1;
  } else if (c == '\r') {
    cursor_x = 1;
  } else if (c == '\b') {
    if (cursor_x > 1) {
      cursor_x--;
    }
  } else {
    cursor_x++;
  }
  return c;
}

int cputs(const char *str) {
  int i = 0;

  if (str == NULL) {
    return -1;
  }

  while (str[i] != '\0') {
    if (putch(str[i]) == -1) {
      return -1;
    }
    i++;
  }
  return 0;
}

int cprintf(const char *format, ...) {
  va_list args;
  int done;
  char buffer[1024];

  va_start(args, format);
  done = vsnprintf(buffer, sizeof(buffer), format, args);
  va_end(args);

  if (done < 0) {
    return -1;
  }

  if (cputs(buffer) == -1) {
    return -1;
  }

  fflush(stdout);

  return done;
}

static int get_raw_char(int echo) {
  struct termios oldt;
  int need_restore = 0;
  unsigned char ch = 0;

  if (!_conio_initialized) {
    if (tcgetattr(STDIN_FILENO, &oldt) == -1)
      return -1;
    struct termios newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    newt.c_cc[VMIN] = 1;
    newt.c_cc[VTIME] = 0;
    if (tcsetattr(STDIN_FILENO, TCSANOW, &newt) == -1)
      return -1;
    need_restore = 1;
  }

  if (read(STDIN_FILENO, &ch, 1) != 1) {
    ch = 0;
    goto done;
  }

  if (ch == '\033') {
    int bytesWaiting;
    unsigned char seq[3] = {0};

    if (ioctl(STDIN_FILENO, FIONREAD, &bytesWaiting) == -1)
      goto done;
    if (bytesWaiting == 0)
      goto done;

    if (read(STDIN_FILENO, &seq[0], 1) != 1)
      goto done;
    if (read(STDIN_FILENO, &seq[1], 1) != 1)
      goto done;

    if (seq[0] == '[') {
      switch (seq[1]) {
      case 'A':
        ch = KEY_UP;
        goto done;
      case 'B':
        ch = KEY_DOWN;
        goto done;
      case 'C':
        ch = KEY_RIGHT;
        goto done;
      case 'D':
        ch = KEY_LEFT;
        goto done;
      }
    }
    if (seq[0] == 'O') {
      switch (seq[1]) {
      case 'P':
        ch = KEY_F1;
        goto done;
      case 'Q':
        ch = KEY_F2;
        goto done;
      case 'R':
        ch = KEY_F3;
        goto done;
      case 'S':
        ch = KEY_F4;
        goto done;
      }
    }
    ch = 27;
  }

done:
  if (need_restore) {
    tcflush(STDIN_FILENO, TCIFLUSH);
    tcsetattr(STDIN_FILENO, TCSADRAIN, &oldt);
  }

  if (echo && ch >= 32 && ch < 127)
    write(STDOUT_FILENO, &ch, 1);

  return (int)ch;
}

int getch(void) { return get_raw_char(0); }

int getche(void) { return get_raw_char(1); }
