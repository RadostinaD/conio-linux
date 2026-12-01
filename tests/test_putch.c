#include "myconio.h"
#include "tests.h"

// Тест 1 - базов putch
void test_putch_basic(void) {
  clrscr();
  gotoxy(1, 1);
  cprintf("putch test:");
  gotoxy(1, 3);
  putch('H');
  putch('e');
  putch('l');
  putch('l');
  putch('o');
  // Очаквано: Hello

  gotoxy(1, 23);
  cprintf("Press any key...");
  getch();
  clrscr();
}

// Тест 2 - putch с цвят
void test_putch_color(void) {
  clrscr();
  gotoxy(1, 1);
  cprintf("putch color test:");

  gotoxy(1, 3);
  textcolor(31);
  putch('R');
  textcolor(32);
  putch('G');
  textcolor(33);
  putch('B');
  textcolor(34);
  putch('W');
  textcolor(37);
  // Очаквано: всяка буква с различен цвят

  gotoxy(1, 23);
  cprintf("Press any key...");
  getch();
  clrscr();
}

// Тест 3 - putch рамка
void test_putch_frame(void) {
  clrscr();
  gotoxy(1, 1);
  cprintf("putch frame test:");

  gotoxy(1, 3);
  for (int i = 0; i < 20; i++)
    putch('-');
  gotoxy(1, 4);
  putch('|');
  gotoxy(20, 4);
  putch('|');
  gotoxy(1, 5);
  putch('|');
  gotoxy(20, 5);
  putch('|');
  gotoxy(1, 6);
  for (int i = 0; i < 20; i++)
    putch('-');

  gotoxy(1, 23);
  cprintf("Press any key...");
  getch();
  clrscr();
}
