FILES = kernel.c stdio.c
CFLAGS = -m32 -ffreestanding -nostdlib -Wall -fno-stack-protector
LDFLAGS = -m elf_i386 -T linker.ld

OBJS = obj_files/boot.o $(patsubst %.c,obj_files/%.o,$(FILES))

all: factos.iso run

obj_files/boot.o: src/asm/boot.asm
	nasm -f elf32 $< -o $@

obj_files/%.o: src/c/%.c
	gcc $(CFLAGS) -c $< -o $@

kernel.bin: $(OBJS) linker.ld
	ld $(LDFLAGS) -o $@ $(OBJS)

factos.iso: kernel.bin
	cp kernel.bin iso/boot/kernel.bin
	grub-mkrescue -o $@ iso/

run: factos.iso
	qemu-system-i386 -cdrom $<

clean:
	rm -f obj_files/*.o kernel.bin factos.iso iso/boot/kernel.bin