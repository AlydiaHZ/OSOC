#include <am.h>
#include <klib.h>
#include <stdarg.h>

#if !defined(__ISA_NATIVE__) || defined(__NATIVE_USE_KLIB__)

// 通用字符输出
typedef void (*put_fn)(void *ctx, char c);

// === 写入单字符到标准输出 printf ===
typedef struct {
  int cnt;
} printf_ctx;

static void putc_printf(void *ctx, char c) {
  printf_ctx *p = (printf_ctx *) ctx;
  putch(c);
  p->cnt++;
}

// === 写入单字符到缓冲区 sprintf ===
typedef struct {
  char *cur;
  int cnt;
} sprintf_ctx;

static void putc_sprintf(void *ctx, char c) {
  sprintf_ctx *p = (sprintf_ctx *) ctx;
  *(p->cur++) = c;
  p->cnt++;
}

// === 写入单字符到缓冲区 sprintf ===
typedef struct {
  char *cur;
  size_t cap;
  int cnt;
} snprintf_ctx;

static void putc_snprintf(void *ctx, char c) {
  snprintf_ctx *p = (snprintf_ctx *) ctx;
  if ((size_t) p->cnt + 1 < p->cap) {
    *(p->cur++) = c;
  }
  p->cnt++;
}

// 基础输出函数
static void out_str(put_fn putc, void *ctx, const char *s) {
  while (*s) putc(ctx, *s++);
}

static void out_padding(put_fn putc, void *ctx, int count, char pad) {
  while (count-- > 0)
    putc(ctx, pad);
}

static void out_hex(put_fn putc, void *ctx, unsigned d, int width, int zero_pad) {
  char buf[32];
  int i = 0;

  do {
    buf[i++] = "0123456789abcdef"[d & 0xf];
    d >>= 4;
  } while (d);

  int pad_len = width - i;
  if (pad_len < 0) pad_len = 0;

  char padchar = zero_pad ? '0' : ' ';

  out_padding(putc, ctx, pad_len, padchar);

  while (i--) putc(ctx, buf[i]);
}

static void out_dec(put_fn putc, void *ctx, long v, int width, int zero_pad) {
  char buf[32];
  int i = 0;

  int neg = (v < 0);
  if (neg) v = -v;

  do {
    buf[i++] = "0123456789"[v % 10];
    v /= 10;
  } while (v);

  if (neg) buf[i++] = '-';

  int pad_len = width - i;
  if (pad_len < 0) pad_len = 0;

  char padchar = zero_pad ? '0' : ' ';
  out_padding(putc, ctx, pad_len, padchar);

  while (i--) putc(ctx, buf[i]);
}

static void vformat(put_fn putc, void *ctx, const char *fmt, va_list ap) {
  while (*fmt) {
    if (*fmt != '%') {
      putc(ctx, *fmt++);
      continue;
    }

    fmt++;

    // %[0][width][]
    int zero_pad = 0;
    if (*fmt == '0') {
      zero_pad = 1;
      fmt++;
    }
    int width = 0;
    while (*fmt >= '0' && *fmt <= '9') {
      width = width * 10 + (*fmt - '0');
      fmt++;
    }

    // [l][]
    int is_long = 0;
    int is_long_long = 0;
    if (*fmt == 'l') {
      is_long = 1;
      fmt++;
      if (*fmt == 'l') {
        is_long_long = 1;
        fmt++;
      } else {
        is_long = 1;
      }
    }

    switch (*fmt) {
      case 'c': {
        char ch = (char) va_arg(ap, int);
        putc(ctx, ch);
        break;
      }
      case 's': {
        const char *s = va_arg(ap, const char *);
        if (!s) s = "(null)";
        out_str(putc, ctx, s);
        break;
      }
      case 'd': {
        if (is_long_long) {
          long long v = va_arg(ap, long long);
          out_dec(putc, ctx, v, width, zero_pad);
        } else if (is_long) {
          long v = va_arg(ap, long);
          out_dec(putc, ctx, v, width, zero_pad);
        } else {
          int v = va_arg(ap, int);
          out_dec(putc, ctx, v, width, zero_pad);
        }
        break;
      }
      case 'u': {
        if (is_long_long) {
          unsigned long long v = va_arg(ap, unsigned long long);
          out_dec(putc, ctx, v, width, zero_pad);
        } else if (is_long) {
          unsigned long v = va_arg(ap, unsigned long);
          out_dec(putc, ctx, v, width, zero_pad);
        } else {
          unsigned  v = va_arg(ap, unsigned );
          out_dec(putc, ctx, v, width, zero_pad);
        }
        break;
      }
      case 'x': {
        if (is_long) {
          unsigned long v = va_arg(ap, unsigned long);
          out_hex(putc, ctx, v, width, zero_pad);
        } else {
          unsigned v = va_arg(ap, unsigned);
          out_hex(putc, ctx, v, width, zero_pad);
        }
        break;
      }
      case 'p': {
        void *ptr = va_arg(ap, void *);
        out_str(putc, ctx, "0x");
        out_hex(putc, ctx, (uintptr_t) ptr, width, zero_pad);
        break;
      }
      default:
        putc(ctx, '%');
        putc(ctx, *fmt);
        break;
    }
    fmt++;
  }
  return;
}

int printf(const char *format, ...) {
  printf_ctx ctx = {0};
  va_list ap;
  va_start(ap, format);
  vformat(putc_printf, &ctx, format, ap);
  va_end(ap);
  return ctx.cnt;
}

int sprintf(char *str, const char *format, ...) {
  sprintf_ctx ctx = {str, 0};
  va_list ap;
  va_start(ap, format);
  vformat(putc_sprintf, &ctx, format, ap);
  va_end(ap);
  *ctx.cur = '\0';
  return ctx.cnt;
}

int snprintf(char *str, size_t size, const char *format, ...) {
  if (size == 0) return 0;

  snprintf_ctx ctx = {str, size, 0};
  va_list ap;
  va_start(ap, format);
  vformat(putc_snprintf, &ctx, format, ap);
  va_end(ap);

  size_t idx = (size_t)(ctx.cur - str);
  if (idx < size)
    str[idx] = '\0';
  else
    str[size - 1] = '\0';

  return ctx.cnt;
}

int vsprintf(char *str, const char *format, va_list ap) {
  sprintf_ctx ctx = { str, 0 };
  vformat(putc_sprintf, &ctx, format, ap);
  *ctx.cur = '\0';
  return ctx.cnt;
}

int vsnprintf(char *str, size_t size, const char *format, va_list ap) {
  if (size == 0) return 0;

  snprintf_ctx ctx = { str, size, 0 };
  vformat(putc_snprintf, &ctx, format, ap);

  size_t idx = ctx.cur - str;
  if (idx < size)
    str[idx] = '\0';
  else
    str[size - 1] = '\0';

  return ctx.cnt;
}

#endif
