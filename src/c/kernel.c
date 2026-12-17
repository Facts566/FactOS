volatile char* vga = (char*)0xB8000;

void kmain() {
    const char* msg = "FactOS";

    for(int i = 0; i < 80*25; i++) {
        vga[i*2] = ' ';
        vga[i*2+1] = 0x0F;
    }

    int i = 0;
    while(msg[i] != '\0') {
        vga[i*2] = msg[i];
        vga[i*2+1] = 0x0F;
        i++;
    }

    while(1) {
        __asm__("hlt");
    }
}