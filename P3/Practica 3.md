# Ejercicio 1
TODo

# Ejercicio 2
Los procesos cumplen con lo planteado al menos a nivel escrito, pero van a sufrir de race condition ya que al modificar la variable x por fuera del mutex esto hace que no se defina bien la sección critica.

# Ejercicio 3
Si se utilizara una pila en vez de una cola si habria inanición ya que supongamos por ejemplo que tengo 3 procesos en la pila, si de la forma que defino el codigo hago wait() y seguido hago signal() (como en un molinete) siempre se intercalen el hecho de estar en el tope de la pila los ultimos dos elementos haciendo que el que quedo en el fondo quede bloqueado indefinidamente.

# Ejercicio 4
los codigos de wait y signal vistos en clase son:
```
wait(s): while (s<=0) dormir(); s- -;

signal(s): s++; if (alguien espera por s) despertar a alguno;
```
Supongamos que wait y signal no se hacen de manera atomica, ahora, tengo dos procesos A y B que se ejecutan de manera concurrente:
```
s = sem(1) // variable global accedida por todos
x = 0

A():
  s.wait()
  x = x + 1
  s.signal()
  
B():
  s.wait()
  x = x + 1
  s.signal()
 
```
Veamos la siguiente traza
- A arranca ejecutando y llega a s.wait() y como s > 0 podria ejecutar s--, pero supongamos que el sheduler justo desaloja al proceso antes de hacer s--.
- B arranca a ejecutarse y llega al wait, como s = 1, pasa a la seccion critica y pone a x = 1, y el sheduler lo desaloja.
- A vuelve a ejecutarse, y ahora x = 1 + 1 = 2, ahora tanto A como B se encuentran dentro de la sección critica.

lo que paso aca fue que como s no es atomica, el scheduler puede desalojar los procesos de manera que ambos queden adentro de la seccion critica

# Ejercicio 5
El codigo que me dan es el siguiente:
```
preparado()

mutex.wait()
count = count + 1
mutex.signal()

if (count == n)
  barrera.signal()

barrera.wait() // aca esta el problema

critica()
```

Este codigo permite inanición debido a que cuando el n-esimo proceso hace barrera.signal(), deja pasar solo al n-1 haciendo que los 1..n-2 procesos se queden bloqueados.
La forma de solucionar esto es con un molinete haciendo:


```
preparado()

mutex.wait()
count = count + 1
mutex.signal()

if (count == n)
  barrera.signal(

barrera.wait()
barrera.signal()

critica()
```

Esto hace que cuando pase el n-esimo proceso a medida que vayan pasando se van a ir destrabando a los anteriores.

# Ejercicio 6
ToDo

# Ejercicio 7

```C
// variables globales
count = 0;
barrera = sem(0);
mutex = sem(1);

mutex.wait();
count = conut + 1
mutex.signal();

if (count < i){
    barrera.wait(); // hasta aca deberian espeprar hasta i-1
}
P();
if(count > n){
    barrera.signal();
}

// molinete
barrera.wait()
barrera.signal()
```

mi idea es bloquear los procesos 0 a i-1, y despues dejar pasar a los del rango i a n-1, cuando llegue el n-1 debe de desbloquear el molinete asi pasan los de 0 a i-1

# Ejercicio 8
a) Se tienen 3 procesos A, B y C, se quiere que el orden de ejecucón sea alfabetico, osea A,B,C;

Variables compartidas
```
permiso A = sem(1)
permiso B = sem(0)
permiso C = sem(0)
```

codigo A
```C
permisoA.wait();
A();
permisoB.signal();
```

codigo B
```C
permisoB.wait();
B();
permisoC.signal();
``` 

codigo A
```C
permisoC.wait();
B();
permisoA.signal();
```

b) ahora deben ejecutar como BBCA, BBCA

Variables compartidas
```
permiso A = sem(0)
permiso B = sem(1)
permiso C = sem(0)
```

codigo A
```C
permisoA.wait();
A();
permisoB.signal();
```

codigo B
```C
permisoB.wait();
B();
B();
permisoC.signal();
``` 

codigo A
```C
permisoC.wait();
B();
permisoA.signal();
```

c)

Variables compartidas
```
permisoA = sem(1);
retiros = 0
mutex = sem();
```

Codigo A:
```
permisoA.wait();
A();
```

Codigo B:
```
if(retiros < 2){
  B();
  mutex.wait();
  retiros = retiros +1;
  mutex.signal();
} else{
  permisoA.signal();
}
```

Codigo C:
```
if(retiros < 2){
  C();
  mutex.wait();
  retiros = retiros +1;
  mutex.signal();
} else{
  permisoA.signal();
}
```
d) mismo que el de arriba, solo que cambio el codigo de C

Codigo C:
```
if(retiros < 2){
  C();
  mutex.wait();
  retiros = retiros +1;
  mutex.signal();
  if(retiros < 2){
    C();
    mutex.wait();
    retiros = retiros +1;
    mutex.signal();
  }
} else{
  permisoA.signal();
}
```

Chequear todo este ejercicio

# Ejercicio 9
podriamos hacer lo siguiente, podria crear una barrera, la cual se destraba cuando se ejecutan las ai sentencias de los P procesos. Mas en detalle seria asi

```C
atomic aiSentenciasEjecutadas = 0
barrera = sem(0)
mutex = sem(1)
\\ n es la cantidad de procesos 
\\ codigo para un Pi
ai()
mutex.wait()
aiSentenciasEjecutadas++
if(aiSentenciasEjecutadas == n){
    barrera.signal(n)
}
mutex.signal()
barrera.wait()
bi()

``` 

# Ejercicio 10
todo 
# Ejericico 11
todo

# Ejercicio 12
Variables compartidas:
```
barrera = sem(0);
TerminaronDeImplementar = 0
mutex = sem(0);
// asumo que la cantidad de estudiantes n todos la saben tambien
```

Codigo Estudiante:
```
implementarTp();
mutex.wait();
TerminaronDeImplementar++
if(TerminaronDeImplementar == n){
  barrera.signal(); // o podria hacer barrera signal(n) y sacar el ultimo signal
}
mutex.signal();


// molinete
barrera.wait();
barrera.signal();

experimentar();
```

# Ejercicio 13
Variables compartidas
```C
puedenEntrar = sem(0)
iniciarlavado = sem(0)
terminoDeLavar = sem(0)
lavarropasVacio = sem(0)
mutex = sem(0)
mutex2 = sem(0)
dentroDeLavarropas = 0
```

Codigo Lavarropas
```C
while(1){
    estoyListo()
    puedenEntrar.signal(10) // dejo pasar las 10 prendas
    iniciarlavado.wait()
    lavar()
    terminoDeLavado.signal(10) // necesito que pasen las 10 prendas
    lavarropasVacio.wait()
}



```

Codigo Prendas
```
puedenPasar.wait()
mutex.wait()
dentroDeLavarropas++
entroAlLavarropas()
if(dentroDeLavarropas == 10){
  iniciarlavado.signal()
  puedenPasar.wait() // no dejo pasar a mas prendas
}
mutex.signal()

terminolavado.wait()

mutex2.wait()
saquenmeDeAqui()
dentroDeLavarropas--
if(dentroDeLavarropas == 0){
  lavarropasVacio.signal()
}
mutex2.signal()

```
