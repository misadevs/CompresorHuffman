#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 256

typedef struct {
    unsigned char caracter;
    int repeticiones;
} Frecuencia;

// Nodo del arbol
typedef struct Nodo {
    unsigned char caracter;
    int frecuencia;
    struct Nodo *izquierdo;
    struct Nodo *derecho;
} Nodo;

// Cola de prioridad, siempre se saca el nodo de menor frecuencia
typedef struct {
    Nodo *nodos[MAX];
    int cantidad;
} Cola;

// Relacion entre una letra y su codigo de 0s y 1s
typedef struct {
    unsigned char caracter;
    char bits[MAX];
} Codigo;

// Diccionario, arreglo de estructuras con el codigo de cada letra del texto
typedef struct {
    Codigo codigos[MAX];
    int cantidad;
} Diccionario;

Nodo *crearNodo(unsigned char caracter, int frecuencia, Nodo *izquierdo, Nodo *derecho){
    Nodo *nuevo = malloc(sizeof(Nodo));
    if(nuevo == NULL) exit(0);
    nuevo->caracter = caracter;
    nuevo->frecuencia = frecuencia;
    nuevo->izquierdo = izquierdo;
    nuevo->derecho = derecho;
    return nuevo;
}

void insertar(Cola *cola, Nodo *nodo){
    cola->nodos[cola->cantidad] = nodo;
    cola->cantidad++;
}

// Ordena el arreglo de menor a mayor numero de repeticiones, se usa bubble sort
// Compara cada casilla con la siguiente y las intercambia si estan al reves
// al mover una casilla, la letra viaja junto con sus repeticiones
// En empates no intercambia, asi que se conserva el orden ASCII original
void ordenarFrecuencias(Frecuencia *frecuencias){
    for(int i = 0; i < MAX - 1; i++){
        for(int j = 0; j < MAX - 1 - i; j++){
            if(frecuencias[j].repeticiones > frecuencias[j + 1].repeticiones){
                Frecuencia tmp = frecuencias[j];
                frecuencias[j] = frecuencias[j + 1];
                frecuencias[j + 1] = tmp;
            }
        }
    }
}

// Imprime cada caracter con sus repeticiones, en el orden en que esta el arreglo
// Se saltan los caracteres que no aparecen en el texto
void imprimirFrecuencias(Frecuencia *frecuencias){
    printf("Caracter  Repeticiones\n");
    for(int i = 0; i < MAX; i++){
        if(frecuencias[i].repeticiones > 0){
            printf("'%c'       %d\n", frecuencias[i].caracter, frecuencias[i].repeticiones);
        }
    }
}


// Saca y regresa el nodo de menor frecuencia
// En empates sale primero el que se inserto primero
Nodo *sacarMenor(Cola *cola) {
    if(cola->cantidad == 0){
        return NULL;
    }

    int menor = 0;
    for(int i = 1; i < cola->cantidad; i++){
        if(cola->nodos[i]->frecuencia < cola->nodos[menor]->frecuencia){
            menor = i;
        }
    }

    Nodo *resultado = cola->nodos[menor];

    // Recorre los demas un lugar para tapar el hueco
    for(int i = menor; i < cola->cantidad - 1; i++){
        cola->nodos[i] = cola->nodos[i + 1];
    }
    cola->cantidad--;

    return resultado;
}

//Funcion para construccion del arbol
Nodo *construccionArbol(Cola *cola){
    if(cola->cantidad == 0){
        return NULL;
    }
    //Bucle para construir el arbol entero asignando prioridades y padre, sacando siempre los 2 con menor frecuencia
    while(cola->cantidad>1){
        Nodo *izquierdo = sacarMenor(cola);
        Nodo *derecho = sacarMenor(cola);
        Nodo *padre = crearNodo('\0', izquierdo->frecuencia + derecho->frecuencia, izquierdo, derecho);
        insertar(cola, padre);
    }
    //Por ultimo se saca el arbol completo de la cola
    return sacarMenor(cola);
}

