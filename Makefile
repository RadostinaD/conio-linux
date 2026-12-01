CC = gcc
CFLAGS = -std=c99 -Wall -Wextra -I./include

LIB = libmyconio.a

# библиотека
SRC = src/myconio.c
OBJ = src/myconio.o

# тестове
TEST_SRC = tests/main_test.c \
           tests/test_clrscr.c \
           tests/test_gotoxy.c \
           tests/test_wherex_wherey.c \
           tests/test_textcolor.c \
           tests/test_highvideo_lowvideo.c \
           tests/test_delline_insline.c \
           tests/test_kbhit.c \
           tests/test_getch_getche.c \
           tests/test_putch.c \
           tests/test_cputs_cprintf.c\
		tests/test_interactive.c

TEST_OBJ = $(TEST_SRC:.c=.o)

TARGET = program

all: $(LIB) $(TARGET)

# библиотека
$(OBJ): $(SRC)
	$(CC) $(CFLAGS) -c $< -o $@

$(LIB): $(OBJ)
	ar rcs $@ $^

# правило за всички .c -> .o
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

# линкване
$(TARGET): $(TEST_OBJ) $(LIB)
	$(CC) $(TEST_OBJ) -L. -lmyconio -o $(TARGET)

clean:
	rm -f $(OBJ) $(TEST_OBJ) $(LIB) $(TARGET)
	rm -f src/*.o tests/*.o program libmyconio.a
