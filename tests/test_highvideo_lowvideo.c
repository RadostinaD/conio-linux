#include "myconio.h"
#include "tests.h"

// Тест 1 - базов highvideo и lowvideo
void test_highvideo_lowvideo_basic(void) {
  clrscr();
  gotoxy(1, 1);
  lowvideo();
  cprintf("lowvideo  - dim text");
  gotoxy(1, 2);
  highvideo();
  cprintf("highvideo - bright text");
  gotoxy(1, 3);
  lowvideo();
  cprintf("lowvideo  - dim text again");

  gotoxy(1, 23);
  cprintf("Press any key...");
  getch();
  clrscr();
}

// Тест 2 - highvideo/lowvideo с различни цветове
void test_highvideo_lowvideo_colors(void) {
  clrscr();
  gotoxy(1, 1);
  textcolor(31);
  lowvideo();
  cprintf("RED   lowvideo");
  gotoxy(1, 2);
  textcolor(31);
  highvideo();
  cprintf("RED   highvideo");
  gotoxy(1, 4);
  textcolor(32);
  lowvideo();
  cprintf("GREEN lowvideo");
  gotoxy(1, 5);
  textcolor(32);
  highvideo();
  cprintf("GREEN highvideo");
  gotoxy(1, 7);
  textcolor(33);
  lowvideo();
  cprintf("YELLOW lowvideo");
  gotoxy(1, 8);
  textcolor(33);
  highvideo();
  cprintf("YELLOW highvideo");
  gotoxy(1, 10);
  textcolor(34);
  lowvideo();
  cprintf("BLUE  lowvideo");
  gotoxy(1, 11);
  textcolor(34);
  highvideo();
  cprintf("BLUE  highvideo");

  textcolor(37);
  gotoxy(1, 23);
  cprintf("Press any key...");
  getch();
  clrscr();
}

// Тест 3 - highvideo/lowvideo се запазва след gotoxy
void test_highvideo_persists(void) {
  clrscr();
  highvideo();
  gotoxy(1, 1);
  cprintf("bright line 1");
  gotoxy(1, 2);
  cprintf("bright line 2 - same intensity");
  gotoxy(1, 3);
  cprintf("bright line 3 - same intensity");

  lowvideo();
  gotoxy(1, 5);
  cprintf("dim line 1");
  gotoxy(1, 6);
  cprintf("dim line 2 - same intensity");
  gotoxy(1, 7);
  cprintf("dim line 3 - same intensity");

  gotoxy(1, 23);
  cprintf("Press any key...");
  getch();
  clrscr();
}

// Тест 4 - многократно превключване
void test_highvideo_lowvideo_toggle(void) {
  clrscr();

  for (int i = 1; i <= 10; i++) {
    gotoxy(1, i);
    if (i % 2 == 0) {
      highvideo();
      cprintf("Line %d - highvideo", i);
    } else {
      lowvideo();
      cprintf("Line %d - lowvideo", i);
    }
  }

  gotoxy(1, 23);
  cprintf("Press any key...");
  getch();
  clrscr();
}

// Тест 5 - highvideo/lowvideo с фон
void test_highvideo_lowvideo_background(void) {
  clrscr();
  textcolor(37);

  gotoxy(1, 1);
  textbackground(44);
  lowvideo();
  cprintf("BLUE background lowvideo ");

  gotoxy(1, 3);
  textbackground(44);
  highvideo();
  cprintf("BLUE background highvideo");

  gotoxy(1, 5);
  textbackground(41);
  lowvideo();
  cprintf("RED background lowvideo  ");

  gotoxy(1, 7);
  textbackground(41);
  highvideo();
  cprintf("RED background highvideo ");

  textbackground(40);
  gotoxy(1, 23);
  cprintf("Press any key...");
  getch();
  clrscr();
}

// Тест 6 - highvideo след clrscr
void test_highvideo_after_clrscr(void) {
  clrscr();
  highvideo();
  gotoxy(1, 1);
  cprintf("highvideo before clrscr");

  gotoxy(1, 23);
  cprintf("Press any key...");
  getch();
  clrscr();

  gotoxy(1, 1);
  cprintf("Should still be highvideo after clrscr");

  gotoxy(1, 23);
  cprintf("Press any key...");
  getch();
  clrscr();
}
