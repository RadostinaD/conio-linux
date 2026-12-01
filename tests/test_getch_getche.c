#include "myconio.h"
#include "tests.h"

// Тест 1 - базов getch
void test_getch_basic(void) {
  clrscr();
  gotoxy(1, 1);
  cprintf("getch test - press keys (ESC to exit)");

  int row = 3;
  int ch;
  do {
    gotoxy(1, row);
    cprintf("Press a key: ");
    ch = getch();
    cprintf("code: %d    ", ch);
    row++;
    if (row > 20) {
      clrscr();
      row = 3;
    }
  } while (ch != 27);
  clrscr();
}

// Тест 2 - getch не echo-ва
void test_getch_no_echo(void) {
  clrscr();
  gotoxy(1, 1);
  cprintf("getch no echo test:");
  gotoxy(1, 3);
  cprintf("Press a key - it should NOT appear on screen:");
  int ch = getch();
  gotoxy(1, 5);
  cprintf("You pressed code: %d", ch);
  // Очаквано: символът не се появява след двоеточието

  gotoxy(1, 23);
  cprintf("Press any key...");
  getch();
  clrscr();
}

// Тест 3 - getch специални клавиши
void test_getch_special_keys(void) {
  clrscr();
  gotoxy(1, 1);
  cprintf("Special keys test - press arrows and F keys (ESC to exit)");

  int row = 3;
  int ch;
  do {
    gotoxy(1, row);
    cprintf("Press a key: ");
    ch = getch();
    switch (ch) {
    case KEY_UP:
      cprintf("KEY_UP    (%d)", ch);
      break;
    case KEY_DOWN:
      cprintf("KEY_DOWN  (%d)", ch);
      break;
    case KEY_LEFT:
      cprintf("KEY_LEFT  (%d)", ch);
      break;
    case KEY_RIGHT:
      cprintf("KEY_RIGHT (%d)", ch);
      break;
    case KEY_F1:
      cprintf("KEY_F1    (%d)", ch);
      break;
    case KEY_F2:
      cprintf("KEY_F2    (%d)", ch);
      break;
    case KEY_F3:
      cprintf("KEY_F3    (%d)", ch);
      break;
    case KEY_F4:
      cprintf("KEY_F4    (%d)", ch);
      break;
    default:
      cprintf("code: %d        ", ch);
      break;
    }
    row++;
    if (row > 20) {
      clrscr();
      row = 3;
    }
  } while (ch != 27);
  clrscr();
}

// Тест 1 - базов getche
void test_getche_basic(void) {
  clrscr();
  gotoxy(1, 1);
  cprintf("getche test - press keys (ESC to exit)");

  int row = 3;
  int ch;
  do {
    gotoxy(1, row);
    cprintf("Press a key: ");
    ch = getche();
    cprintf(" -> code: %d    ", ch);
    row++;
    if (row > 20) {
      clrscr();
      row = 3;
    }
  } while (ch != 27);
  clrscr();
}

// Тест 2 - getche echo-ва само printable символи
void test_getche_echo(void) {
  clrscr();
  gotoxy(1, 1);
  cprintf("getche echo test:");
  gotoxy(1, 3);
  cprintf("Press 'a' - should appear: ");
  int ch = getche();
  gotoxy(1, 5);
  cprintf("code: %d", ch);

  gotoxy(1, 7);
  cprintf("Press Enter - should NOT appear: ");
  ch = getche();
  gotoxy(1, 9);
  cprintf("code: %d", ch);

  gotoxy(1, 11);
  cprintf("Press arrow - should NOT appear: ");
  ch = getche();
  gotoxy(1, 13);
  cprintf("code: %d", ch);

  gotoxy(1, 23);
  cprintf("Press any key...");
  getch();
  clrscr();
}

void test_getch_vs_getche(void) {
  clrscr();
  gotoxy(1, 1);
  cprintf("getch vs getche comparison:");

  gotoxy(1, 3);
  cprintf("getch  - press a key: ");
  int x = wherex();
  int y = wherey();
  int ch1 = getch();
  // Курсорът трябва да е на същата позиция - символът не се е появил
  int x2 = wherex();
  int y2 = wherey();
  int moved1 = (x == x2 && y == y2) ? 0 : 1;
  gotoxy(1, 5);
  cprintf("getch returned: %d | cursor moved: %s", ch1, moved1 ? "YES" : "NO");

  gotoxy(1, 7);
  cprintf("getche - press a key: ");
  int x3 = wherex();
  int y3 = wherey();
  int ch2 = getche();
  // Курсорът трябва да се е преместил - символът се е появил
  int x4 = wherex();
  int y4 = wherey();

  int moved2 = (x3 == x4 && y3 == y4) ? 0 : 1;
  gotoxy(1, 9);
  cprintf("getche returned: %d | cursor moved: %s", ch2, moved2 ? "YES" : "NO");

  // Очаквано:
  // getch  - cursor moved: NO
  // getche - cursor moved: YES (ако е printable символ)

  gotoxy(1, 23);
  cprintf("Press any key...");
  getch();
  clrscr();
}
