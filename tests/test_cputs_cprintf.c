#include "myconio.h"
#include "tests.h"
#include <stddef.h>

void test_cputs_basic(void) {
  clrscr();
  gotoxy(1, 1);
  cputs("cputs test:");
  gotoxy(1, 3);
  cputs("Hello from cputs");
  gotoxy(1, 5);
  cputs("Second line");

  gotoxy(1, 23);
  cprintf("Press any key...");
  getch();
  clrscr();
}

// Тест 2 - cputs с цвят
void test_cputs_color(void) {
  clrscr();
  gotoxy(1, 1);
  textcolor(31);
  cputs("RED text with cputs");
  gotoxy(1, 3);
  textcolor(32);
  cputs("GREEN text with cputs");
  gotoxy(1, 5);
  textcolor(33);
  cputs("YELLOW text with cputs");
  gotoxy(1, 7);
  textcolor(34);
  cputs("BLUE text with cputs");
  textcolor(37);

  gotoxy(1, 23);
  cprintf("Press any key...");
  getch();
  clrscr();
}

// Тест 3 - cputs NULL
void test_cputs_null(void) {
  clrscr();
  gotoxy(1, 1);
  cprintf("cputs NULL test:");
  gotoxy(1, 3);
  int ret = cputs(NULL);
  cprintf("cputs(NULL) returned: %d", ret);
  // Очаквано: -1

  gotoxy(1, 23);
  cprintf("Press any key...");
  getch();
  clrscr();
}

void test_cprintf_basic(void) {
  clrscr();
  gotoxy(1, 1);
  cprintf("int: %d", 42);
  gotoxy(1, 3);
  cprintf("float: %.2f", 3.14);
  gotoxy(1, 5);
  cprintf("string: %s", "hello");
  gotoxy(1, 7);
  cprintf("char: %c", 'A');
  gotoxy(1, 9);
  cprintf("multiple: %d + %d = %d", 10, 20, 30);

  gotoxy(1, 23);
  cprintf("Press any key...");
  getch();
  clrscr();
}

// Тест 2 - cprintf с цвят
void test_cprintf_color(void) {
  clrscr();
  textcolor(31);
  gotoxy(1, 1);
  cprintf("RED: %d", 1);
  textcolor(32);
  gotoxy(1, 3);
  cprintf("GREEN: %d", 2);
  textcolor(33);
  gotoxy(1, 5);
  cprintf("YELLOW: %d", 3);
  textcolor(37);

  gotoxy(1, 23);
  cprintf("Press any key...");
  getch();
  clrscr();
}

// Тест 3 - cprintf дълъг стринг
void test_cprintf_long(void) {
  clrscr();
  gotoxy(1, 1);
  cprintf("Long string test:");
  gotoxy(1, 3);
  cprintf("ABCDEFGHIJKLMNOPQRSTUVWXYZ abcdefghijklmnopqrstuvwxyz 0123456789");

  gotoxy(1, 23);
  cprintf("Press any key...");
  getch();
  clrscr();
}

// Тест 4 - cprintf връща броя символи
void test_cprintf_return(void) {
  clrscr();
  gotoxy(1, 1);
  cprintf("cprintf return value test:");
  gotoxy(1, 3);
  int ret = cprintf("Hello World");
  gotoxy(1, 5);
  cprintf("cprintf returned: %d", ret);
  // Очаквано: 11 (броя символи в "Hello World")

  gotoxy(1, 23);
  cprintf("Press any key...");
  getch();
  clrscr();
}
