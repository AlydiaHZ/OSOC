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

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <assert.h>
#include <string.h>

#define MAX_NUM 20
#define MAX_DEPTH 10
#define BUF_SIZE 65536

// this should be enough
static char buf[BUF_SIZE] = {};
static char code_buf[BUF_SIZE + 128] = {}; // a little larger than `buf`
int buf_p = 0; // 缓冲指针
int first_gen = 0; // 防止生成单独数字
static char *code_format =
  "#include <stdio.h>\n"
  "int main() { "
  "  unsigned result = %s; "
  "  printf(\"%%u\", result); "
  "  return 0; "
  "}";

// 生成随机数
uint32_t choose(uint32_t n) {
  return rand() % n;
}

// 向 buf 里写一个字符
void gen(char c) {
  assert(buf_p < BUF_SIZE - 1);
  buf[buf_p++] = c;
  buf[buf_p] = '\0';  // 保持字符串结尾
}

// 向 buf 里写一个字符串
void gen_str(const char *s) {
  while (*s) gen(*s++);
}

// 生成随机数
void gen_num() {
  char num_str[32];
  sprintf(num_str, "%u", rand() % MAX_NUM);
  gen_str(num_str);
}

// 生成随机操作符
void gen_rand_op() {
  char ops[] = {'+', '-', '*', '/'};
  gen(ops[choose(4)]);
}

static void gen_rand_expr() {
  // 限制表达式长度
  if (buf_p > 20) {
    gen_num();
    return;
  }

  uint32_t ran = choose(10);

  // 首次强制生成表达式
  if (first_gen) {
    first_gen = 0;
    ran = 8;
  }

  // 减少生成括号概率
  if (ran < 7) {
    gen_num();
  } else if (ran > 7) {
    gen_rand_expr();
    gen_rand_op();
    gen_rand_expr();
  } else {
    gen('(');
    gen_rand_expr();
    gen(')');
  }
}

int main(int argc, char *argv[]) {
  int seed = time(0);
  srand(seed);
  int loop = 1;
  if (argc > 1) {
    sscanf(argv[1], "%d", &loop);
  }
  int i;
  for (i = 0; i < loop; i++) {
    buf_p = 0;
    first_gen = 1;
    gen_rand_expr();
    first_gen = 0;

    sprintf(code_buf, code_format, buf);

    FILE *fp = fopen("/tmp/.code.c", "w");
    assert(fp != NULL);
    fputs(code_buf, fp);
    fclose(fp);

    int ret = system("gcc -Werror /tmp/.code.c -o/tmp/.expr");
    if (ret != 0) {
      i--;
      continue;
    }

    fp = popen("/tmp/.expr", "r");
    assert(fp != NULL);

    int result;
    ret = fscanf(fp, "%d", &result);
    pclose(fp);

    printf("%u %s\n", result, buf);
  }
  return 0;
}
