#include <dlfcn.h>
#include <capstone/capstone.h>
#include <common.h>

static csh handle;

static size_t (*cs_disasm_dl)(
  csh handle,
  const uint8_t *code,
  size_t code_size,
  uint64_t address,
  size_t count,
  cs_insn **insn
);

static void (*cs_free_dl)(cs_insn *insn, size_t count);

void init_disasm() {
  void *dl_handle;
  dl_handle = dlopen("tools/capstone/repo/libcapstone.so.5", RTLD_LAZY);
  assert(dl_handle);

  using cs_open_t = cs_err (*)(cs_arch arch, cs_mode mode, csh *handle);
  cs_open_t cs_open_dl;

  cs_open_dl = reinterpret_cast<cs_open_t>(dlsym(dl_handle, "cs_open"));
  assert(cs_open_dl);

  using cs_disasm_t = size_t (*)(csh, const uint8_t *, size_t, uint64_t, size_t, cs_insn **);
  cs_disasm_dl = reinterpret_cast<cs_disasm_t>(dlsym(dl_handle, "cs_disasm"));
  assert(cs_disasm_dl);

  using cs_free_t = void (*)(cs_insn *, size_t);
  cs_free_dl = reinterpret_cast<cs_free_t>(dlsym(dl_handle, "cs_free"));
  assert(cs_free_dl);

  cs_arch arch = CS_ARCH_RISCV;
  cs_mode mode = (cs_mode)(CS_MODE_RISCV32 | CS_MODE_RISCVC);

  int ret = cs_open_dl(arch, mode, &handle);
  assert(ret == CS_ERR_OK);
}

void disassemble(char *str, int size, uint32_t pc, uint8_t *code, int nbyte) {
  cs_insn *insn;
  size_t count = cs_disasm_dl(handle, code, nbyte, pc, 0, &insn);
  assert(count == 1);
  int ret = snprintf(str, size, "%s", insn->mnemonic);

  int space_len = 8 - ret;
  if (space_len < 0) space_len = 0;
  memset(str + ret, ' ', space_len);
  ret += space_len;

  if (insn->op_str[0] != '\0') {
    snprintf(str + ret, size - ret, "%s", insn->op_str);
  }
  cs_free_dl(insn, count);
}
