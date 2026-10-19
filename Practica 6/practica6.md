# Ejercicio 1
Si se accede a disco sin memoria cache, al no estar almacenada en memoria la FAT deberiamos ir accediendo a disco para leer la fat y consultar donde esta el siguiente archivo, eso por cada bloque que se quiera leer (n bloques), osea 2n accesos a memoria.

# Ejercicio 2
a) tengo 128 GB de capacidad y bloques de 8 KB primero calculo la cantidad de bloques posibles: (recuerdo que 1GB = 2^30 y 1KB = 2^10)

bloques = 128 * 2^30 / 8 * 2^10 =  2^7 * 2^30 / 2^3 * 2^10 = 2^37 / 2^13 = 2^24

ahora yo se de que cada bloque va a ocupar 24 bytes, entonces la tabla fat va a cupar 24 * 2^24 = 3 * 2^3 * 24 = 3 * 2^27 bytes.

b) 10MB son 10.000KB entonces me puedo armar una regla de 3 si 8kb son 1 bloque calculo para 10.000 kb y me queda 10.000/8 = 1250 bloques

c) segun la tabla ocupa 7 bloques y como cada bloque ocupa 8KB entonces 56 KB

# Ejercicio 3

a) para calcular cuanto es el maximo tamaño que puede tener un archivo, debo calcular el tamaño maximo que va a tener el inodo, ya que un inodo representa un archivo.
El inodo tiene 5 entradas directas, dos indirectas y una doblemente indirecta.

Cada entrada directa, referencia directamente al bloque, entonces tengo 5 bloques.

Cada entrada indirecta referencia a un bloque de punteros a bloques. Por eso debo calcular cuandos punteros entran en un bloque, por enunciado se que el direccionamiento a bloques de disco es de 8 por lo tanto:

#punteros por bloque = 4KB/8B = 4096/ 8 = 512 

Entonces, la cantidad de bloques para las entradas indirectas va a ser 2 * 512 = 1024

Para la entrada doblemente indirecta, esta va a referenciar a 512 punteros a bloques, los cuales direccionan cada uno a 512 bloques, entonces me queda que son 512 * 512 = 262144 bloques para dichas entradas.

Sumando todo esto me queda que tengo en total 5 + 1024 + 262144 = 263173 bloques
Como cada bloque ocupa 4kb me queda que en total ocupa 263173 * 4KB = 1052692 KB maso 1028 MB maso 1.0039 GB

b) para los archivos que ocupan 2kb, solo utilizan medio bloque, pero el sistema les asigna un bloque entero por lo tanto desperdician 50% de espacio esos archivos. Para el restante 50% no se desperdicia nada ya que 4kb es un bloque y utiliza todo este y 8kb son dos bloques y tambien utiliza todo su espacio.
Entonces, en total se va a desperdiciar un 25% de disco

c) para guardar 5MB son 5120KB como cada bloque direcciona 4KB deberia acceder a 1280, yo se que 5 de ellos son entradas directas, 1024 bloques cubren las entradas indirectas y el resto (251 bloques) cubre las entradas doblemente indirectas. para las entradas doblemente indirecta necesito los 2 bloques de punteros ( 1  por cada entrada) y para el doblemente indirecta necesito el bloque que direcciona el primer nivel y para el segundo nivel basta con 1 bloque pues solo restan 251 bloques.

Por lo tanto, debo acceder a 1280 + 2 + 2= 1284 bloques.
