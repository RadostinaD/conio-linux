/**
 * @file myconio.h
 * @brief Основен интерфейс на библиотеката за управление на Linux текстова конзола.
 * * Предоставя функции за директно позициониране на курсора, управление на цветове,
 * работа с видео режими и неблокиращ вход от клавиатурата (kbhit/getch).
 * Реализирана за работа в среда на Ubuntu Linux.
 * * @author Radostina Dimitrova
 * @date 2026
 */

#ifndef MYCONIO_H
#define MYCONIO_H
#define KEY_UP    72
#define KEY_DOWN  80
#define KEY_LEFT  75
#define KEY_RIGHT 77
#define KEY_F1    59
#define KEY_F2    60
#define KEY_F3    61
#define KEY_F4    62

void clrscr(void);
void gotoxy(int x, int y);
int wherex(void);
int wherey(void);
void delline(void);
void insline(void);
void textcolor(int color);
void textbackground(int color);
void highvideo(void);
void lowvideo(void);
int kbhit(void);
int getch(void);
int getche(void);
int putch(int c);
int cputs(const char *str);
int cprintf(const char *format, ...);
void conio_cleanup(void);
void conio_init(void);


#endif
