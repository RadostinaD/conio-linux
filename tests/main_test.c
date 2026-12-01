#include "myconio.h"
#include "tests.h"
#include <stdlib.h>

static void wait_key(void) {
  cputs("\n\nPress any key...");
  getch();
}

/* ---------- SCREEN ---------- */
static void screen_menu(void) {
  int ch;
  do {
    clrscr();
    cputs("Screen control\n\n");
    cputs("1. test_clrscr_cursor_reset\n");
    cputs("2. test_clrscr_color\n");
    cputs("0. Back\n\nChoice: ");

    ch = getch();
    clrscr();

    switch (ch) {
    case '1':
      test_clrscr_cursor_reset();
      wait_key();
      break;
    case '2':
      test_clrscr_color();
      wait_key();
      break;
    }

  } while (ch != '0');
}

/* ---------- CURSOR ---------- */
static void cursor_menu(void) {
  int ch;
  do {
    clrscr();
    cputs("Cursor control\n\n");
    cputs("1. test_gotoxy_precision\n");
    cputs("2. test_wherex_wherey_after_cprintf\n");
    cputs("0. Back\n\nChoice: ");

    ch = getch();
    clrscr();

    switch (ch) {
    case '1':
      test_gotoxy_precision();
      wait_key();
      break;
    case '2':
      test_wherex_wherey_after_cprintf();
      wait_key();
      break;
    }

  } while (ch != '0');
}

/* ---------- COLORS ---------- */
static void color_menu(void) {
  int ch;
  do {
    clrscr();
    cputs("Colors and video modes\n\n");
    cputs("1. test_textcolor_all\n");
    cputs("2. test_textbackground_all\n");
    cputs("3. test_highvideo_lowvideo_basic\n");
    cputs("0. Back\n\nChoice: ");

    ch = getch();
    clrscr();

    switch (ch) {
    case '1':
      test_textcolor_all();
      wait_key();
      break;
    case '2':
      test_textbackground_all();
      wait_key();
      break;
    case '3':
      test_highvideo_lowvideo_basic();
      wait_key();
      break;
    }

  } while (ch != '0');
}

/* ---------- INPUT ---------- */
static void input_menu(void) {
  int ch;
  do {
    clrscr();
    cputs("Input functions\n\n");
    cputs("1. test_getch_basic\n");
    cputs("2. test_getch_no_echo\n");
    cputs("3. test_getch_special_keys\n");
    cputs("4. test_getche_echo\n");
    cputs("5. test_kbhit_basic\n");
    cputs("0. Back\n\nChoice: ");

    ch = getch();
    clrscr();

    switch (ch) {
    case '1':
      test_getch_basic();
      wait_key();
      break;
    case '2':
      test_getch_no_echo();
      wait_key();
      break;
    case '3':
      test_getch_special_keys();
      wait_key();
      break;
    case '4':
      test_getche_echo();
      wait_key();
      break;
    case '5':
      test_kbhit_basic();
      wait_key();
      break;
    }

  } while (ch != '0');
}

/* ---------- OUTPUT ---------- */
static void output_menu(void) {
  int ch;
  do {
    clrscr();
    cputs("Output functions\n\n");
    cputs("1. test_putch_basic\n");
    cputs("2. test_cputs_basic\n");
    cputs("3. test_cprintf_basic\n");
    cputs("0. Back\n\nChoice: ");

    ch = getch();
    clrscr();

    switch (ch) {
    case '1':
      test_putch_basic();
      wait_key();
      break;
    case '2':
      test_cputs_basic();
      wait_key();
      break;
    case '3':
      test_cprintf_basic();
      wait_key();
      break;
    }

  } while (ch != '0');
}

/* ---------- LINE OPS ---------- */
static void line_menu(void) {
  int ch;
  do {
    clrscr();
    cputs("Line operations\n\n");
    cputs("1. test_delline_basic\n");
    cputs("2. test_insline_basic\n");
    cputs("0. Back\n\nChoice: ");

    ch = getch();
    clrscr();

    switch (ch) {
    case '1':
      test_delline_basic();
      wait_key();
      break;
    case '2':
      test_insline_basic();
      wait_key();
      break;
    }

  } while (ch != '0');
}

/* ---------- MAIN MENU ---------- */
void run_tests_menu(void) {
  int ch;
  do {
    clrscr();
    cputs("MYCONIO TEST MENU\n\n");
    cputs("1. Screen control\n");
    cputs("2. Cursor control\n");
    cputs("3. Colors and video modes\n");
    cputs("4. Input functions\n");
    cputs("5. Output functions\n");
    cputs("6. Line operations\n");
    cputs("7. Interactive paint demo\n");
    cputs("0. Exit\n\nChoice: ");

    ch = getch();

    switch (ch) {
    case '1':
      screen_menu();
      break;
    case '2':
      cursor_menu();
      break;
    case '3':
      color_menu();
      break;
    case '4':
      input_menu();
      break;
    case '5':
      output_menu();
      break;
    case '6':
      line_menu();
      break;
    case '7':
      run_paint_demo();
      break;
    }

  } while (ch != '0');

  clrscr();
}

/* ---------- MAIN ---------- */
int main(void) {
  run_tests_menu();
  return 0;
}
