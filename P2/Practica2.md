# Ejercicio 1
![alt text](image.png)
# Ejercicio 2
Sean P0, P1 y P2 tales que
- P0 tiene ráfagas cortas de E/S a ciertos dispositivos. (intensivo en e/s)
- P1 frecuentemente se bloquea leyendo de la red.
- P2 tiene ráfagas prolongadas de alto consumo de CPU y luego de escritura a disco (intensivo en cpu)

osea:
- P0 se bloquea no muy seguido
- P1 se bloquea seguido
- P2 casi nunca se bloquea 

Una opción es usar round robin, nos aseguramos de que todos corran, y si P0 y P1 están bloqueados P2 podria correr algunos quantums más lo cual sería beneficioso. 
La otra opcion es utilizar prioridad, aca podriamos establecer como mas proritario a los procesos p0 y p1, ya que suelen estar bloqueados esperando E/S y P2 como menos prioritario asi puede utilizar la cpu bastante tiempo mientras estan bloquedos los otros rocesos. El problema con utilizar prioriti es que puede tener starvation ya que p0/p1 podrian estar ready seguido y p2 nunca ejecutarse, por lo cual diria que **lo mas conveniente seria usar Round Robin** ya que nos aseguramos de que cada uno pueda ejecutar (evitandonos el problema de starvation) y es la mas sencilla de implementar.

# Ejercicio 3
Un Scheduler non-preemtive

# Ejercicio 4
¿Cuáles de los siguientes algoritmos de scheduling pueden resultar en starvation (inanición) y en
qué condiciones?
a) Round-robin. (No puede tener starvation)

b) Por prioridad. (Puede tener starvation, ya que los que tienen menor prioridad podrian no ejecutarse si los de mayor estan siempre en estado ready)

c) SJF. (podria tener starvation si siempre llegan procesos cortos)

d) SRTF. (podria tener starvation si siempre llegan procesos cortos)

e) FIFO. (No puede tener starvation)

f) Colas de multinivel. (Puede tener starvation ya que los procesos en las colas de menos prioridad podrian no ejecutarse nunca si los procesos en las colas de alta prioridad estan siempre  en estado ready)

g) Colas de multinivel con feedback (aging) (No tiene starvation si se implementa aging)

# Ejercicio 5
a) El impacto que tendría esta modificación es que va a poder ejecutar un proceso varias veces en una ronda de round robin, osea se le va a dar mas quantum de ejecucion por ronda.

b) 
- ventaja: 
    - si el proceso que se repite es intensivo en CPU, esto le daria mas tiempo de ejecucion por lo cual podria terminar antes su ejecucion.
- desventajas: 
    - si el proceso es intensivo en e/s no tiene mucho sentido que este encolado varias veces ya que se va a ignorar en la ronda por estar bloqueado.
    - como se le da mas "prioridad" al procesos que se repite varias veces, los demas procesos pueden tener esperas mas largas (se pierde la equidad que da el RR)

c) no... (COMPLETAR!)

# Ejercicio 6
## FCFS:
![alt text](image-1.png)
- waiting time promedio: (0 + 10+ 11 + 13 + 14)/5 =58/5 = 9.6
- turnarround promedio: (10+11+13+14+19)/5 = 13.4
## SJF:
![alt text](image-2.png)
- waiting time promedio: (0+ 1+2+4+9)/5 = 3.2
- turnarround promedio: (1+2+4+9+19)/5 = 7

## Prioridad sin desalojo:
![alt text](image-3.png)
- waiting time promedio: (0+1+6+16+18)/5 = 8.2
- turnarround promedio: (1+6+16+18+19)/5 = 12

## Round Robin:
![alt text](image-4.png)
(quantum de 1 unidad de tiempo, ordenados por el número de proceso)
por proceso:

WT = turnarround - rafaga de cpu

p1 = 19 - 10 = 9
p2 = 2 -1 = 1
p3 = 7 - 2 = 5
p4 = 4 -1 = 2
p5 = 14 -5 = 9
 
- waiting time promedio: (9+1+5+2+9)/5 = 5.4
- turnarround promedio: (10 + 2 + 7 +4 + 14)/5 = 9.2


c) En general el que tiene menor waiting time promedio y menor turnaround es SJF 

