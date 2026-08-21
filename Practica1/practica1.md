
# Parte 1: Estado y operaciones sobre procesos
## Ejercicio 1

Para realizar un cambio de contexto debe de guardar el contexto del proceso actual que deja de ejecutarse a su PCB y restaurar el contexto
del proceso a ejecutar, esto se hace cargando los datos guardados en la pcb

Más en concreto :
1. Guarda el contexto del estado actual: guarda los valores de los registros y guarda el Program Counter
2. Cambia el estado de los procesos: a uno lo pone en running y al otro lo para
3. Restaura el contexto a ser ejecutado: carga en la cpu los regustros y su program counter


## Ejercicio 2 
me dan la estructura de la pcb y las siguientes funciones: 
```C
struct PCB {
    int STAT; // valores posibles KE_RUNNING, KE_READY, KE_BLOCKED, KE_NEW
    int P_ID; // process ID
    int PC; // valor del PC del proceso al ser desalojado
    int RO; // valor del registro R0 al ser desalojado
    ...
    int R15; // valor del registro R15 al ser desalojado
    int CPU_TIME // tiempo de ejecución del proceso
}

·=·; // asignación entre registros y memoria
int ke_current_user_time(); // devuelve el valor del cronómetro
void ke_reset_current_user_time(); // resetea el cronómetro
void ret(); // desapila el tope de la pila y reemplaza el PC
void set_current_process(int pid) // asigna al proceso con el pid como el siguiente a ejecutarse
``` 
```C
int Ke_context_switch(PCB* pcb_0, PCB* pcb_1){
    // Guardo el contexto del proceso a dejar a desalojar (paso 1)
    // asumo que esta funciones get me dan los registros / programcounter
    pcb_0.pc ·=· PC;
    pcb_0.r0 ·=· R0;
    ... // se repite de r1 a r14 
    pcb_0.r15 ·=· R15;
    pcb_0.CPU_TIME ·=· ke_current_user_time()

    // cambio el estado a los procesos (paso 2)

    pcb_0.STAT ·=· KE_READY;
    pcb_1.STAT ·=· KE_RUNNING;

    // restauro el contexto del proceso a ser ejecutado (paso 3)

    R0 ·=· pcb_1.r0
    ... // se repite 
    R15 ·=· pcb_1.r15

    ret() // desapila el tope de la pila y reemplaza el PC

    // reseteo el tiempo en ejecucion y indico que es el siguiente en ejecutar

    ke_reset_current_user_time();
    set_current_process(pcb_1.P_ID);

    return;
}
```

## Ejercicio 3
Una system call es un mecanismo por el cual un programa solicita un servicio al sistema operativo, provocando un cambio de privilegio de modo usuaro a kernel. Por otro lado, una llamada a una funcion de bibloteca es una funcion proporcionada por una bibloteca de software la cual no rquiere cambio de privilegio y se ejecuta en modo usuario normalmente.

## Ejercicio 4
![image](Screenshot_2026-08-16_10-45-38.png)

- New a ready: el proceso es aceptado y esta listo para correr.
- Ready a Running: el sheduler lo eligio para correr.
- Running a Ready: el proceso necesita ser desalojado del cpu (corrio un quantum por ejemplo).
- Running a Blocked: esperando E/S por ejemplo.
- Running a Terminated: termino de ejecutar el proceso.
- Blocked a Ready: ya obtuvo su E/s.

## Ejercicio 5

## Ejercicio 6

## Ejercicio 7
los implemente ya :)

## Ejercicio 8
No, no van a mostrar los mismos resultados. Por un lado el hijo imprimira 1,2,3 mientras que el padre imprime 0,0,0. Esto pasa debido a que al hacer fork los contextos de estos dos procesos son distintos, el hijo recive una copia independiente del espacio de memoria del padre. Ambos arrancan con dato en 0 pero el hijo modifica su valor haciendo que se imprima 1,2,3. Cuando el padre ejecuta, para el padre el dato sigue siendo 0 (sin importar si su hijo ejecuto o no) y este al no modificarlo imprime 3 veces el número 0.