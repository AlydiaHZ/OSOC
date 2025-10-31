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

/* We use the POSIX regex functions to process regular expressions.
 * Type 'man regex' for more information about POSIX regex functions.
 */
#include <regex.h>

enum {
  TK_NOTYPE = 256,
  TK_PLUS,
  TK_MIN,
  TK_TIME,
  TK_DIV,
  TK_LEFT_PAR,
  TK_RIGHT_PAR,
  TK_EQ,
  TK_NUM,
  TK_REG,
};

static struct rule {
  const char *regex;
  int token_type;
} rules[] = {
  {" +",                      TK_NOTYPE},
  {"\\+",                     TK_PLUS},
  {"\\-",                     TK_MIN},
  {"\\*",                     TK_TIME},
  {"\\/",                     TK_DIV},
  {"\\(",                     TK_LEFT_PAR},
  {"\\)",                     TK_RIGHT_PAR},
  {"==",                      TK_EQ},
  {"(0x[0-9A-Fa-f]+|[0-9]+)", TK_NUM},
  {"\\$[a-z$][a-z0-9]*",      TK_REG},
};

#define NR_REGEX ARRLEN(rules)

static regex_t re[NR_REGEX] = {};

/* Rules are used for many times.
 * Therefore we compile them only once before any usage.
 */
void init_regex() {
  int i;
  char error_msg[128];
  int ret;

  for (i = 0; i < NR_REGEX; i++) {
    ret = regcomp(&re[i], rules[i].regex, REG_EXTENDED);
    if (ret != 0) {
      regerror(ret, &re[i], error_msg, 128);
      panic("regex compilation failed: %s\n%s", error_msg, rules[i].regex);
    }
  }
}

typedef struct token {
  int type;
  char str[32];
} Token;

static Token tokens[32] __attribute__((used)) = {};
static int nr_token __attribute__((used)) = 0;

static bool make_token(char *e) {
  int position = 0;
  int i;
  regmatch_t pmatch;

  nr_token = 0;

  while (e[position] != '\0') {
    /* Try all rules one by one. */
    for (i = 0; i < NR_REGEX; i++) {
      if (regexec(&re[i], e + position, 1, &pmatch, 0) == 0 && pmatch.rm_so == 0) {
        char *substr_start = e + position;
        int substr_len = pmatch.rm_eo;

//        Log("match rules[%d] = \"%s\" at position %d with len %d: %.*s",
//            i, rules[i].regex, position, substr_len, substr_len, substr_start);

        position += substr_len;

        if (rules[i].token_type != TK_NOTYPE) {
          // 超出tokens下标
          if (nr_token > 31) {
            puts("expression is too long, 32 tokens at most");
            return false;
          }
          // 超出token长度
          if (substr_len > 31) {
            puts("token is too long, 32 bits at most");
            return false;
          }
          Token tok;

          tok.type = rules[i].token_type;
          strncpy(tok.str, substr_start, substr_len);
          tok.str[substr_len] = '\0';

          tokens[nr_token] = tok;
          nr_token++;
        }

        break;
      }
    }

    if (i == NR_REGEX) {
      printf("no match at position %d\n%s\n%*.s^\n", position, e, position, "");
      return false;
    }
  }

  return true;
}

bool is_operator(int op) {
  return op == TK_PLUS || op == TK_MIN || op == TK_TIME || op == TK_DIV;
}

int get_priority(int type) {
  if (type == TK_PLUS || type == TK_MIN) return 1;
  if (type == TK_TIME || type == TK_DIV) return 2;
  return 0;
}

int find_top_operator(uint8_t p, uint8_t q) {
  int op = -1; // 返回的位置
  int min = INT8_MAX; // 最小优先级
  int balance = 0; // 括号标识符

  for (int i = p; i <= q; i++) {
    Token tok = tokens[i];
    if (tok.type == TK_LEFT_PAR) balance++; // 括号开始
    else if (tok.type == TK_RIGHT_PAR) balance--; // 括号结束
    else if (balance == 0 && is_operator(tok.type)) { // 因为括号的优先级最高, 跳过括号里的所有表达式
      int pri = get_priority(tok.type);
      if (pri <= min) {
        min = pri;
        op = i;
      }
    }
  }

  return op;
}

bool check_parentheses(int p, int q) {
  //  "(2 - 1)"             true
  //  "(4 + 3 * (2 - 1))"   true
  //  "4 + 3 * (2 - 1)"     1.false, the whole expression is not surrounded by a matched pair of parentheses
  //  "(4 + 3)) * ((2 - 1)" 2.false, bad expression
  //  "(4 + 3) * (2 - 1)"   3.false, the leftmost TK_LEFT_PAR and the rightmost TK_RIGHT_PAR are not matched

  // 情况 1 头尾不是括号
  if (tokens[p].type != TK_LEFT_PAR || tokens[q].type != TK_RIGHT_PAR) return false;

  // 情况 2 右括号提前出现
  int balance = 0;
  for (int i = p; i <= q; i++) {
    if (tokens[i].type == TK_LEFT_PAR) balance++;
    else if (tokens[i].type == TK_RIGHT_PAR) balance--;
    if (balance < 0) return false;
  }
  // 右括号缺失
  if (balance != 0) return false;

  // 情况 3 括号不在最外层
  balance = 0;
  for (int i = p; i < q; i++) {
    if (tokens[i].type == TK_LEFT_PAR) balance++;
    else if (tokens[i].type == TK_RIGHT_PAR) balance--;
    if (balance == 0) return false;
  }

  return true;
}

uint32_t eval(int p, int q) {
  if (p > q) { // 错误
    assert(0);
  } else if (p == q) { // 返回数值
    assert(tokens[p].type == TK_NUM);
    return strtol(tokens[p].str, NULL, 0);
  } else if (check_parentheses(p, q) == true) { // 拆括号
    return eval(p + 1, q - 1);
  } else { // 运算
    int op = find_top_operator(p, q);
    uint32_t val1 = eval(p, op - 1);
    uint32_t val2 = eval(op + 1, q);

    switch (tokens[op].type) {
      case TK_PLUS:
        return val1 + val2;
      case TK_MIN:
        return val1 - val2;
      case TK_TIME:
        return val1 * val2;
      case TK_DIV:
        return val1 / val2;
      default:
        assert(0);
    }
  }
}

word_t expr(char *e, bool *success) {
  if (!make_token(e)) {
    *success = false;
    return 0;
  }

  printf("%s = ", e);
  uint32_t result = eval(0, nr_token - 1);
  printf(ANSI_FMT("%d\n", ANSI_FG_RED), result);

  return result;
}
