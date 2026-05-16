#include <console.h>
#include <defs.h>
#include <stdio.h>

/* HIGH level console I/O */

/* *
 * cputch - writes a single character @c to stdout, and it will
 * increace the value of counter pointed by @cnt.
 * */
static void cputch(int c, int *cnt) {
    cons_putc(c);
    (*cnt)++;
}

/* *
 * vcprintf - format a string and writes it to stdout
 *
 * The return value is the number of characters which would be
 * written to stdout.
 *
 * Call this function if you are already dealing with a va_list.
 * Or you probably want cprintf() instead.
 * */
int vcprintf(const char *fmt, va_list ap) {
    int cnt = 0;
    vprintfmt((void *)cputch, &cnt, fmt, ap);
    return cnt;
}

/* *
 * cprintf - formats a string and writes it to stdout
 *
 * The return value is the number of characters which would be
 * written to stdout.
 * */
int cprintf(const char *fmt, ...) {
    va_list ap;
    int cnt;
    va_start(ap, fmt);
    cnt = vcprintf(fmt, ap);
    va_end(ap);
    return cnt;
}

/* cputchar - writes a single character to stdout */
void cputchar(int c) { cons_putc(c); }

/* *
 * cputs- writes the string pointed by @str to stdout and
 * appends a newline character.
 * */
int cputs(const char *str) {
    int cnt = 0;
    char c;
    while ((c = *str++) != '\0') {
        cputch(c, &cnt);
    }
    cputch('\n', &cnt);
    return cnt;
}

/* getchar - reads a single non-zero character from stdin */
int getchar(void) {
    int c;
    while ((c = cons_getc()) == 0) /* do nothing */;
    return c;
}

/* getchar_nonblock - reads a single character from stdin (0 if no input) */
int getchar_nonblock(void) {
    return cons_getc();
}

/* cwrite - writes exactly @len bytes from @buf to stdout */
int cwrite(const char *buf, size_t len) {
    int cnt = 0;
    for (size_t i = 0; i < len; i++) {
        cputch((unsigned char)buf[i], &cnt);
    }
    return cnt;
}

/* hexdump - prints memory in hex for debugging */
void hexdump(const void *data, size_t len) {
    const unsigned char *p = (const unsigned char *)data;
    for (size_t i = 0; i < len; i += 16) {
        cprintf("%p: ", p + i);
        for (size_t j = 0; j < 16; j++) {
            if (i + j < len) {
                cprintf("%02x ", (unsigned)p[i + j]);
            } else {
                cprintf("   ");
            }
        }
        cprintf("|");
        for (size_t j = 0; j < 16 && i + j < len; j++) {
            unsigned char ch = p[i + j];
            cputchar((ch >= ' ' && ch <= '~') ? ch : '.');
        }
        cprintf("|\n");
    }
}

/* ------------------ extra lines for practice ------------------ */

void stdio_demo_lines(void) {
    cprintf("[stdio] demo: dec=%d hex=%x ptr=%p\n", 123, 0xabc, stdio_demo_lines);
}

int cputs_repeat(const char *s, int times) {
    int total = 0;
    if (times <= 0) {
        return 0;
    }
    for (int i = 0; i < times; i++) {
        total += cputs(s);
    }
    return total;
}
