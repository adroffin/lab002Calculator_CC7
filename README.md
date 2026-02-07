Layers:
Al realizar la separacion correspondiente, terminamos teniendo 3 de estas mismas:
-User level: Contiene la logica principal de la aplicacion y como su nombre lo dice, es la capa que interactua con el usuario. Interactua con las de alto nivel proporcionadas por las librerias.

-Library level: Capa que actua como intermediario entre la logica principal de la aplicacion (el usuario) y el sistema operativo/hardware. Proporcionando funciones implementadas especificamente para un entorno sin sistema operativo ni librerias estandar.

-OS Level: Es la capa mas baja del sistema y la unica que interactua directamente con el hardware (en este caso, QEMU). Implementa toda la parte de comunicacion UART y conversion de datos.


Como trabajan las funciones segun la capa:
-(User/main.c)
La funcion main utiliza las funciones PRINT y READ para comunicarse con el usuario. La lógica del programa (suma de números, lectura de datos, impresión de resultados) se realiza completamente en esta capa, sin conocimiento de cómo funciona el UART ni del hardware.

-(Library/stdio.c)
PRINT interpreta una cadena de formato y convierte los datos a texto.
READ interpreta el formato y convierte texto recibido en datos.

Ambas funciones utilizan funciones del OS Layer para la comunicación real con UART.

-(OS/os.c)
UART:
uart_putc()
uart_puts()
uart_getc()
uart_gets_input()

Conversión:
uart_atoi()
uart_itoa()
uart_atof()

Las funciones acceden directamente a los registros de memoria del UART utilizando direcciones físicas del hardware emulado por QEMU. No existe sistema operativo, ni drivers externos. Todo el control es directo sobre el hardware.