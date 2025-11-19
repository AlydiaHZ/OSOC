#include <am.h>
#include <klib.h>
#include <klib-macros.h>
#include <stdarg.h>

#if !defined(__ISA_NATIVE__) || defined(__NATIVE_USE_KLIB__)

// 字符
static void out_char(char **out, int *cnt, char c) {
  **out = c;
  (*out)++;
  (*cnt)++;
}

// 字符串
static void out_str(char **out, int *cnt, const char *s) {
  while (*s) out_char(out, cnt, *s++);
}

// 十进制
static void out_dec(char **out, int *cnt, int d) {
  char buf[32];
  int i = 0;
  unsigned x; // 转无符号

  if (d < 0) {
    out_char(out, cnt, '-');
    x = -d;
  } else {
    x = d;
  }

  do {
    buf[i++] = '0' + x % 10;
    x /= 10;
  } while (x);

  while (i--) out_char(out, cnt, buf[i]);
}

// 十六进制
static void out_hex(char **out, int *cnt, unsigned d) {
  char buf[32];
  int i = 0;
  const char *hex = "0123456789abcdef";

  do {
    buf[i++] = hex[d & 0xf];
    d >>= 4;
  } while (d);

  while (i--) out_char(out, cnt, buf[i]);
}

int printf(const char *fmt, ...) {
  panic("Not implemented");
}

int vsprintf(char *out, const char *fmt, va_list ap) {
  char *cur = out;
  int cnt = 0;

  while (*fmt) {
    if (*fmt != '%') {
      out_char(&cur, &cnt, *fmt++);
      continue;
    }
    fmt++;
    switch (*fmt) {
      case 's': {
        const char *s = va_arg(ap, const char *);
        if (!s) s = "(null)";
        out_str(&cur, &cnt, s);
        break;
      }
      case 'd': {
        int d = va_arg(ap, int);
        out_dec(&cur, &cnt, d);
        break;
      }
      case 'x': {
        unsigned d = va_arg(ap, unsigned);
        out_hex(&cur, &cnt, d);
        break;
      }
      default:
        out_char(&cur, &cnt, '%');
        out_char(&cur, &cnt, *fmt);
    }
    fmt++;
  }
  *cur = '\0';
  return cnt;
}

int sprintf(char *out, const char *fmt, ...) {
  va_list ap;
  va_start(ap, fmt);
  int ret = vsprintf(out, fmt, ap);
  va_end(ap);
  return ret;
}

int snprintf(char *out, size_t n, const char *fmt, ...) {
  panic("Not implemented");
}

int vsnprintf(char *out, size_t n, const char *fmt, va_list ap) {
  panic("Not implemented");
}

#endif
