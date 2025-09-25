=======================================
INSTRUCCIONES DE COMPILACIÓN Y EJECUCIÓN
=======================================

1. Compilación:
----------------
Abre la terminal en la carpeta donde está el archivo main.cpp y ejecuta:

    g++ main.cpp -o a.exe

Esto generará un ejecutable llamado a.exe.

2. Ejecución con redirección de archivos:
------------------------------------------
Para ejecutar el programa tomando la entrada desde un archivo llamado 'procesos'
y guardar la salida en un archivo llamado 'salida', usa:

    a.exe < proceso1.txt > salida.txt
o
    a.exe < proceso2.txt > salida.txt
o
    a.exe < proceso3.txt > salida.txt

depende de cual archivo de procesos quiera su respuesta.


3. Round Robin:
----------------
El quantum del algoritmo Round Robin es configurable directamente dentro del main.

    int quantum = 3; //  <----------- configurable
    RR rr(quantum);

Para cambiarlo, modifica la variable correspondiente en el código antes de compilar.
Esto permite simular distintos comportamientos del planificador sin cambiar
la estructura del programa.