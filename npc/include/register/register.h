#ifndef __RISCV_REG_H__
#define __RISCV_REG_H__

#include <common.h>

void reg_display();

word_t reg_str2val(const char *s, bool *success);

#endif