void liberarArbol(Nodo *raiz) {
    if(raiz == NULL){
        return;
    }
    liberarArbol(raiz->izquierdo);
    liberarArbol(raiz->derecho);
    free(raiz);
}

// Regresa cuantos niveles tiene el arbol
int altura(Nodo *raiz){
    if(raiz == NULL){
        return 0;
    }
    int izquierda = altura(raiz->izquierdo);
    int derecha = altura(raiz->derecho);
    if(izquierda > derecha){
        return izquierda + 1;
    }
    return derecha + 1;
}

// Imprime de izquierda a derecha los nodos que estan en el nivel pedido
// El nivel 1 es la raiz, cada vez que se baja a un hijo, falta un nivel menos
void imprimirNivel(Nodo *raiz, int nivel){
    if(raiz == NULL){
        return;
    }
    if(nivel == 1){
        if(raiz->izquierdo == NULL && raiz->derecho == NULL){
            // Impresion de la hoja con letra y frecuencia.
            printf("[%c:%d] ", raiz->caracter, raiz->frecuencia);
        } else {
            // Nodo de frecuencia, terminan siendo los padres que se se van uniendo las frecuencias de sus hijos
            printf("(%d) ", raiz->frecuencia);
        }
        return;
    }
    imprimirNivel(raiz->izquierdo, nivel - 1);
    imprimirNivel(raiz->derecho, nivel - 1);
}

// Imprime todo el arbol, una linea por nivel.
void imprimirArbol(Nodo *raiz){
    int niveles = altura(raiz);
    for(int nivel = 1; nivel <= niveles; nivel++){
        printf("Nivel %d: ", nivel);
        imprimirNivel(raiz, nivel);
        printf("\n");
    }
}

// Recorre el arbol anotando el camino, 0 al ir a la izquierda, 1 a la derecha
// El camino guarda los 0s y 1s recorridos hasta ahora y largo cuantos van
// Al llegar a una hoja, el camino completo es el codigo de esa letra
void generarCodigos(Nodo *nodo, char *camino, int largo, Diccionario *diccionario){
    if(nodo == NULL){
        return;
    }

    if(nodo->izquierdo == NULL && nodo->derecho == NULL){
        if(largo == 0){
            camino[largo] = '0';
            largo++;
        }
        camino[largo] = '\0';

        Codigo *nuevo = &diccionario->codigos[diccionario->cantidad];
        nuevo->caracter = nodo->caracter;
        strcpy(nuevo->bits, camino);
        diccionario->cantidad++;
        return;
    }

    camino[largo] = '0';
    generarCodigos(nodo->izquierdo, camino, largo + 1, diccionario);

    camino[largo] = '1';
    generarCodigos(nodo->derecho, camino, largo + 1, diccionario);
}

void imprimirDiccionario(Diccionario *diccionario){
    printf("Caracter  Codigo\n");
    for(int i = 0; i < diccionario->cantidad; i++){
        printf("'%c'       %s\n", diccionario->codigos[i].caracter, diccionario->codigos[i].bits);
    }
}

// Busca una letra en el diccionario y regresa su codigo
// Regresa NULL si la letra no esta
char *buscarCodigo(Diccionario *diccionario, unsigned char caracter){
    for(int i = 0; i < diccionario->cantidad; i++){
        if(diccionario->codigos[i].caracter == caracter){
            return diccionario->codigos[i].bits;
        }
    }
    return NULL;
}

// Convierte el texto en una cadena de 0s y 1s, cambiando cada letra por su codigo
char *codificar(char *texto, Diccionario *diccionario){
    // Primera pasada: sumar cuantos bits va a ocupar todo el texto
    int totalBits = 0;
    for(char *ptr = texto; *ptr != '\0'; ptr++){
        totalBits += strlen(buscarCodigo(diccionario, (unsigned char)*ptr));
    }

    char *codificado = malloc(totalBits + 1);
    if(codificado == NULL) exit(1);

    // Segunda pasada: copiar el codigo de cada letra, uno despues del otro.
    char *destino = codificado;
    for(char *ptr = texto; *ptr != '\0'; ptr++){
        char *bits = buscarCodigo(diccionario, (unsigned char)*ptr);
        strcpy(destino, bits);
        destino += strlen(bits);
    }
    *destino = '\0';

    return codificado;
}

