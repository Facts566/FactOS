#include "stdio.h"

// Videomemory address 
volatile char* vga = (char*)VIDEOMEMORY_ADDRESS;

// Characters and colors buffers
char display[CONSOLE_LINES][CONSOLE_SYMBOLS];
char colors[CONSOLE_LINES][CONSOLE_SYMBOLS];

// The position of the next character
int cursor_x = 0;
int cursor_y = 0;

// Clear background function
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

// Vga loading from buffers function
void flush(void) {
    for(int y = 0; y < CONSOLE_LINES; y++) {
        for(int x = 0; x < CONSOLE_SYMBOLS; x++) {
            int idx = (y * CONSOLE_SYMBOLS + x) * 2;
            vga[idx] = display[y][x];
            vga[idx+1] = colors[y][x];
        }
    }
}

// Print character function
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

// Print string function
void print(const char* msg) {
    int i = 0;
    while(msg[i] != '\0') {
        put_char(msg[i]);
        i++;
    }
    flush();
}

// Print int function
void print_int(int num) {
    int is_negative = 0;
    int i = 0;
    char nums_buffer[11];

    if (num == 0) {
        put_char('0');
        return;
    }

    if (num < 0) {
        is_negative = 1;
        num = -num;
    }

    if (is_negative) put_char('-');

    while(num > 0) {
        nums_buffer[i++] = '0' + (num % 10);
        num /= 10;
    }

    while(--i >= 0) {
        put_char(nums_buffer[i]);
    }
    flush();
}

// Print string with new line function
void println(const char* msg) {
    print(msg);
    print("\n");
}

// Processor stop function
void end(void) {
    while(1) {
        __asm__("hlt");
    }
}