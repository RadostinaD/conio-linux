#include "myconio.h"
#include "tests.h"

void test_clrscr_color(void) {
  textcolor(31);
  cprintf("RED TEXT THAT SHOULD DISAPPEAR");
  textbackground(42);
  gotoxy(1, 5);
  cprintf("GREEN BACKGROUND THAT SHOULD DISAPPEAR");
  textbackground(40);
  textcolor(37);

  getch();
  clrscr();

  // След clrscr екранът трябва да е чист и без цвят
  gotoxy(1, 1);
  cprintf("Screen should be clean - no colors");
  getch();
  clrscr();
}

// Тест 2 - clrscr нулира cursor_x и cursor_y
void test_clrscr_cursor_reset(void) {
  clrscr();
  gotoxy(20, 10);
  cprintf("Cursor is at 20,10");
  clrscr();

  // След clrscr курсорът трябва да е на 1,1
  int x = wherex();
  int y = wherey();
  cprintf("After clrscr: X=%d Y=%d", x, y);
  // Очаквано: X=1 Y=1
  getch();
  clrscr();
}

// Тест 3 - многократно clrscr
void test_clrscr_multiple(void) {
  clrscr();
  for (int i = 0; i < 5; i++) {
    cprintf("This should be cleared - iteration %d", i);
    clrscr();
  }
  cprintf("Only this should be visible");
  getch();
  clrscr();
}
