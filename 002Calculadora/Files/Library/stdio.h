#ifndef STDIO_H
#define STDIO_H

#include <stdarg.h> // se manejan los argumentos en una funcion cuando no se conoce el numero de argumentos

 void PRINT(const char * buffer, ...);
 void READ(const char * buffer, ...);

#endif // STDIO_H