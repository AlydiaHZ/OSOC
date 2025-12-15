#include <elf.h>
#include <fcntl.h>
#include <unistd.h>
#include <common.h>
#include <utils.h>

#ifdef CONFIG_FTRACE

static FuncSymbol *func_symbol; // 函数符号表
static int func_cnt; // 符号表行数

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
      char *strtab_data = (char *)malloc(strtab->sh_size);
      lseek(fd, strtab->sh_offset, SEEK_SET);
      int ret = read(fd, strtab_data, strtab->sh_size);
      Assert(ret > 0, "Cannot parse string table");

      // 读取符号表
      int sym_count = sh->sh_size / sh->sh_entsize;
      Elf32_Sym *syms = (Elf32_Sym *)malloc(sh->sh_size);
      lseek(fd, sh->sh_offset, SEEK_SET);
      ret = read(fd, syms, sh->sh_size);
      Assert(ret > 0, "Cannot parse symbol table");

      FuncSymbol *funcs = (FuncSymbol *)malloc(sym_count * sizeof(FuncSymbol));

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
        funcs[cnt].size = sym->st_size;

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

char *get_function_symbol(paddr_t addr) {
  for (int i = 0; i < func_cnt; i++) {
    if (addr >= func_symbol[i].value && addr < (func_symbol[i].value + func_symbol[i].size))
      return func_symbol[i].name;
  }
  return " ";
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
  Elf32_Shdr *shdrs =(Elf32_Shdr *) malloc(ehdr.e_shnum * sizeof(Elf32_Shdr));
  lseek(fd, ehdr.e_shoff, SEEK_SET);
  ret = read(fd, shdrs, ehdr.e_shnum * sizeof(Elf32_Shdr));
  Assert(ret > 0, "Cannot parse section headers in elf file %s", elf_file);

  // step3. 解析 节名字符串表 (.shstrtab)
  Elf32_Shdr *shstr_sh = &shdrs[ehdr.e_shstrndx];
  char *shstr = (char *)malloc(shstr_sh->sh_size);
  lseek(fd, shstr_sh->sh_offset, SEEK_SET);
  ret = read(fd, shstr, shstr_sh->sh_size);
  Assert(ret > 0, "Cannot parse program headers in elf file %s", elf_file);
  printf("%s", shstr);

  // step4. 解析 符号表 (.symtab)
  func_symbol = parse_func_symbol(fd, shdrs, ehdr.e_shnum, &func_cnt);

//  for (int i = 0; i < func_cnt; i++) {
//    printf("%-10s %lu 0x%08x\n",
//           func_symbol[i].name,
//           func_symbol[i].size,
//           func_symbol[i].value);
//  }

  close(fd);
  free(shstr);
  free(shdrs);
  Log("Parse elf file successfully :)");
}

FuncStack *func_stack; // 函数调用栈

void init_func_stack(int initCap) {
  func_stack =(FuncStack *) malloc(sizeof(FuncStack));
  Assert(func_stack != NULL, "Failed to allocate func_stack");

  func_stack->data =(FuncFrame *) malloc(sizeof(FuncFrame) * initCap);
  Assert(func_stack->data != NULL, "Failed to allocate func_stack->data");

  func_stack->top = -1;
  func_stack->capacity = initCap;
}

static void expandStack() {
  func_stack->capacity *= 2;
  func_stack->data =(FuncFrame *) realloc(func_stack->data, sizeof(FuncFrame) * func_stack->capacity);
}

void delete_func_stack() {
  if (func_stack == NULL) return;
  free(func_stack->data);
  free(func_stack);
  func_stack = NULL;
}

static void print_call_line(paddr_t pc, int indent, paddr_t dnpc) {
  char buf[256];
  char *p = buf;

  p += snprintf(p, sizeof(buf) - (p - buf), "0x%x: ", pc);

  if (indent > 0) {
    if (indent >= sizeof(buf) - (p - buf)) indent = sizeof(buf) - (p - buf) - 1;
    memset(p, ' ', indent);
    p += indent;
  }

  snprintf(p, sizeof(buf) - (p - buf), "call [%s@0x%x]\n", get_function_symbol(dnpc), dnpc);

  log_write("%s", buf);
}

static void print_ret_line(paddr_t pc, int indent, paddr_t dnpc) {
  char buf[256];
  char *p = buf;

  p += snprintf(p, sizeof(buf) - (p - buf), "0x%x: ", pc);

  if (indent > 0) {
    if (indent >= sizeof(buf) - (p - buf)) indent = sizeof(buf) - (p - buf) - 1;
    memset(p, ' ', indent);
    p += indent;
  }

  snprintf(p, sizeof(buf) - (p - buf), "ret  [%s]\n", get_function_symbol(dnpc));

  log_write("%s", buf);
}

void push_func_stack(paddr_t pc, paddr_t dnpc) {
  if (func_stack->top + 1 == func_stack->capacity) {
    expandStack();
  }

  func_stack->top++;
  func_stack->data[func_stack->top].pc = pc;
  func_stack->data[func_stack->top].dnpc = dnpc;

  int indent = func_stack->top * 2;
  print_call_line(pc, indent, dnpc);
}

void pop_func_stack(paddr_t pc, paddr_t dnpc) {
  if (func_stack->top < 0) {
    print_ret_line(pc, 0, dnpc);
    return;
  }

  int indent = func_stack->top * 2;

  print_ret_line(pc, indent, dnpc);

  func_stack->top--;
}

void print_func_stack() {
//  printf("-------------- function stack  --------------\n");

  for(int i = 0; i < func_stack->top; i++) {
//    printf("%s\n", get_function_symbol(func_stack->data[i].dnpc));
  }
}

#else

void push_func_stack(paddr_t pc, paddr_t dnpc) {
}

void pop_func_stack(paddr_t pc, paddr_t dnpc) {
}

#endif