# Ejercicio 7
a)
- waiting time = (0 + 3 + 4 + 8 + 10+ 15)/5 = 8
- turnarround = (3 + 4 + 8 + 10+ 15 + 20)/5 = 12

b) es srtf ya que cuendo llega un proceso con menor rafaja de cpu lo pone a ejecutar y desaloja el mas costoso esto pasa con p2

# Ejercicio 8
![alt text](image-5.png)
- waiting time = (0 + 0 + 9 + 9)/4 = 4.5
- turnaround = (1+ 10 + 10 + 19)/4 = 10

queda igual que RCFS porque el quantum es 10 y para SJF queda igual por los ordenes de llegada (y por no ser preemtive)

# Ejercicio 9
a)
![](image_2.png)
turnarround por proceso:
- p1: 13 - 0 = 13
- p2: 16 - 5 = 11 
- p3: 27 - 14 = 13
- p4: 26 - 15 = 11
Turnarround promedio = (13 + 11 + 13 + 11) / 4 = (48/4) = 12

b)
![](image_1.png)
turnarround por proceso:
- p1: 8 - 0 = 8
- p2: 16 - 5 = 11
- p3: 22 - 14 = 8
- p4: 27 - 15 = 12
Turnarround promedio = (8 + 11 + 8 + 12) / 4 = (39/4) = 9.75

c) En el caso de que los procesos sean interactivos conviene usar Round Robin ya que en el caso de quedar pausados 
# Ejercicio 10
a)
![alt text](image-6.png)
b)

turnaround = instante que termina - instante que llega

turnarround por proceso:
- p1 = 7 - 0 = 7
- p2 = 6 - 0 = 6
- p3 = 15 - 0 = 15
- p4 = 20 - 10 = 10

waiting time = turnaround - rafaga de cpu

waiting time por proceso:
- p1 = 7 - 4 = 3
- p2 = 6 - 3 = 3
- p3 = 15 - 8 = 7
- p4 = 10 - 5 = 5

entonces:

- waiting time promedio = (3+3+7+5)/4 = 4.5
- turnaround promeddio = (7+6+15+10)/4 = 9.5

# Ejercicio 11
Un algoritmo de esas caracteristicas favoreceria por un lado a los procesos que realizan muchas E/S ya que estos son los que tienden a estar mas tiempo bloqueados y por ende usan menos la cpu. Al mismo tiempo, no dejaria a los procesos intensivos en CPU en starvation, ya que como toma en cuenta solo el pasado reciente, si ese proceso no fue ejecutado dentro de ese pasado reciente lo tiene que hacer eventualemte si o si porque el algoritmo a medida que pase el tiempo le va a asignar mas prioridad.

# Ejercicio 12 
![alt text](image-7.png)

turnaround por proceso
- p1 = 12 - 0 = 12
- p2 = 3 - 2 = 1
- p3 = 7 - 0 = 7
- p4 = 10 - 8 = 2
- p5 = 16 - 13 = 3

turnaround promedio = (12 + 1 + 7 + 2 + 3)/5 = 5

waiting time por proceso: p3 = 7 - 6 = 1
- p4 = 2 - 2 = 0
- p5 = 3 - 3 = 0

waiting time promedio: 10/5 = 2

# Ejercicio 13
a) FIFO: desfavorece a los trabajos mas cortos porque si llego primero un proceso con una rafaga de cpu mas larga va a tardar en ejecutarse los mas cortos (convoy effect)

b) Round Robin: no explicitamente los desfavorece pero una sutil desventaja es que pueden no ejecutarse todo de una el proceso aunque sea corto si el quantum es mas chico que la rafaga de cpu del proceso

c) Multilevel feedback queue: este algoritmo favorece a los procesos con rafaga de cpu mas corta porque en teoria les asigna una cola de mayor prioridad si el proceso es corto.

# Ejercicio 14
Para este caso lo mejor es Round Robin, ya que ambos procesos son intensivos en E/S (ya que los primeros dicen que son interactivos y los segundos al leer del disco, correr un algoritmo corto y demoraar bastante en leer, eso hace que este esperando la lectura o escritura del disco la mayoria del tiempo, osea E/S). Con RR nos aseguramos de que todos los procesos listos para ejecutar puedan hacerlo. En cambio si usara FCFS el troughput va a empeorar debido a que todos los procesos deben de esperar a que terminen los primeros que llegan (convoy effect).

