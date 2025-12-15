#ifndef __UTILS_H__
#define __UTILS_H__

#include <common.h>

// state
enum {
  NPC_RUNNING, NPC_END, NPC_ABORT, NPC_QUIT, NPC_STOP
};

typedef struct {
  int state;
  int halt_ret;
} NPC_State;

extern NPC_State npc_state;

// timer
uint64_t get_time();

// log
#define ANSI_FG_BLACK   "\33[1;30m"
#define ANSI_FG_RED     "\33[1;31m"
#define ANSI_FG_GREEN   "\33[1;32m"
#define ANSI_FG_YELLOW  "\33[1;33m"
#define ANSI_FG_BLUE    "\33[1;34m"
#define ANSI_FG_MAGENTA "\33[1;35m"
#define ANSI_FG_CYAN    "\33[1;36m"
#define ANSI_FG_WHITE   "\33[1;37m"
#define ANSI_BG_BLACK   "\33[1;40m"
#define ANSI_BG_RED     "\33[1;41m"
#define ANSI_BG_GREEN   "\33[1;42m"
#define ANSI_BG_YELLOW  "\33[1;43m"
#define ANSI_BG_BLUE    "\33[1;44m"
#define ANSI_BG_MAGENTA "\33[1;45m"
#define ANSI_BG_CYAN    "\33[1;46m"
#define ANSI_BG_WHITE   "\33[1;47m"
#define ANSI_NONE       "\33[0m"

#define ANSI_FMT(str, fmt) fmt str ANSI_NONE
#define FMT_WORD  "0x%08" PRIx32
#define FMT_PADDR "0x%08" PRIx32

void init_log(const char *log_file);

#define log_write(...) \
  do { \
    extern FILE *log_fp; \
    extern bool need_log(); \
    if (need_log() && log_fp != NULL) { \
      fprintf(log_fp, __VA_ARGS__); \
      fflush(log_fp); \
    } \
  } while (0)

#define _Log(color, fmt, ...) \
  do { \
    printf(ANSI_FMT("[%s:%d:%s] " fmt,  color) "\n", __FILE__, __LINE__, __func__,  ##__VA_ARGS__); \
    log_write("[%s:%d:%s] " fmt "\n", __FILE__, __LINE__, __func__,  ##__VA_ARGS__); \
  } while(0)

#define Log(fmt, ...)   _Log(ANSI_FG_BLUE, fmt, ##__VA_ARGS__)

#define Error(fmt, ...) _Log(ANSI_FG_RED , fmt, ##__VA_ARGS__)

#define Assert(cond, fmt, ...) \
  do { \
    if(!(cond)) { \
      Error(fmt, ## __VA_ARGS__); \
      extern void assert_fail_msg(); \
      assert_fail_msg();          \
      assert(cond); \
    } \
  } while(0)

#define panic(...) Assert(0, ##__VA_ARGS__)

// ringbuf
typedef struct {
  size_t capacity;  // 缓冲区最大值
  size_t head;      // 写入位置
  size_t count;     // 有效行数
  char name[128];   // 缓冲区名字
  char **lines;     // 动态字符串
} RingBuf;

RingBuf *init_rb(size_t capacity, const char *name);

void write_rb(RingBuf *rb, const char *fmt, ...);

void print_rb(const RingBuf *rb);

void delete_rb(RingBuf *rb);

// readelf
typedef struct {
  char *name;         // 函数名
  paddr_t value;      // 函数地址
  size_t size;
} FuncSymbol; // 符号表

void init_readelf(const char *elf_file);

typedef struct {
  paddr_t pc;    // 调用点
  paddr_t dnpc;  // 被调用函数入口地址
} FuncFrame;

typedef struct {
  FuncFrame *data;
  int top;      // 栈顶
  int capacity; // 当前容量
} FuncStack;

extern FuncStack *func_stack;

void init_func_stack(int initCap);

void delete_func_stack();

void push_func_stack(paddr_t pc, paddr_t dnpc);

void pop_func_stack(paddr_t pc, paddr_t dnpc);

void print_func_stack();

#endif

