#include <elf.h>
#include <fcntl.h>
#include <unistd.h>
#include <common.h>
#include <utils.h>

static Stack *elf_stack; //

void print_elf_header(const Elf32_Ehdr *hdr) {
  printf("Magic:   ");
  for (int i = 0; i < EI_NIDENT; i++)
    printf("%02x ", hdr->e_ident[i]);
  printf("\n");

  printf("Class:                             %d\n", hdr->e_ident[EI_CLASS]);
  printf("Data:                              %d\n", hdr->e_ident[EI_DATA]);
  printf("Version:                           %d\n", hdr->e_ident[EI_VERSION]);
  printf("OS/ABI:                            %d\n", hdr->e_ident[EI_OSABI]);
  printf("ABI Version:                       %d\n", hdr->e_ident[EI_ABIVERSION]);

  printf("Type:                              %u\n", hdr->e_type);
  printf("Machine:                           %u\n", hdr->e_machine);
  printf("Version:                           %u\n", hdr->e_version);

  printf("Entry point address:               0x%x\n", hdr->e_entry);
  printf("Start of program headers:          %u (bytes)\n", hdr->e_phoff);
  printf("Start of section headers:          %u (bytes)\n", hdr->e_shoff);

  printf("Flags:                             %u\n", hdr->e_flags);
  printf("Size of this header:               %u (bytes)\n", hdr->e_ehsize);
  printf("Size of program headers:           %u\n", hdr->e_phentsize);
  printf("Number of program headers:         %u\n", hdr->e_phnum);
  printf("Size of section headers:           %u\n", hdr->e_shentsize);
  printf("Number of section headers:         %u\n", hdr->e_shnum);
  printf("Section header string table index: %u\n", hdr->e_shstrndx);
}

void init_readelf(const char *elf_file) {
  int fd = open(elf_file, O_RDONLY);
  if (fd < 0) {
    Log("Seems like you don't need to parse elf files :<");
    return;
  }

  Elf32_Ehdr ehdr;
  int ret = read(fd, &ehdr, sizeof(ehdr));
  Assert(ret > 0, "Cannot open %s", elf_file);

  if (ehdr.e_ident[EI_MAG0] != ELFMAG0 ||
      ehdr.e_ident[EI_MAG1] != ELFMAG1 ||
      ehdr.e_ident[EI_MAG2] != ELFMAG2 ||
      ehdr.e_ident[EI_MAG3] != ELFMAG3) {
    Assert(false, "Not an elf file.");
  }

  print_elf_header(&ehdr);

  close(fd);
  Log("Parse elf file successfully :)");
}

void () {

}