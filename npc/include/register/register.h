#ifndef __RISCV_REG_H__
#define __RISCV_REG_H__

#include <common.h>

extern VlUnpacked<IData, 32> gpr;

void reg_display();

#endif
