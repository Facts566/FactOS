#ifndef stdio
#define stdio

// Constants of magic numbers 
#define VIDEOMEMORY_ADDRESS 0xB8000
#define CONSOLE_SYMBOLS 80
#define CONSOLE_LINES 25
#define WHITE 0x0F

// Define functions
void clear(void);
void flush(void);
void put_char(char c);
void print(const char* msg);
void println(const char* msg);
void end(void);

#endif