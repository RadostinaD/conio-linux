#include "myconio.h"
#include "tests.h"

// Тест 1 - базов kbhit
void test_kbhit_basic(void) {
  clrscr();
  gotoxy(1, 1);
  cprintf("kbhit test - press any key to stop");

  int i = 0;
  while (!kbhit()) {
    gotoxy(1, 3);
    cprintf("Waiting... %d", i++);
  }
  getch();

  gotoxy(1, 5);
  cprintf("Key detected!");
  gotoxy(1, 23);
  cprintf("Press any key...");
  getch();
  clrscr();
}

// Тест 2 - kbhit не консумира символа
void test_kbhit_no_consume(void) {
  clrscr();
  gotoxy(1, 1);
  cprintf("Press a key:");

  while (!kbhit()) {
  }

  // kbhit засича клавиша но не го чете
  // getch трябва да върне същия символ
  int ch = getch();
  gotoxy(1, 3);
  cprintf("kbhit detected, getch returned: %d", ch);
  // Очаквано: кодът на натиснатия клавиш

  gotoxy(1, 23);
  cprintf("Press any key...");
  getch();
  clrscr();
}

// Тест 3 - kbhit в game loop
void test_kbhit_game_loop(void) {
  clrscr();
  gotoxy(1, 1);
  cprintf("Game loop - press ESC to exit");

  int frame = 0;
  int ch = 0;
  while (ch != 27) {
    gotoxy(1, 3);
    cprintf("Frame: %d", frame++);

    if (kbhit()) {
      ch = getch();
      gotoxy(1, 5);
      cprintf("Key pressed: %d    ", ch);
    }
  }

  gotoxy(1, 23);
  cprintf("Press any key...");
  getch();
  clrscr();
}
