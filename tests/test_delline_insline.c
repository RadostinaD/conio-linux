#include "myconio.h"
#include "tests.h"

void test_delline_basic(void) {
  clrscr();
  gotoxy(1, 1);
  cprintf("Line 1");
  gotoxy(1, 2);
  cprintf("Line 2 - THIS WILL BE DELETED");
  gotoxy(1, 3);
  cprintf("Line 3");
  gotoxy(1, 4);
  cprintf("Line 4");

  gotoxy(1, 23);
  cprintf("Press any key to delete Line 2...");
  getch();

  gotoxy(1, 2);
  delline();
  // Очаквано: Line 2 изчезва, Line 3 и Line 4 се местят нагоре

  gotoxy(1, 23);
  cprintf("Press any key...");
  getch();
  clrscr();
}

// Тест 2 - изтриване на първия ред
void test_delline_first(void) {
  clrscr();
  gotoxy(1, 1);
  cprintf("Line 1 - THIS WILL BE DELETED");
  gotoxy(1, 2);
  cprintf("Line 2");
  gotoxy(1, 3);
  cprintf("Line 3");

  gotoxy(1, 23);
  cprintf("Press any key to delete Line 1...");
  getch();

  gotoxy(1, 1);
  delline();
  // Очаквано: Line 2 се мести на ред 1, Line 3 на ред 2

  gotoxy(1, 23);
  cprintf("Press any key...");
  getch();
  clrscr();
}

// Тест 3 - изтриване на последния ред
void test_delline_last(void) {
  clrscr();
  gotoxy(1, 1);
  cprintf("Line 1");
  gotoxy(1, 2);
  cprintf("Line 2");
  gotoxy(1, 3);
  cprintf("Line 3 - THIS WILL BE DELETED");

  gotoxy(1, 23);
  cprintf("Press any key to delete Line 3...");
  getch();

  gotoxy(1, 3);
  delline();
  // Очаквано: Line 3 изчезва, празен ред на негово място

  gotoxy(1, 23);
  cprintf("Press any key...");
  getch();
  clrscr();
}

// Тест 4 - многократно изтриване
void test_delline_multiple(void) {
  clrscr();
  gotoxy(1, 1);
  cprintf("Line 1");
  gotoxy(1, 2);
  cprintf("Line 2");
  gotoxy(1, 3);
  cprintf("Line 3");
  gotoxy(1, 4);
  cprintf("Line 4");
  gotoxy(1, 5);
  cprintf("Line 5");

  gotoxy(1, 23);
  cprintf("Press any key to delete lines 2 and 3...");
  getch();

  gotoxy(1, 2);
  delline();
  gotoxy(1, 2);
  delline();
  // Очаквано: Line 1, Line 4, Line 5

  gotoxy(1, 23);
  cprintf("Press any key...");
  getch();
  clrscr();
}

// Тест 5 - базово вмъкване на ред
void test_insline_basic(void) {
  clrscr();
  gotoxy(1, 1);
  cprintf("Line 1");
  gotoxy(1, 2);
  cprintf("Line 2");
  gotoxy(1, 3);
  cprintf("Line 3");

  gotoxy(1, 23);
  cprintf("Press any key to insert line before Line 2...");
  getch();

  gotoxy(1, 2);
  insline();
  cprintf("INSERTED LINE");
  // Очаквано: Line 1, INSERTED LINE, Line 2, Line 3

  gotoxy(1, 23);
  cprintf("Press any key...");
  getch();
  clrscr();
}

// Тест 6 - вмъкване на първи ред
void test_insline_first(void) {
  clrscr();
  gotoxy(1, 1);
  cprintf("Line 1");
  gotoxy(1, 2);
  cprintf("Line 2");
  gotoxy(1, 3);
  cprintf("Line 3");

  gotoxy(1, 23);
  cprintf("Press any key to insert line before Line 1...");
  getch();

  gotoxy(1, 1);
  insline();
  cprintf("INSERTED FIRST");
  // Очаквано: INSERTED FIRST, Line 1, Line 2, Line 3

  gotoxy(1, 23);
  cprintf("Press any key...");
  getch();
  clrscr();
}

// Тест 7 - комбинация insline и delline
void test_insline_delline_combined(void) {
  clrscr();
  gotoxy(1, 1);
  cprintf("Line 1");
  gotoxy(1, 2);
  cprintf("Line 2");
  gotoxy(1, 3);
  cprintf("Line 3");

  gotoxy(1, 23);
  cprintf("Press any key to insert then delete...");
  getch();

  // Вмъкни ред преди Line 2
  gotoxy(1, 2);
  insline();
  cprintf("INSERTED");

  gotoxy(1, 23);
  cprintf("Inserted. Press any key to delete it...");
  getch();

  // Изтрий вмъкнатия ред
  gotoxy(1, 2);
  delline();
  // Очаквано: върна се към оригиналното състояние

  gotoxy(1, 23);
  cprintf("Press any key...");
  getch();
  clrscr();
}

// Тест 8 - insline запазва съдържанието на другите редове
void test_insline_preserves_content(void) {
  clrscr();
  gotoxy(1, 1);
  cprintf("AAAAAAAAAA");
  gotoxy(1, 2);
  cprintf("BBBBBBBBBB");
  gotoxy(1, 3);
  cprintf("CCCCCCCCCC");
  gotoxy(1, 4);
  cprintf("DDDDDDDDDD");

  gotoxy(1, 23);
  cprintf("Press any key to insert before line 2...");
  getch();

  gotoxy(1, 2);
  insline();
  cprintf("INSERTED");
  // Очаквано: A, INSERTED, B, C, D - нищо не се губи

  gotoxy(1, 23);
  cprintf("Press any key...");
  getch();
  clrscr();
}
