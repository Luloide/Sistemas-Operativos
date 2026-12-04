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

# Ejercicio 4
En un sistema ext2 cada inodo tiene 12 punteros directos, 1 single indirect blocks, 1 double indirect block y 1 triple inderect block.

a) 40KB son 10 bloques, estos se van a guardar en los primero 10 punteros directos, por lo tanto tengo que leer solo 10 bloques.
b) 80KB son 20 bloqyes, los primeros 12 se van a guardar en los punteros directos, los 8 los va a direccionar el single indirect block, osea debo leer los 8 mas el bloque indice. en total tengo que leer 21 bloques.

# Ejercicio 5
1)
inodos:
- de 1 a 11 van a estar entradas directas, como el inodo ya esta cargado en memoria me ahorro la lectura de ir a buscarlo.
- de 13 a 23 van a estar en el el primer bloque indirecto
debo leer 9 + 1 (el bloque indice) = 10 accessos

fat: como la fat ya esta cargada leo directamtne los 9 bloques en disco, por lo tanto 9 accesos

2)
inodos:
- de 1 a 6 van a estar en entradas directas, como ya esta cargado el inodo, tengo 6 lecturas a disco
- el bloque 10001 va a estar en el double indirect block, ya que los 3 indirectos simples direccionan desde 13 a 3080

por lo tanto debo leer 7 + 2 (los dos bloques indices) = 9 
fat: fat cargada, leo los 7 bloques a disco

3)
Inodos:
- el 13 lo leo en el primer inderected block
- e 10000  y 1000000 lo leo en el double inderected block ya que este direcciona los bloques desde 3084 a 1051660
en total tengo que leer 3 + 1 (bloque indice del simple) + 1 (bloque indice del double) + 2 (los dos bloques indices dentro del double) = 7

fat: leo 3 a disco, fat ya cargada

4)
Inodos:
- tanto el bloque 14 como los bloques desde 15 a  50 se encuentran en el primer bloque indirecto, por lo tanto las lecturas va a ser 36 + 1 = 37

Fat: leo directo 36 lecturas

# Ejercicio 6
a) asuniendo que la fat ya esta cargada tengo la entrada a root, busco en la fat el 1er bloque de la tabla de directorios par hallar la entrada a home, cuando la encuentro bucso enla Fat para hallar aprobar.txt
Por lo tanto tengo 2 lecturas a disco

b) miro el inodo de root, traigo el primer bloque de entradas y busco la entrada de directorio de ./ pepe.txt, por lo tanto tengo 1 lectura

# Ejercicio 7
1) se deberia usar inodo ya que se podria usar enlaces simbolicos
2) usilizar inodos seria lo mejor, ya que sabemos que la tabla de fat tiene a ocupar mucho espacio y a medida que hay mas espacio, crece mas.
3) conviene inodos ya que si utilizamos la tabla fat, el tamaño maximo de un archivo esta condifionado por como esta construidaa esta
4) Para este caso conviene el uso de indodos ya que el uso de estos hace que solo traigamos a memoria los que hayamos abierto, en cambio con FAT hay que tener toda la tabla en memoria.

# Ejercicio 8
TODO

# Ejercicio 9
todo

