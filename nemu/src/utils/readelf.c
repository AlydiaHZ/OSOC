#include <elf.h>
#include <fcntl.h>
#include <unistd.h>
#include <common.h>
#include <utils.h>

static FuncSymbol *func_symbol; // 函数符号表

void print_elf_header(const Elf32_Ehdr *hdr) {
  printf("Magic:   ");
  for (int i = 0; i < EI_NIDENT; i++)
    printf("%02x ", hdr->e_ident[i]);
  printf("ELF Header:\n");

  printf("  Class:                             %d\n", hdr->e_ident[EI_CLASS]);
  printf("  Data:                              %d\n", hdr->e_ident[EI_DATA]);
  printf("  Version:                           %d\n", hdr->e_ident[EI_VERSION]);
  printf("  OS/ABI:                            %d\n", hdr->e_ident[EI_OSABI]);
  printf("  ABI Version:                       %d\n", hdr->e_ident[EI_ABIVERSION]);

  printf("  Type:                              %u\n", hdr->e_type);
  printf("  Machine:                           %u\n", hdr->e_machine);
  printf("  Version:                           %u\n", hdr->e_version);

  printf("  Entry point address:               0x%x\n", hdr->e_entry);
  printf("  Start of program headers:          %u (bytes into file)\n", hdr->e_phoff);
  printf("  Start of section headers:          %u (bytes into file)\n", hdr->e_shoff);

  printf("  Flags:                             %u\n", hdr->e_flags);
  printf("  Size of this header:               %u (bytes)\n", hdr->e_ehsize);
  printf("  Size of program headers:           %u (bytes)\n", hdr->e_phentsize);
  printf("  Number of program headers:         %u\n", hdr->e_phnum);
  printf("  Size of section headers:           %u (bytes)\n", hdr->e_shentsize);
  printf("  Number of section headers:         %u\n", hdr->e_shnum);
  printf("  Section header string table index: %u\n", hdr->e_shstrndx);
}

FuncSymbol *parse_func_symbol(int fd, Elf32_Shdr *shdrs, int shnum, int *out_count) {
  *out_count = 0;

  for (int i = 0; i < shnum; i++) {
    Elf32_Shdr *sh = &shdrs[i];

    if (sh->sh_type == SHT_SYMTAB) {

      // .symtab 对应的字符串表 (.strtab)
      Elf32_Shdr *strtab = &shdrs[sh->sh_link];

      // 读取节区头
      char *strtab_data = malloc(strtab->sh_size);
      lseek(fd, strtab->sh_offset, SEEK_SET);
      int ret = read(fd, strtab_data, strtab->sh_size);
      Assert(ret > 0, "Cannot parse string table");

      // 读取符号表
      int sym_count = sh->sh_size / sh->sh_entsize;
      Elf32_Sym *syms = malloc(sh->sh_size);
      lseek(fd, sh->sh_offset, SEEK_SET);
      ret = read(fd, syms, sh->sh_size);
      Assert(ret > 0, "Cannot parse symbol table");

      FuncSymbol *funcs = malloc(sym_count * sizeof(FuncSymbol));

      int cnt = 0;

      for (int j = 0; j < sym_count; j++) {
        Elf32_Sym *sym = &syms[j];

        unsigned char type = ELF32_ST_TYPE(sym->st_info);
        if (type != STT_FUNC)
          continue;

        const char *name = strtab_data + sym->st_name;

        if (*name == '\0')
          continue;

        funcs[cnt].name = strdup(name);
        funcs[cnt].value = sym->st_value;
        funcs[cnt].info = sym->st_info;

        cnt++;
      }

      free(syms);
      free(strtab_data);

      *out_count = cnt;
      return funcs;
    }
  }

  return NULL;
}

void init_readelf(const char *elf_file) {
  int fd = open(elf_file, O_RDONLY);
  if (fd < 0) {
    Log("Seems like you don't need to parse elf files :<");
    return;
  }

  // step0. 读取 elf 文件
  Elf32_Ehdr ehdr;
  int ret = read(fd, &ehdr, sizeof(ehdr));
  Assert(ret > 0, "Cannot parse elf file %s", elf_file);

  // step1. 解析 elf 头部
//  print_elf_header(&ehdr);

  // step2. 解析 section headers
  Elf32_Shdr *shdrs = malloc(ehdr.e_shnum * sizeof(Elf32_Shdr));
  lseek(fd, ehdr.e_shoff, SEEK_SET);
  ret = read(fd, shdrs, ehdr.e_shnum * sizeof(Elf32_Shdr));
  Assert(ret > 0, "Cannot parse section headers in elf file %s", elf_file);

  // step3. 解析 节名字符串表 (.shstrtab)
  Elf32_Shdr *shstr_sh = &shdrs[ehdr.e_shstrndx];
  char *shstr = malloc(shstr_sh->sh_size);
  lseek(fd, shstr_sh->sh_offset, SEEK_SET);
  ret = read(fd, shstr, shstr_sh->sh_size);
  Assert(ret > 0, "Cannot parse program headers in elf file %s", elf_file);
  printf("%s", shstr);

  int func_cnt;
  // step4. 解析 符号表 (.symtab)
  func_symbol = parse_func_symbol(fd, shdrs, ehdr.e_shnum, &func_cnt);

  for (int i = 0; i < func_cnt; i++) {
    printf("%-10s  0x%08x\n",
           func_symbol[i].name,
           func_symbol[i].value);
  }

  close(fd);
  free(shstr);
  free(shdrs);
  Log("Parse elf file successfully :)");
}

static FuncStack *func_stack; // 函数调用栈

void