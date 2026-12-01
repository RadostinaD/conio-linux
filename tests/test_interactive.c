#include "myconio.h"
#include <stdio.h>

void run_paint_demo(void) {
  int x = 40, y = 12;
  int current_color = 37; // WHITE = ANSI foreground
  int ch;

  clrscr();

  gotoxy(1, 1);
  textcolor(33);      // yellow
  textbackground(40); // black
  cputs("Arrows: Draw | 1-8: Color | Q: Exit | Pos: ");

  while (1) {
    gotoxy(45, 1);
    textcolor(37);
    textbackground(40);
    cprintf("[%02d,%02d] ", x, y);

    gotoxy(x, y);
    textcolor(current_color);
    textbackground(current_color + 10);
    putch(' ');

    ch = getch();

    if (ch == 'q' || ch == 'Q')
      break;

    if (ch >= '1' && ch <= '8') {
      current_color = 30 + (ch - '1');
    }

    switch (ch) {
    case KEY_UP:
      if (y > 2)
        y--;
      break;
    case KEY_DOWN:
      if (y < 24)
        y++;
      break;
    case KEY_LEFT:
      if (x > 1)
        x--;
      break;
    case KEY_RIGHT:
      if (x < 80)
        x++;
      break;
    }
  }

  lowvideo();
  clrscr();
  gotoxy(1, 1);
}