# Ejercicio 15
El seriógrafo se compone de los siguientes procesos 
- **Tipo A** uno que genera las imágenes digitales a partir de los valores resultantes al irradiar al paciente (mas intensivo en CPU)
- **Tipo B** uno que responde a los botones de ajuste de brillo y contraste (mas intensivo en I/O)
- **Tipo C** uno que responde a los botones de ajuste de zoom (mas instensivo en I/O)

Propongo hacer una multilevel queue, donde:
- la cola con mayor prioridad va a tener procesos de tipo B y C
  - esta cola va a usar el algoritmo Round Robin
- la cola de menor prioridad va a tener proceos del tipo A
  - tambien usara FCFS

Mi idea es que como se quiere que la edicion sea en vivio el sistema debe de responder de manera rapida a los botones de brillo, contraste y zoom por eso los pongo como mayor prioridad. En esta cola uso RR porque quiero repartir el uso de la CPU de manera equitativa entre estos procesos, asi puedo antenderlos de manera rapida.

Por otro lado, quiero ir generando imagenes aprovechando cuando los procesos B y C estan bloqueados (que al ser intensivos en E/S van a soler estarlo). por eso pongo a los procesos del tipo A en una cola de prioridad mas baja. uso FCFS ya que solo va a haber un solo proceso en esa cola.

Podría a tener starvation?: Sí, si siempre hay procesos del tipo B y C en la cola de prioridad mas alta, pero yo diria que es poco probable ya que estos procesos son intensivos en E/S por lo cual tienden a estar bloqueados esperando a sus respectivos botones.

# Ejercicio 16
El sistema de vigilancia tiene los siguientes tipos de procesos:
- **Tipo A** Modulos de procesamiento de video
  - leen el stream de video desde una camara (E/S)
  - corren algoritmo de deteccion de objetos (CPU)
  - pertisten las secuencias de video en discos del servidor (osea escriben en disco) (E/S)
  - juntando estas 3 cosas identifico que es un proceso intensivo en E/S.
  - **se quiere evitar situaciones de schedulig poco justas para este**
- **Tipo B** Modulo alarma
  - gestionan la activacion de la alarma
  - **se quiere garantizar que se cumplan antes de un deadline.**
- **Tipo C** Compresores de video
  - Corren algoritmos de compresion para bajar el size de los videos grabados durante el dia.
  - **Estos procesos son lanzados en la noche, cuando la carga de procesos de tipo A es muy baja y en forma de rafagas de corta duracion**

Propongo hacer una Multilevel Feedback Queue, donde:
- la cola de prioridad 0 contiene procesos del tipo B
  - corre como algorimto de scheduling EDF
- la cola de prioridad 1 contiene procesos del tipo A (con aging)
  - corre como algorimto de scheduling RR 
- la cola de prioridad 2 contiene procesos del tipo C (con aging)
  - corre como algorimto de scheduling RR

Pongo a los procesos del tipo B en la cola de prioridad 0 porque quiero garantizarme de que cumplan su deadline y que se active la alarma. Uso EDF para que cumplan con su respectiva deadline. Si no hiciera esto podria pasar de que se queden esperando en una cola de prioridad mas baja haciendo de que pierdan su deadline.

A los procesos de Tipo A, los pongo en la cola de prioridad 1, porque, en el caso en el cual no se haya activado una alarma, quiero que estos sean los que se esten ejecutando. Podria haber startvation?, no, porque al usar aging, eventualmente van a subir su prioridad haciendo que se ejecuten. Uso RR ya que como son procesos intensivos en E/S quiero que se ejecuten los procesos en estado ready.

Los procesos del Tipo C los pongo en la cola de menor prioridad ya que como dice el enunciado estos van a correr de noche cuando la actividad de los procesos del tipo A es muy baja, lo cual esto (+ el aging) me garantiza a que lleguen a ejecutarse eventualmente en la noche (osea podria haber starvation, no, porque tiene aging), corro RR para que todos los procesos de este tipo tengan la posibilidad de ejecutarse.
