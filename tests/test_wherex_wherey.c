#include "myconio.h"
#include "tests.h"

void test_wherex_wherey_basic(void) {
  clrscr();

  gotoxy(5, 3);
  int x = wherex();
  int y = wherey();
  cprintf("gotoxy(5,3) -> X=%d Y=%d", x, y);
  // Очаквано: X=5 Y=3

  gotoxy(1, 5);
  gotoxy(20, 8);
  x = wherex();
  y = wherey();
  cprintf("gotoxy(20,8) -> X=%d Y=%d", x, y);
  // Очаквано: X=20 Y=8

  gotoxy(1, 23);
  cprintf("Press any key...");
  getch();
  clrscr();
}

// Тест 2 - позиция след cprintf
void test_wherex_wherey_after_cprintf(void) {
  clrscr();

  gotoxy(1, 1);
  cprintf("Hello");
  int x = wherex();
  int y = wherey();
  cprintf(" -> X=%d Y=%d", x, y);
  // Очаквано: X=6 Y=1 (след "Hello" курсорът е на позиция 6)

  gotoxy(1, 3);
  cprintf("AB");
  x = wherex();
  cprintf(" -> X=%d", x);
  // Очаквано: X=3

  gotoxy(1, 23);
  cprintf("Press any key...");
  getch();
  clrscr();
}

// Тест 3 - запази и върни позиция
void test_wherex_wherey_save_restore(void) {
  clrscr();

  gotoxy(15, 8);
  cprintf("MAIN TEXT");

  // Запази позицията
  int saved_x = wherex();
  int saved_y = wherey();

  // Отиди на друго място
  gotoxy(1, 1);
  cprintf("Saved: X=%d Y=%d", saved_x, saved_y);

  // Върни се
  gotoxy(saved_x, saved_y);
  cprintf(" <- върнах се");
  // Очаквано: текстът се появява точно след "MAIN TEXT"

  gotoxy(1, 23);
  cprintf("Press any key...");
  getch();
  clrscr();
}

// Тест 4 - позиция на различни редове
void test_wherey_rows(void) {
  clrscr();

  int y;
  gotoxy(1, 1);
  y = wherey();
  cprintf("Y=%d", y); // Очаквано: Y=1
  gotoxy(1, 5);
  y = wherey();
  cprintf("Y=%d", y); // Очаквано: Y=5
  gotoxy(1, 10);
  y = wherey();
  cprintf("Y=%d", y); // Очаквано: Y=10
  gotoxy(1, 15);
  y = wherey();
  cprintf("Y=%d", y); // Очаквано: Y=15
  gotoxy(1, 20);
  y = wherey();
  cprintf("Y=%d", y); // Очаквано: Y=20

  gotoxy(1, 23);
  cprintf("Press any key...");
  getch();
  clrscr();
}

// Тест 5 - позиция на различни колони
void test_wherex_cols(void) {
  clrscr();

  int x;
  gotoxy(1, 1);
  x = wherex();
  gotoxy(1, 2);
  cprintf("X=%d at col 1", x);
  gotoxy(20, 3);
  x = wherex();
  gotoxy(1, 4);
  cprintf("X=%d at col 20", x);
  gotoxy(40, 5);
  x = wherex();
  gotoxy(1, 6);
  cprintf("X=%d at col 40", x);
  gotoxy(60, 7);
  x = wherex();
  gotoxy(1, 8);
  cprintf("X=%d at col 60", x);
  // Очаквано: X=1, X=20, X=40, X=60

  gotoxy(1, 23);
  cprintf("Press any key...");
  getch();
  clrscr();
}

// Тест 6 - многократно извикване на wherex/wherey
void test_wherex_wherey_multiple(void) {
  clrscr();
  gotoxy(1, 1);
  cprintf("Multiple calls test:");

  gotoxy(10, 5);
  int x1 = wherex();
  int x2 = wherex();
  int x3 = wherex();
  gotoxy(1, 6);
  cprintf("Same pos called 3 times: X=%d X=%d X=%d", x1, x2, x3);
  // Очаквано: всичките три трябва да са еднакви

  gotoxy(1, 23);
  cprintf("Press any key...");
  getch();
  clrscr();
}
