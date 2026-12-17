#include "stdio.h"

volatile char* vga = (char*)0xB8000;

char display[25][80];
char colors[25][80];

int cursor_x = 0;
int cursor_y = 0;

void clear(void) {
    for(int y = 0; y < 25; y++) {
        for(int x = 0; x < 80; x++) {
            display[y][x] = ' ';
            colors[y][x] = 0x0F;
        }
    }
    cursor_x = 0;
    cursor_y = 0;
}

void flush(void) {
    for(int y = 0; y < 25; y++) {
        for(int x = 0; x < 80; x++) {
            int idx = (y * 80 + x) * 2;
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

    if(cursor_x >= 80) {
        cursor_x = 0;
        cursor_y++;
    }

    if(cursor_y >= 25) {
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