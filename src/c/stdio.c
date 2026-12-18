#include "stdio.h"

volatile char* vga = (char*)VIDEOMEMORY_ADDRESS;

char display[CONSOLE_LINES][CONSOLE_SYMBOLS];
char colors[CONSOLE_LINES][CONSOLE_SYMBOLS];

int cursor_x = 0;
int cursor_y = 0;

void clear(void) {
    for(int y = 0; y < CONSOLE_LINES; y++) {
        for(int x = 0; x < CONSOLE_SYMBOLS; x++) {
            display[y][x] = ' ';
            colors[y][x] = WHITE;
        }
    }
    cursor_x = 0;
    cursor_y = 0;
}

void flush(void) {
    for(int y = 0; y < CONSOLE_LINES; y++) {
        for(int x = 0; x < CONSOLE_SYMBOLS; x++) {
            int idx = (y * CONSOLE_SYMBOLS + x) * 2;
            vga[idx] = display[y][x];
            vga[idx+1] = colors[y][x];
        }
    }
}

void put_char(char c) {
    if(c == '\n') {
        cursor_x = 0;
        cursor_y++;
    } else {
        display[cursor_y][cursor_x] = c;
        cursor_x++;
    }

    if(cursor_x >= CONSOLE_SYMBOLS) {
        cursor_x = 0;
        cursor_y++;
    }

    if(cursor_y >= CONSOLE_LINES) {
        cursor_y = 24;
    }
}

void print(const char* msg) {
    int i = 0;
    while(msg[i] != '\0') {
        put_char(msg[i]);
        i++;
    }
    flush();
}

void println(const char* msg) {
    print(msg);
    print("\n");
}

void end(void) {
    while(1) {
        __asm__("hlt");
    }
}