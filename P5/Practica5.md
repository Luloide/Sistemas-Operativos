# Ejercicio 1
a) Verdadero, vimos que la definicion de driver es que es son componentes de software especifico que permiten al SO comunicarse con los dispositivos de E/S
b) Falso, es un componente de software.
c) verdadero
d) Falso, corre a maximo nivel de privilegio.
e) Verdadero, en el caso que se utilicen interrupciones para comunicarse con el dispositivo de E/S.
f) Falso
g) Falso, tiene conocimientos especificos del dispositivo de E/S que controla

# Ejercicio 2

```C
int driver_read(int* data){
    data = IN(CHRONO_CURRENT_TIME);
    return IO_OK;
}
```

```C
int driver_write(int*data){
    OUT(CHRONO_CTRL, CHRONO_RESET):
    return IO_OK;
}
```
# Ejericio 3
```C
int driver_read(){
    while(1){
        wasPresed = IN(BTN_STATUS_0);
        if(wasPressed == 1){
            OUT(BTN_STATUS_1, 0);
            return BTN_PRESSED
        } 
    }
    return IO_OK; 
}
```

# Ejercicio 4
```C
int handler(){
    sema_signal(sem);
}
int driver_read(){
    sema_init(sem, 0)
    // cuando recibe la interrupcion numero 7 deberia de poner was pressed en 1
    request_irq(7, handler);
    while(1){
        sema_wait(sem)
        OUT(BTN_STATUS_1, 0);
        return BTN_PRESSED
    }
    free_irq(7, handler)
    return IO_OK; 
}
```
# Ejercicio 5
cuando se efecua un open o close el administrador de e/s deberia de ejecutar sus propios device_open y device_close, asi se efectuan dichas operaciones que piude el sistema operativo.

# Ejercicio 6
Deberia de correr a maximo nivel de privilegio, ya que en ambas operaciones estamos haciendo algo con algun registro del dispositivo, osea interactuamos con el hardware del dispositivo (ya sea escribir con in o copiar con out). Si se hicera a nivel usuario cualquier aplicacion podría modificar o leer registros del dispositivo. por lo tanto necesitamos ejecutar esas syscalls a nivel kernel.

# Ejercicio 7
a)
```C
semaphore mutex = 1

int write(int sector, void *data){
    sema_wait(mutex)
    // seleciono el sector pedidio y pista
    cantSectores = cantidad_de_sectores_por_pista()
    pista = sector/cantSectores
    sectorEnPista = sector % cantSectores
    
   
    
    // antes de escribir en un sector asegurarse que el motor este encendido
    // si no lo estar pernderlo y esperar 50ms
    if(DOR_STATUS == 0){
        sleep(200); // por las dudas esperar que se apague
        IN(DOR_I0, 1);
        sleep(50);
    }
    OUT(arm, pista)
    while (IN(ARM_STATUS) == 0){} // espero a que termine de mover el brazo
    
    OUT(seek_sector, sectorEnPista)
    escribir_datos(src)
    while (IN(DATA_READY) == 0){} // esperar a que termine de escribir 
    // una vez finalizada la escritura, apagar el motor

    OUT(DOR_IO == 0);
    sleep(200);
    sema_signal(mutex)
    return IO_OK;
}
```
b)

```C
semaphore timer = 0
semaphore armydataready = 0
void handle6()){
   sema_signal(armydataready) 
}
void handler7(){
    sema_signal(timer)
}


int write(int sector, void *data){
    request_irq(7, handler7)
    request_irq(6, handler6)
    sema_wait(mutex)

    // seleciono el sector pedidio y pista
    cantSectores = cantidad_de_sectores_por_pista()
    pista = sector/cantSectores
    sectorEnPista = sector % cantSectores
    
   
    
    // antes de escribir en un sector asegurarse que el motor este encendido
    // si no lo estar pernderlo y esperar 50ms
    if(DOR_STATUS == 0){
        OUT(DOR_I0, 1);
        sema_wait(timer)
    }
    OUT(arm, pista)
    sema_wait(armydataready)
    OUT(seek_sector, sectorEnPista)
    
    escribir_datos(src)
    sema_wait(armydataready)
    
    // una vez finalizada la escritura, apagar el motor

    OUT(DOR_IO == 0);
    sema_wait(timer)
    sema_wait(timer)
    sema_wait(timer)
    sema_wait(timer)
    free_irq(70)

    sema_wait(mutex)
    return IO_OK;
}

```
# Ejercicio 8
```C

semaphore mutex;
semaphore done;

int driver_init(){
    request_irq(6, HP_LOW_INK_INT);
    request_irq(7, HP_FINISHED_INT);
    if (request_irq(HP_LOW_INK_INT, handler_low_ink) == IRQ_ERROR)
            return IO_ERROR;
        if (request_irq(HP_FINISHED_INT, handler_finished) == IRQ_ERROR) {
            free_irq(HP_LOW_INK_INT);
            return IO_ERROR;
        }
        return IO_OK;
}
```

```C
int driver_remove(){
    free_irq(6);
    free_irq(7);
    return IO_OK;
    sema_init(mutex, 1)
    sema_init(finishedPrinting,0 )
}
```
// aca establesco como funcionan las interrupciones:
```C
void HP_FINISHED_INT(){
    sema_signal(done) // destraba el semaforo de impresion
}

void HP_LOW_INK_INT{
    sema_signal(done)
}

```


```C
int driver_write(char *buf, int size) {
    // agarro el LOC_TEXT_POINTER y el LOC_TEXT_SIZE
    char *kbuf = kmalloc(size);
    if (kbuf == NULL)
        return IO_ERROR;
    if (copy_from_user(kbuf, buf, size) != 0) {
        kfree(kbuf);
        return IO_ERROR;
    }

    sema_wait(&mutex);              // una impresión a la vez

    OUT(LOC_TEXT_POINTER, (int) kbuf);
    OUT(LOC_TEXT_SIZE, size);

   // chequeo si hay baja tinta
   int result = IO_ERROR;
   for (int i = 0; i < 5; i++) { // chequeo 5 veces , si en alguna de ellas aparece low ink reintenta
       OUT(LOC_CTRL, START);
       sema_wait(&done);           // bloquea hasta LOW_INK o FINISHED
   
       if (IN(LOC_CTRL) == FINISHED) {
        result = IO_OK;
         break;
       }
       // LOW_INK: puede ser falso positivo, reintento
       }
       // si fallaron los 5 intentos, hay bajo nivel de tinta con certeza
       sema_signal(&mutex);
       kfree(kbuf);
       return result;
}
```
Para este ejercicio decido usar una mescla de polling y interrupciones, por un lado decido usar interrupciones a la hora de imprimir, ya que no hay ningun beneficio al hacer busy waiting preguntando si LOC_CTRL y LOC_STATUS terminaron de imprimir. Por otro lado, en el lado del uso de la tinta, uso una iterrupcion si el sistema detecta que hay low_ink, pero igual pregunto 5 veces mas ya que el manual de uso dice que hay que hacerlo por las dudas.
