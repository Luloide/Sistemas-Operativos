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

# Ejercicio 10
a)
![alt text](image-6.png)
b)