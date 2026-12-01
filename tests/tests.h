/**
 * @file tests.h
 * @brief Прототипи на тестовите модули и системните валидации.
 * * Този файл обединява всички диагностични функции, разпределени по категории:
 * - Екранно управление (Clear Screen, Line insertion/deletion)
 * - Позициониране (Cursor movement)
 * - Визуални ефекти (Colors, High/Low Video)
 * - Интерактивни демо версии (Simple Paint)
 *
 * @author Radostina Dimitrova
 * @date 2026
 *
*/

#ifndef TESTS_H
#define TESTS_H

// clrscr тестове
void test_clrscr_color(void);
void test_clrscr_cursor_reset(void);
void test_clrscr_multiple(void);

// gotoxy тестове
void test_gotoxy_boundaries(void);
void test_gotoxy_precision(void);
void test_gotoxy_after_cprintf(void);
void test_gotoxy_no_erase(void);

// wherex/wherey тестове
void test_wherex_wherey_basic(void);
void test_wherex_wherey_after_cprintf(void);
void test_wherex_wherey_save_restore(void);
void test_wherey_rows(void);
void test_wherex_cols(void);
void test_wherex_wherey_multiple(void);

// textcolor тестове
void test_textcolor_all(void);
void test_color_combinations(void);
void test_color_invalid(void);
void test_color_persists(void);
void test_color_reset_after_clrscr(void);

// textbackground тестове
void test_textbackground_all(void);

// highvideo/lowvideo тестове
void test_highvideo_lowvideo_basic(void);
void test_highvideo_lowvideo_colors(void);
void test_highvideo_persists(void);
void test_highvideo_lowvideo_toggle(void);
void test_highvideo_lowvideo_background(void);
void test_highvideo_after_clrscr(void);

// delline/insline тестове
void test_delline_basic(void);
void test_delline_first(void);
void test_delline_last(void);
void test_delline_multiple(void);
void test_insline_basic(void);
void test_insline_first(void);
void test_insline_delline_combined(void);
void test_insline_preserves_content(void);

// kbhit тестове
void test_kbhit_basic(void);
void test_kbhit_no_consume(void);
void test_kbhit_game_loop(void);

// getch/getche тестове
void test_getche(void);
void test_getch_basic(void);
void test_getch_no_echo(void);
void test_getch_special_keys(void);
void test_getche_basic(void);
void test_getche_echo(void);
void test_getch_vs_getche(void);

// putch тестове
void test_putch_basic(void);
void test_putch_color(void);
void test_putch_frame(void);

// cputs тестове
void test_cputs_basic(void);
void test_cputs_color(void);
void test_cputs_null(void);

// cprintf тестове
void test_cprintf_basic(void);
void test_cprintf_color(void);
void test_cprintf_long(void);
void test_cprintf_return(void);

//interactive тест
void run_paint_demo(void);

#endif
