#include "stdio.h"
#include "os.h"
#include "string.h"

#define INPUT_BUF 64

// helpers para no ponerlo todo en el switch
static void print_int(int value) {
    char buf[16];
    uart_itoa(value, buf);
    uart_puts(buf);
}

static void print_float(float value) {
    int ip = (int)value;
    int dp = (int)((value - ip) * 100.0f);
    if (dp < 0) dp = -dp;

    print_int(ip);
    uart_putc('.');
    if (dp < 10) uart_putc('0');
    print_int(dp);
}

// PRINT
void PRINT(const char *format, ...) {
    va_list args;
    va_start(args, format);

    while (*format) {
        if (*format == '%') {
            format++;
            switch (*format) {

                case 's': {   // string
                    char *s = va_arg(args, char *);
                    uart_puts(s);
                    break;
                }

                case 'd': {   // int
                    int d = va_arg(args, int);
                    print_int(d);
                    break;
                }

                case 'f': {   // float
                    double f = va_arg(args, double); // promotion
                    print_float((float)f);
                    break;
                }

                case '%': {   // %%
                    uart_putc('%');
                    break;
                }

                default:
                    uart_putc('%');
                    uart_putc(*format);
                    break;
            }
        } 
        else {
            uart_putc(*format);
        }
        format++;
    }

    va_end(args);
}

// READ
void READ(const char *format, ...) {
    va_list args;
    va_start(args, format);

    char buffer[INPUT_BUF];

    while (*format) {
        if (*format == '%') {
            format++;
            switch (*format) {

                case 's': {   // string
                    char *out = va_arg(args, char *);
                    uart_gets_input(buffer, INPUT_BUF);
                    my_strncpy(out, buffer, INPUT_BUF);
                    break;
                }

                case 'd': {   // int
                    int *d = va_arg(args, int *);
                    uart_gets_input(buffer, INPUT_BUF);
                    *d = uart_atoi(buffer);
                    break;
                }

                case 'f': {   // float
                    float *f = va_arg(args, float *);
                    uart_gets_input(buffer, INPUT_BUF);
                    *f = uart_atof(buffer);   // OS layer
                    break;
                }

                default:
                    break;
            }
        }
        format++;
    }

    va_end(args);
}