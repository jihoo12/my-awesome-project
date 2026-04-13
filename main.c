#include <stdio.h>
#include <elf.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {
    if (argc < 2) return 1;

    int fd = open(argv[1], O_RDONLY);
    if (fd < 0) return 1;

    Elf64_Ehdr header;
    read(fd, &header, sizeof(header));

    // 1. Get the Section Header Table
    Elf64_Shdr *shdr = malloc(sizeof(Elf64_Shdr) * header.e_shnum);
    lseek(fd, header.e_shoff, SEEK_SET);
    read(fd, shdr, sizeof(Elf64_Shdr) * header.e_shnum);

    // 2. Get the Section Header String Table (.shstrtab)
    // This section contains the actual strings for names like ".text", ".data", etc.
    Elf64_Shdr shstrtab_hdr = shdr[header.e_shstrndx];
    char *shstrtab = malloc(shstrtab_hdr.sh_size);
    lseek(fd, shstrtab_hdr.sh_offset, SEEK_SET);
    read(fd, shstrtab, shstrtab_hdr.sh_size);

    // 3. Iterate through sections to find ".text"
    for (int i = 0; i < header.e_shnum; i++) {
        char *name = &shstrtab[shdr[i].sh_name];
        
        if (strcmp(name, ".text") == 0) {
            printf("Found .text section!\n");
            printf("  Offset:       0x%lx\n", shdr[i].sh_offset);
            printf("  Size:         %lu bytes\n", shdr[i].sh_size);
            printf("  Virtual Addr: 0x%lx\n", shdr[i].sh_addr);
            
            // If you wanted to read the actual machine code:
            // char *code = malloc(shdr[i].sh_size);
            // lseek(fd, shdr[i].sh_offset, SEEK_SET);
            // read(fd, code, shdr[i].sh_size);
            break;
        }
    }

    free(shdr);
    free(shstrtab);
    close(fd);
    return 0;
}