// Recupera el texto original leyendo la cadena de 0s y 1s y bajando por el arbol
// con 0 se va a la izquierda y con 1 a la derecha. Al llegar a una hoja se
// guarda su letra y se regresa a la raiz para empezar con la siguiente
char *decodificar(char *codificado, Nodo *raiz){
    char *resultado = malloc(raiz->frecuencia + 1);
    if(resultado == NULL) exit(1);

    int raizEsHoja = (raiz->izquierdo == NULL && raiz->derecho == NULL);

    int letras = 0;
    Nodo *actual = raiz;
    for(char *bit = codificado; *bit != '\0'; bit++){
        if(!raizEsHoja){
            if(*bit == '0'){
                actual = actual->izquierdo;
            } else {
                actual = actual->derecho;
            }
        }

        if(actual->izquierdo == NULL && actual->derecho == NULL){
            resultado[letras] = (char)actual->caracter;
            letras++;
            actual = raiz;
        }
    }
    resultado[letras] = '\0';

    return resultado;
}

int main() {
    char *texto = "The sun is a huge ball of gases. It has a huge diameter. It is so huge that it can hold millions of planets inside it. The Sun is mainly made up of hydrogen and helium gas.";

    //Arreglo para cuenta de repeticiones por caracter
    Frecuencia frecuencias[MAX];
    char *ptr = texto;

    for(int i = 0; i < MAX; i++){
        frecuencias[i].caracter = (unsigned char)i;
        frecuencias[i].repeticiones = 0;
    }

    while(*ptr != '\0'){
        frecuencias[(unsigned char)*ptr].repeticiones++;
        ptr++;
    }

    //Tabla de repeticiones ordenada de menor a mayor
    ordenarFrecuencias(frecuencias);
    imprimirFrecuencias(frecuencias);
    printf("\n");

    // Una hoja por cada caracter que aparece en el texto
    Cola cola = {0};
    for(int i = 0; i < MAX; i++){
        if(frecuencias[i].repeticiones > 0){
            insertar(&cola, crearNodo(frecuencias[i].caracter, frecuencias[i].repeticiones, NULL, NULL));
        }
    }

    //Construccion de arbol
    Nodo *raiz = construccionArbol(&cola);

    //Impresion del arbol por niveles
    imprimirArbol(raiz);

    //Diccionario con el codigo de cada caracter
    Diccionario diccionario = {0};
    char camino[MAX];
    generarCodigos(raiz, camino, 0, &diccionario);
    printf("\n");
    imprimirDiccionario(&diccionario);

    //Codificacion del texto a una cadena de 0s y 1s
    char *codificado = codificar(texto, &diccionario);
    int bitsOriginales = (int)strlen(texto) * 8;
    int bitsComprimidos = (int)strlen(codificado);
    printf("\nTexto codificado:\n%s\n", codificado);
    printf("\nBits originales: %d\n", bitsOriginales);
    printf("Bits comprimidos: %d\n", bitsComprimidos);

    //Descompresion usando el mismo arbol y comprobacion contra el original
    char *decodificado = decodificar(codificado, raiz);
    printf("\nTexto descomprimido:\n%s\n", decodificado);
    if(strcmp(texto, decodificado) == 0){
        printf("\nComprobacion: el texto descomprimido es igual al original :D\n");
    } else {
        printf("\nComprobacion: el texto descomprimido no fue igual al original :( ( Me haz de haber cambiado el texto >:( )\n");
    }

    //Liberacion de memoria
    free(decodificado);
    free(codificado);
    liberarArbol(raiz);

    return 0;
}