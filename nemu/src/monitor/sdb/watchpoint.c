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

#include "sdb.h"
#include <isa.h>

#define NR_WP 32

static WP wp_pool[NR_WP] = {};
static WP *head = NULL, *free_ = NULL;

void init_wp_pool() {
  int i;
  for (i = 0; i < NR_WP; i++) {
    wp_pool[i].NO = i;
    wp_pool[i].next = (i == NR_WP - 1 ? NULL : &wp_pool[i + 1]);
  }

  head = NULL;
  free_ = wp_pool;
}

// 在头部新增节点
WP *new_wp() {
  if (free_ == NULL) {
    assert(0 && "内存池不足");
  }

  // 从空闲链表中取出一个节点
  WP *wp = free_;
  free_ = free_->next;

  // 插入到使用链表中
  wp->next = head;
  head = wp;

  return wp;
}

void free_wp(WP *wp) {
  if (wp == NULL || head == NULL) {
    assert(0);
  }
  free(wp->expr);
  if (head == wp) {
    // 如果头节点就是wp, 直接删除
    head = head->next;
  } else {
    // 找到前一个节点
    WP *prev = head;
    while (prev->next != NULL && prev->next != wp) {
      prev = prev->next;
    }
    // 删除节点
    if (prev->next == wp) {
      prev->next = wp->next;
    }
  }
  // 放入空闲链表中
  wp->next = free_;
  free_ = wp;
}

// 比较监视点
bool comp_wp() {
  if (head == NULL) return false;

  WP *wp = head;
  bool success = false;
  bool triggered = false;
  while (wp) {
    success = true;
    word_t new_val = expr(wp->expr, &success);
    assert(success);

    if (wp->last_val != new_val) {
      printf("Trigger watchpoint #%d:\n", wp->NO);
      printf("PC: 0x%02x \n", cpu.pc);
      printf("Old value: 0x%02x \n", wp->last_val);
      printf("New value: 0x%02x\n", new_val);
      wp->last_val = new_val;
      triggered = true;
    }
    wp = wp->next;
  }

  return triggered;
}

// 查询监视点
void info_wp() {
  WP *wp = head;
  if (wp == NULL) {
    printf("No watchpoints\n");
    return;
  }
  printf("Num\tExpr\t\tLast Value\n");
  while (wp) {
    printf("%d\t%s\t\t%02x\n", wp->NO, wp->expr, wp->last_val);
    wp = wp->next;
  }
}

// 删除监视点
void delete_wp(int no) {
  WP *wp = head;

  while (wp) {
    if (wp->NO == no) {
      free_wp(wp);
      printf("Deleted watchpoint: %d\n", no);
      return;
    }
    wp = wp->next;
  }

  printf("No such watchpoint: %d\n", no);
}