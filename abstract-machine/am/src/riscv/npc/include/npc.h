#ifndef ABSTRACT_MACHINE_NPC_H
#define ABSTRACT_MACHINE_NPC_H

#include <klib-macros.h>

#include ISA_H

# define npc_trap(code) asm volatile("mv a0, %0; ebreak" : :"r"(code))

#define MMIO_BASE 0xa0000000
#define DEVICE_BASE 0xa0000000
#define SERIAL_BASE 0x10000000

#define SERIAL_PORT     (SERIAL_BASE + 0x0000000) // 按题目要求设置为 0x10000000
#define RTC_ADDR        (DEVICE_BASE + 0x0000048)
#define KBD_ADDR        (DEVICE_BASE + 0x0000060)

#endif //ABSTRACT_MACHINE_NPC_H
