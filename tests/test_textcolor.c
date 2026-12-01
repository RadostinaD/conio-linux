#include "myconio.h"
#include "tests.h"

// Тест 1 - всички цветове на текста
void test_textcolor_all(void) {
  clrscr();
  gotoxy(1, 1);
  cprintf("textcolor test - all colors:");

  gotoxy(1, 3);
  textcolor(30);
  cprintf("30 - BLACK");
  gotoxy(1, 4);
  textcolor(31);
  cprintf("31 - RED");
  gotoxy(1, 5);
  textcolor(32);
  cprintf("32 - GREEN");
  gotoxy(1, 6);
  textcolor(33);
  cprintf("33 - YELLOW");
  gotoxy(1, 7);
  textcolor(34);
  cprintf("34 - BLUE");
  gotoxy(1, 8);
  textcolor(35);
  cprintf("35 - MAGENTA");
  gotoxy(1, 9);
  textcolor(36);
  cprintf("36 - CYAN");
  gotoxy(1, 10);
  textcolor(37);
  cprintf("37 - WHITE");

  textcolor(37);
  gotoxy(1, 23);
  cprintf("Press any key...");
  getch();
  clrscr();
}

// Тест 2 - всички цветове на фона
void test_textbackground_all(void) {
  clrscr();
  gotoxy(1, 1);
  cprintf("textbackground test - all colors:");

  textcolor(37);
  gotoxy(1, 3);
  textbackground(40);
  cprintf("40 - BLACK background  ");
  gotoxy(1, 4);
  textbackground(41);
  cprintf("41 - RED background    ");
  gotoxy(1, 5);
  textbackground(42);
  cprintf("42 - GREEN background  ");
  gotoxy(1, 6);
  textbackground(43);
  cprintf("43 - YELLOW background ");
  gotoxy(1, 7);
  textbackground(44);
  cprintf("44 - BLUE background   ");
  gotoxy(1, 8);
  textbackground(45);
  cprintf("45 - MAGENTA background");
  gotoxy(1, 9);
  textbackground(46);
  cprintf("46 - CYAN background   ");
  gotoxy(1, 10);
  textbackground(47);
  cprintf("47 - WHITE background  ");

  textbackground(40);
  textcolor(37);
  gotoxy(1, 23);
  cprintf("Press any key...");
  getch();
  clrscr();
}

// Тест 3 - комбинации цвят + фон
void test_color_combinations(void) {
  clrscr();
  gotoxy(1, 1);
  cprintf("Color combinations:");

  gotoxy(1, 3);
  textcolor(31);
  textbackground(44);
  cprintf("RED on BLUE        ");
  gotoxy(1, 4);
  textcolor(33);
  textbackground(41);
  cprintf("YELLOW on RED      ");
  gotoxy(1, 5);
  textcolor(30);
  textbackground(47);
  cprintf("BLACK on WHITE     ");
  gotoxy(1, 6);
  textcolor(37);
  textbackground(40);
  cprintf("WHITE on BLACK     ");
  gotoxy(1, 7);
  textcolor(36);
  textbackground(45);
  cprintf("CYAN on MAGENTA    ");

  textbackground(40);
  textcolor(37);
  gotoxy(1, 23);
  cprintf("Press any key...");
  getch();
  clrscr();
}

// Тест 4 - невалидни стойности
void test_color_invalid(void) {
  clrscr();
  gotoxy(1, 1);
  cprintf("Invalid color test:");

  textcolor(37);
  gotoxy(1, 3);
  cprintf("Before invalid color - WHITE");

  textcolor(10); // невалиден - не трябва да се случи нищо
  gotoxy(1, 4);
  cprintf("After invalid textcolor(10) - should be WHITE");

  textbackground(40);
  gotoxy(1, 5);
  cprintf("Before invalid background - BLACK");

  textbackground(10); // невалиден
  gotoxy(1, 6);
  cprintf("After invalid textbackground(10) - should be BLACK");

  gotoxy(1, 23);
  cprintf("Press any key...");
  getch();
  clrscr();
}

// Тест 5 - цветът се запазва след gotoxy
void test_color_persists(void) {
  clrscr();
  gotoxy(1, 1);
  cprintf("Color persistence test:");

  textcolor(31); // RED
  gotoxy(1, 3);
  cprintf("RED line 1");
  gotoxy(1, 4);
  cprintf("RED line 2 - same color");
  gotoxy(1, 5);
  cprintf("RED line 3 - same color");
  // Всичките три реда трябва да са червени

  textcolor(32); // GREEN
  gotoxy(1, 7);
  cprintf("GREEN line 1");
  gotoxy(1, 8);
  cprintf("GREEN line 2 - same color");

  textcolor(37);
  gotoxy(1, 23);
  cprintf("Press any key...");
  getch();
  clrscr();
}

// Тест 6 - нулиране на цвят след clrscr
void test_color_reset_after_clrscr(void) {
  clrscr();

  textcolor(31);
  textbackground(44);
  gotoxy(1, 1);
  cprintf("RED on BLUE - should disappear after clrscr");

  getch();
  clrscr();

  // След clrscr цветът трябва да е нулиран
  gotoxy(1, 1);
  cprintf("Should be default color after clrscr");

  gotoxy(1, 23);
  cprintf("Press any key...");
  getch();
  clrscr();
}
