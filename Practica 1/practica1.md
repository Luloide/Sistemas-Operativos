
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

# Comunicacion entre procesos

## Ejercicio 11
a)
```C
int main(){

    int pidChild = fork();

    if(pidChild < 0){
        perror("Error al crear a Hijo");
        return EXIT_FAILURE;
    }

    if (pidChild == 0){
        // codigo hijo
        printf("soy hijo fui creado");
        while(1){
            int dadmsg = brecieve(getppid());
            dadmsg++;
            printf("Hijo envía a Padre el valor %d,\n", dadmsg);
            bsend(getppid(), dadmsg);
        }

    } else {
        // codigo padre
        int msg = 0;
        while(1){
            printf("Padre envía a Hijo el valor %d,\n", msg);
            bsend(pidChild, msg);
            msg = brecieve(pidChild);
            msg++;
        }
        
    }


    return EXIT_SUCCESS;
}
```
b)
```C
int main(){

    int pidChild1 = fork();

    if(pidChild1 < 0){
        perror("Error al crear a Hijo");
        return EXIT_FAILURE;
    }

    if (pidChild1 == 0){
        // codigo hijo1
        pid_t brotherPid = brecieve(getppid());
        int i = 0;
        while(i < 50){
            int msg = brecieve(getppid());
            msg++;
            printf("Hijo_1 envía a Hijo_2 el valor %d,\n", msg);
            bsend(brotherPid, msg);
            i++;
        }

    } else {
        int pidChild2 = fork();

        if(pidChild2 < 0){
            perror("Error al crear a Hijo");
            return EXIT_FAILURE;
        }

        if(pidChild2 == 0){
            // codigo hijo 2
            pid_t brotherPid = brecieve(getppid());
            int i = 0; 
            while(i < 50){
                int msg = brecieve(brotherPid);
                msg++;
                printf("Hijo_2 envía a Padre el valor %d,\n", msg);
                bsend(getppid(), msg);
                i++;
            }
        }


        // codigo padre
        int msg = 0;
        bsend(pidChild1, pidChild2); // asi conoce el pid del hermano
        bsend(pidChild2, pidChild1);
        int i = 0; 
        while(i < 50){
            printf("Padre envía a Hijo el valor %d,\n", msg);
            bsend(pidChild1, msg);
            msg = brecieve(pidChild2);
            msg++;
            i++
        }
        
    }


    return EXIT_SUCCESS;
}
```

## Ejercicio 12
El problema aca es que la funciones brecieve y bsend son bloquenates, por lo cual proceso izquierda va a quedar bloqueado hasta que el proceso derecha reciva su msg, ahora, el proceso derecha va a ejecutar el computo costoso, y despues va a hacer brecieve donde ahi recibe el msg, por lo cual nunca se va a llegar a ejecutar a tiempo el computo muy dificil 1, el proceso derecha obtiene el resultado de computo muy dificil 2 y el 0

una secuencia probable es: 

| Tiempo  |  Procesador 1 | Procesador 2 |
|---------|---------------|--------------|
|  1 |  bsend(0) → bloqueado | cómputo_2|
|  2 |  bloqueado            |cómputo_2|
|  3 |  bloqueado            |  breceive(0)|
|  4 |  cómputo_1            | ...|
|  5 |  cómputo_1            | ...|
|  6 |  cómputo_1            |  ... |

b) el cambio podria ser de que las funciones brecieve y bsend no sean bloqueantes

## Ejercicio 13
```C
int result;
void proceso_izquierda() {
    result = 0;
    while (true) {
        bool colamsg = send(pid_derecha, &result);
        if(!colamsg){
            // que espere un segundo y vuelva a intentar 
            sleep(1)
            continue; 
        }
        result = cómputo_muy_difícil_1();
        }
    }

void proceso_derecha() {
    while(true) {
        result = cómputo_muy_difícil_2();
        int left_result;
        bool colamsg = false
        while(!colamsg){
            // si no recibio algo todavia que lo espere
            colamsg = breceive(pid_izquierda, &left_result);
            sleep(1);
        }
        printf("%s %s", left_result, result);
    }
}
```
b) la capacidad de la cola deberia de ser lo suficientemente grande para guardar el envio de mensajes mientras se computa computo muy dificil 2, si A = tiempo de cómputo_muy_difícil_1 y B = tiempo de cómputo_muy_difícil_2 seria B/A porque quiero saber cuantos resultados de B puedo enviar en lo que demora A

## Ejercicio 14
todo
## Ejercicio 15
[Ver `Ejercicio 15`](ejercicio15.c)

## Ejercicio 16
[Ver `Ejercicio 16`](ejercicio16.c)

## Ejercicio 17
```C
enum{READ, WRITE};

volatile int terminoCalular = 0; // Aunque sea global los subprocesos tienen en su propio contexto esta variable diferenrt

void handlerTERMINO(int sig){
    terminoCalular = 1;
}

void ejecutarHijo (int i, int pipes[][2]) {
    // podria crear un pipe nieto a hijo asi me notifica el resutlado;
    int pipenieto[2];
    pipe(pipenieto);

    // cerrar los extremos de los pipes no usados del padre? (de 0 a n-1 el padre escribe, de n a 2n-1 el padre lee) y el write al pipe nieto

    // leo mi numero dado
    int numeroDado;
    read(pipes[i][READ], &numeroDado, sizeof(numeroDado));

    // resultado y variable que nos da el padre en cada consulta
    int consultaPadre = 0;
    int resultado;

    // cambio el handler de SIGUSR1, esta senal va a notificar que termino de calcular el resultado 
    signal(SIGUSR1, handlerTERMINO);

    //crear hijo
    int pid = fork();
    if (pid < 0){
        perror("error a crear el hijo");
        return EXIT_FAILURE
    }
    if( pid == 0){
        // cierro lo no usado del pipenieto
        close(pipenieto[READ]);

        // codigo hijo (nieto para el proceso padre)
        int resultado = calcular(numeroDado);

        // envia senal y escribe en el pipe el resultado
        write(pipenieto[WRITE], &resultado, sizeof(resultado));
        kill(getppid(), SIGUSR1);

        exit(EXIT_SUCCESS)
    }
    // codigo 

    while(!terminoCalular){
        // responder al padre que todavia no termino de calcular
        read(pipes[i][READ], &consultaPadre, sizeof(consultaPadre)); 
        write(pipes[N+i][WRITE], &consultaPadre, sizeof(consultaPadre));
    }

    // Nitero termino, leo el resultado que calculo 
    read(pipenieto[READ], &resultado, sizeof(resultado));

    // termino de calcular informar al padre que termino, su numero y resultado
    write(pipes[N+i][WRITE], &terminoCalular, sizeof(terminoCalular));
    write(pipes[N+i][WRITE], &numeroDado, sizeof(numeroDado));
    write(pipes[N+i][WTRITE], &resultado, sizeof(resultado));


    return 0;
}
```

## Ejercicio 18
[Ver `Ejercicio 18`](ejercicio18.c), no terminado

# Sockets
## Ejercicio 19
- ver [codigo servidor](ejercicio19/server.c)
- ver [codigo cliente](ejercicio19/cliente.c)

para correrlo hay que complilar los dos con
```
gcc server.c -o ./server
gcc cliente.c -o ./cliente
```
y después en una terminal correr `./server` y en otra terminal distinta correr `./cliente`

## Ejercicio 20
