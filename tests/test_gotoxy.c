#include "myconio.h"
#include "tests.h"

void test_gotoxy_boundaries(void) {
  clrscr();

  // Горен ляв ъгъл
  gotoxy(1, 1);
  cprintf("(1,1)");

  // Горен десен ъгъл
  gotoxy(76, 1);
  cprintf("(76,1)");

  // Долен ляв ъгъл
  gotoxy(1, 24);
  cprintf("(1,24)");

  // Долен десен ъгъл
  gotoxy(71, 24);
  cprintf("(71,24)");

  // Среда на екрана
  gotoxy(40, 12);
  cprintf("(40,12)");

  getch();
  clrscr();
}

// Тест 5 - gotoxy точност при многократно позициониране
void test_gotoxy_precision(void) {
  clrscr();

  // Всеки символ на различна позиция
  gotoxy(1, 1);
  putch('A');
  gotoxy(5, 1);
  putch('B');
  gotoxy(10, 1);
  putch('C');
  gotoxy(15, 1);
  putch('D');
  gotoxy(20, 1);
  putch('E');
  // Очаквано: A    B    C    D    E  (с точни разстояния)

  // Колони
  gotoxy(10, 3);
  putch('1');
  gotoxy(10, 4);
  putch('2');
  gotoxy(10, 5);
  putch('3');
  gotoxy(10, 6);
  putch('4');
  // Очаквано: вертикална колона от цифри

  getch();
  clrscr();
}

// Тест 6 - gotoxy след cprintf не губи позиция
void test_gotoxy_after_cprintf(void) {
  clrscr();

  gotoxy(5, 5);
  cprintf("START");
  // Курсорът се е преместил след "START"

  gotoxy(5, 7); // трябва да е точно на ред 7
  cprintf("AFTER GOTOXY");

  gotoxy(5, 9);
  int x = wherex();
  int y = wherey();
  cprintf("Position: X=%d Y=%d", x, y);
  // Очаквано: X=5 Y=9

  getch();
  clrscr();
}

// Тест 7 - gotoxy не изтрива съдържанието
void test_gotoxy_no_erase(void) {
  clrscr();

  gotoxy(1, 1);
  cprintf("Line 1 content");
  gotoxy(1, 2);
  cprintf("Line 2 content");
  gotoxy(1, 3);
  cprintf("Line 3 content");

  // Позиционирай се върху съществуващ текст
  gotoxy(1, 2);
  // Текстът на ред 2 трябва да е непроменен
  getch();

  // Сега презапиши само част от ред 2
  gotoxy(1, 2);
  cprintf("OVERWRITTEN   ");
  // Очаквано: ред 2 е презаписан, редове 1 и 3 са непроменени

  getch();
  clrscr();
}
