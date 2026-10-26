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
