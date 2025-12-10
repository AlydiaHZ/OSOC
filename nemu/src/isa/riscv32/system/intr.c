/***************************************************************************************
* Copyright (c) 2014-2024 Zihao Yu, Nanjing University
*
* NEMU is licensed under Mulan PSL v2.
* You can use this software according to the terms and conditions of the Mulan PSL v2.
* You may obtain a copy of Mulan PSL v2 at:
*          http://license.coscl.org.cn/MulanPSL2
*
* THIS SOFTWARE IS PROVIDED ON AN "AS IS" BASIS, WITHOUT WARRANTIES OF ANY KIND,
* EITHER EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO NON-INFRINGEMENT,
* MERCHANTABILITY OR FIT FOR A PARTICULAR PURPOSE.
*
* See the Mulan PSL v2 for more details.
***************************************************************************************/

#include <isa.h>
#include <stdio.h>

IFDEF(CONFIG_ETRACE, RingBuf *exce_rb);

word_t isa_raise_intr(word_t NO, vaddr_t epc) {
  /* TODO: Trigger an interrupt/exception with ``NO''.
   * Then return the address of the interrupt/exception vector.
   */
  //  1.将当前PC值保存到mepc寄存器
  cpu.csr[MEPC] = epc;
  //  2.在mcause寄存器中设置异常号
  cpu.csr[MCAUSE] = 0x0000000b;
  cpu.csr[MSTATUS] = 0x1800;

#ifdef CONFIG_ETRACE
  write_rb(exce_rb, "mcause: %d, mstauts: %d at mepc: %d", cpu.csr[MCAUSE], cpu.csr[MSTATUS], cpu.csr[MEPC]);
#endif

  //  3.从mtvec寄存器中取出异常入口地址, 跳转到异常入口地址
  return cpu.csr[MTVEC];
}

word_t isa_query_intr() {
  return INTR_EMPTY;
}