# Ejercicio 10
a)
```
struct struct_entrada_directorio{
      nombre
      tamaño
      bloque_inicial
} 
```
b)
```C
list getblocksoffile(entrada){
    blocks = []
    current = entrada.bloque_inicial
    while(current != EOF){
        blocks.append(current)
        current = FATentry(current)
    }
    return blocks
}

int cargar_archivo(directorios){
    uint8_t *raw_data = root_table();
    struct_entrada_directorio *encontrada = NULL;
    
    for(int i = 0; i < sizeof(directorios); i++){
        // itero por cada entrada del path, buscando una a una
        subdirectorios = parse_directory_entries(raw_data);
        // busco el dirActual actual dentro de los subdirectorios
        encontrada = NULL;
        for(int j = 0; j < sizeof(subdirectorios); j++){
            // eventualmente lo voy a encontrar pues la ruta existe
            if(strcmp(directorios[i], subdirectorios[j].nombre) == 0){
                encontrada = &subdirectorios[j];
                break;
            }
        }
        
        if (encontrada == NULL) {return NULL} // la ruta no existe

        
        list bloques = getblocksoffile(encontrada);
        raw_data = read_blocks(bloques);
        }

    // me resta copiar los datos usados de los bloques que tengo
    uint8_t *resultado = malloc(encontrada->tamanio);
    memcpy(resultado, raw_data, encontrada->tamanio);
    free(raw_data);
    return resultado;
}
    
```
# Ejercicio 11
a)
```C
find_file_less(char * dir, int min_bytes, char * arch_nombre){
    filesfound = []
    dirToSearch = inode_for_path(dir)
    dirEntriesPerBloc = sizeof(block) / sizeof(dirEntries)
    total_blocks = (dirToSearch.size + block_size - 1)/ block_size
    // por cada bloque que direcciona el inodo, recorro sus dir dirEntries
    for(int i = 0; i < total_blocks, i++){
        currentBlockAddress = get_block_address(dirToSearch, i);
        buffer = sizeof(block) new;
        currentBlock = read_block(currentBlockAddress, buffer)

        offset = 0
        while(offset < block_size){ // hago con un while pues la longitud es variable de los dir entries
            entrie = buffer[offset];
            if(entrie.inode != 0){ // chequeo que haya algo 
               name_entrie = extraer_nobmre(entrie)
              
                if( name_entrie != "." && name_entrie != ".."){ // ignoro a los . y .. por enunciado
                   inodo = loadInode(entrie,inode)
                  
                   if(inodo.type == directorio){
                   // recursivamente me fijo adentro
                        subfiles = find_file_less(nuevo_path, min_bytes, arch_nombre) // le puse nuevo path al path del inodo
                        filesfound.append(subfiles)
                       }
                   
                   if(nombre_entrie == arch_nombre && inode.size < min_bytes){
                       filesfound.append(inodo)
                   }
                }
            offset += entrie.record_length
            }
    }
    return filesfound;
}
```
b) Para guardar esta info, decidi hacer un struct
```
struct infoArchivo{
  tipo
  lastModif
  size
  owner
}
```
me quedaria entonces 
```C
find_file_less(char * dir, int min_bytes, char * arch_nombre){
    filesfound = []
    dirToSearch = inode_for_path(dir)
    dirEntriesPerBloc = sizeof(block) / sizeof(dirEntries)
    total_blocks = (dirToSearch.size + block_size - 1)/ block_size
    // por cada bloque que direcciona el inodo, recorro sus dir dirEntries
    for(int i = 0; i < total_blocks, i++){
        currentBlockAddress = get_block_address(dirToSearch, i);
        buffer = sizeof(block) new;
        currentBlock = read_block(currentBlockAddress, buffer)

        offset = 0
        while(offset < block_size){ // hago con un while pues la longitud es variable de los dir entries
            entrie = buffer[offset];
            if(entrie.inode != 0){ // chequeo que haya algo 
               name_entrie = extraer_nobmre(entrie)
              
                if( name_entrie != "." && name_entrie != ".."){ // ignoro a los . y .. por enunciado
                   inodo = loadInode(entrie,inode)

                   if (es_directorio(inodo)) { // makes sense??
                       subfiles = find_file_less(nuevo_path, min_bytes, arch_nombre);
                       filesfound.append_all(subfiles);
                   }
                   
                   if(nombre_entrie == arch_nombre && inode.size < min_bytes){
                       res = infoArchivo new
                       res.tipo = entrie.type
                       res.lastModif = inode.mtime 
                        res.size = inodo.size 
                        res.owner = nombre_propretario(inode.uid) 
                        res.archivio = inode
                       filesfound.append(res)
                   }
                   
                }
            offset += entrie.record_length
            }
    }
    return filesfound;
}
```
c) si hay en enlaces simbolicos, podria pasar de que se repitan archivos ya que los enlaces simbolicos crean como un segundo archivo el cual apuntan al que quieren referenciar, podrian haber ciclos
