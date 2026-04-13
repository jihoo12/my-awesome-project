#include <stdio.h>
#include <elf.h>
#include <fcntl.h>
#include <unistd.h>

int main(int argc, char *argv[]) {
    if (argc < 2) return 1;

    int fd = open(argv[1], O_RDONLY);
    Elf64_Ehdr header;

    // Read the ELF header from the start of the file
    read(fd, &header, sizeof(header));

    // Check if it's actually an ELF file
    if (header.e_ident[EI_MAG0] != ELFMAG0 || header.e_ident[EI_MAG1] != 'E') {
        printf("Not a valid ELF file.\n");
        return 1;
    }

    printf("ELF Header Info:\n");
    printf("  Entry point address:  0x%lx\n", header.e_entry);
    printf("  Start of program headers: %ld bytes\n", header.e_phoff);
    printf("  Start of section headers: %ld bytes\n", header.e_shoff);
    printf("  Size of this header:  %d bytes\n", header.e_ehsize);

    close(fd);
    return 0;
}