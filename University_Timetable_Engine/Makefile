CC=gcc
CFLAGS=-std=c11 -Wall -Wextra -O2
LIBS=-lcomctl32 -lcomdlg32 -lgdi32 -luser32

all: timetable.exe

timetable.exe: src/main.c
	$(CC) $(CFLAGS) -mwindows src/main.c -o timetable.exe $(LIBS)

clean:
	del timetable.exe
