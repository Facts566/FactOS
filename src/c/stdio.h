#ifndef stdio
#define stdio

#define VIDEOMEMORY_ADDRESS 0xB8000
#define CONSOLE_SYMBOLS 80
#define CONSOLE_LINES 25
#define WHITE 0x0F

void clear(void);
void flush(void);
void put_char(char c);
void print(const char* msg);
void println(const char* msg);
void end(void);

#endif