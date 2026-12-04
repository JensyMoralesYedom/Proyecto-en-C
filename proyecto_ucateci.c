#include <stdio.h>
#include <stdlib.h>
#include <time.h>

struct Nodo {
    int provincia;
    int sucursal;
    float recaudacion;
    struct Nodo *siguiente;
};

void mostrarPortada(void);
struct Nodo *crearNodo(int provincia, int sucursal, float recaudacion);
void insertarOrdenado(struct Nodo **cabeza, int provincia, int sucursal, float recaudacion);
void mostrarLista(const struct Nodo *cabeza);
float calcularTotal(const struct Nodo *cabeza);
float calcularPromedio(const struct Nodo *cabeza, int *cantidad);
void insertarResumen(struct Nodo **cabeza, float total);
void actualizarResumen(struct Nodo *cabeza, float nuevoTotal);
int eliminarInferiores(struct Nodo **cabeza, float promedio);
void liberarLista(struct Nodo **cabeza);
int esNodoResumen(const struct Nodo *nodo);

int main(void) {
    struct Nodo *lista = NULL;
    int provincia, sucursal;
    float recaudacion;
    int cantidadOriginal = 0;
    float totalOriginal = 0.0f;
    float promedio = 0.0f;
    int eliminados = 0;
    float totalActualizado = 0.0f;

    mostrarPortada();

    printf("=== PROCESO 2: INGRESO DE SUCURSALES ===\n");
    printf("Ingrese los datos de cada sucursal (codigo de provincia 0 para finalizar).\n\n");

    while (1) {
        printf("Codigo de provincia (0 para terminar): ");
        if (scanf("%d", &provincia) != 1) {
            printf("Entrada invalida. Finalizando ingreso.\n");
            break;
        }
        if (provincia == 0) {
            break;
        }

        printf("Numero de sucursal: ");
        if (scanf("%d", &sucursal) != 1) {
            printf("Entrada invalida.\n");
            break;
        }

        printf("Recaudacion mensual (millones de pesos): ");
        if (scanf("%f", &recaudacion) != 1) {
            printf("Entrada invalida.\n");
            break;
        }

        insertarOrdenado(&lista, provincia, sucursal, recaudacion);
        printf("Sucursal registrada ordenadamente.\n\n");
    }

    printf("\n=== PROCESO 3: LISTA ORIGINAL DE SUCURSALES ===\n");
    mostrarLista(lista);

    printf("\n=== PROCESO 5: CALCULO DEL PROMEDIO DE RECAUDACION ===\n");
    promedio = calcularPromedio(lista, &cantidadOriginal);
    if (cantidadOriginal > 0) {
        printf("Cantidad de sucursales originales: %d\n", cantidadOriginal);
        printf("Promedio general de recaudacion: %.2f millones de pesos\n", promedio);
    } else {
        printf("No se ingresaron sucursales. Promedio: 0.00 millones de pesos\n");
    }

    printf("\n=== PROCESO 4: INSERCION DEL NODO DE RESUMEN AL FINAL ===\n");
    totalOriginal = calcularTotal(lista);
    insertarResumen(&lista, totalOriginal);
    printf("Nodo de resumen insertado (Provincia = 100, Sucursal = 0, Total = %.2f).\n", totalOriginal);
    mostrarLista(lista);

    printf("\n=== PROCESO 6: ELIMINACION DE SUCURSALES INFERIORES AL PROMEDIO ===\n");
    if (cantidadOriginal > 0) {
        eliminados = eliminarInferiores(&lista, promedio);
        printf("Se eliminaron %d sucursal(es) con recaudacion inferior a %.2f millones.\n", eliminados, promedio);
        totalActualizado = calcularTotal(lista);
        actualizarResumen(lista, totalActualizado);
    } else {
        printf("Lista sin sucursales para evaluar.\n");
    }
    mostrarLista(lista);

    printf("\n=== PROCESO 7: INGRESO DE UNA NUEVA SUCURSAL ===\n");
    printf("Codigo de provincia: ");
    if (scanf("%d", &provincia) == 1 && provincia != 0) {
        printf("Numero de sucursal: ");
        scanf("%d", &sucursal);
        printf("Recaudacion mensual (millones de pesos): ");
        scanf("%f", &recaudacion);

        insertarOrdenado(&lista, provincia, sucursal, recaudacion);
        totalActualizado = calcularTotal(lista);
        actualizarResumen(lista, totalActualizado);
        printf("Nueva sucursal insertada y nodo de resumen actualizado.\n");
    } else {
        printf("No se agrego ninguna nueva sucursal.\n");
        totalActualizado = calcularTotal(lista);
    }

    printf("\n=== PROCESO 8: RESULTADOS FINALES Y LIBERACION DE MEMORIA ===\n");
    mostrarLista(lista);
    printf("\nTotal actualizado de recaudaciones: %.2f millones de pesos\n", totalActualizado);

    liberarLista(&lista);
    printf("Memoria liberada correctamente. Programa finalizado.\n");

    return 0;
}

void mostrarPortada(void) {
    time_t ahora = time(NULL);
    struct tm *infoTiempo = localtime(&ahora);
    char fechaHora[64];

    if (infoTiempo != NULL) {
        strftime(fechaHora, sizeof(fechaHora), "%d/%m/%Y %H:%M:%S", infoTiempo);
    } else {
        snprintf(fechaHora, sizeof(fechaHora), "No disponible");
    }

    printf("============================================================\n");
    printf("          UNIVERSIDAD CATOLICA DEL CIBAO (UCATECI)\n");
    printf("       Asignatura: Estructura de Datos (ISC 011 / ISC 089)\n");
    printf("    Proyecto Final: Administracion de Sucursales en C\n");
    printf("------------------------------------------------------------\n");
    printf("  Desarrollado por : [Estudiante(s)]\n");
    printf("  Fecha y Hora     : %s\n", fechaHora);
    printf("============================================================\n\n");
}

int esNodoResumen(const struct Nodo *nodo) {
    return (nodo != NULL && nodo->provincia == 100 && nodo->sucursal == 0);
}

struct Nodo *crearNodo(int provincia, int sucursal, float recaudacion) {
    struct Nodo *nuevo = (struct Nodo *)malloc(sizeof(struct Nodo));
    if (nuevo == NULL) {
        fprintf(stderr, "Error: No se pudo asignar memoria con malloc().\n");
        exit(EXIT_FAILURE);
    }
    nuevo->provincia = provincia;
    nuevo->sucursal = sucursal;
    nuevo->recaudacion = recaudacion;
    nuevo->siguiente = NULL;
    return nuevo;
}

void insertarOrdenado(struct Nodo **cabeza, int provincia, int sucursal, float recaudacion) {
    struct Nodo *nuevo = crearNodo(provincia, sucursal, recaudacion);
    struct Nodo *actual;

    if (*cabeza == NULL || esNodoResumen(*cabeza) ||
        provincia < (*cabeza)->provincia ||
        (provincia == (*cabeza)->provincia && sucursal < (*cabeza)->sucursal)) {
        nuevo->siguiente = *cabeza;
        *cabeza = nuevo;
        return;
    }

    actual = *cabeza;
    while (actual->siguiente != NULL &&
           !esNodoResumen(actual->siguiente) &&
           (actual->siguiente->provincia < provincia ||
            (actual->siguiente->provincia == provincia && actual->siguiente->sucursal < sucursal))) {
        actual = actual->siguiente;
    }

    nuevo->siguiente = actual->siguiente;
    actual->siguiente = nuevo;
}

void mostrarLista(const struct Nodo *cabeza) {
    const struct Nodo *actual = cabeza;
    int indice = 1;

    if (actual == NULL) {
        printf("La lista esta vacia.\n");
        return;
    }

    printf("%-5s %-12s %-12s %-18s\n", "No.", "Provincia", "Sucursal", "Recaudacion (M)");
    printf("--------------------------------------------------\n");

    while (actual != NULL) {
        if (esNodoResumen(actual)) {
            printf("%-5s %-12d %-12d %-18.2f [RESUMEN GENERAL]\n",
                   "*", actual->provincia, actual->sucursal, actual->recaudacion);
        } else {
            printf("%-5d %-12d %-12d %-18.2f\n",
                   indice, actual->provincia, actual->sucursal, actual->recaudacion);
            indice++;
        }
        actual = actual->siguiente;
    }
}

float calcularTotal(const struct Nodo *cabeza) {
    const struct Nodo *actual = cabeza;
    float total = 0.0f;

    while (actual != NULL) {
        if (!esNodoResumen(actual)) {
            total += actual->recaudacion;
        }
        actual = actual->siguiente;
    }
    return total;
}

float calcularPromedio(const struct Nodo *cabeza, int *cantidad) {
    const struct Nodo *actual = cabeza;
    float suma = 0.0f;
    int conteo = 0;

    while (actual != NULL) {
        if (!esNodoResumen(actual)) {
            suma += actual->recaudacion;
            conteo++;
        }
        actual = actual->siguiente;
    }

    if (cantidad != NULL) {
        *cantidad = conteo;
    }

    if (conteo == 0) {
        return 0.0f;
    }
    return suma / conteo;
}

void insertarResumen(struct Nodo **cabeza, float total) {
    struct Nodo *nuevo = crearNodo(100, 0, total);
    struct Nodo *actual;

    if (*cabeza == NULL) {
        *cabeza = nuevo;
        return;
    }

    actual = *cabeza;
    while (actual->siguiente != NULL) {
        actual = actual->siguiente;
    }
    actual->siguiente = nuevo;
}

void actualizarResumen(struct Nodo *cabeza, float nuevoTotal) {
    struct Nodo *actual = cabeza;

    while (actual != NULL) {
        if (esNodoResumen(actual)) {
            actual->recaudacion = nuevoTotal;
            return;
        }
        actual = actual->siguiente;
    }
}

int eliminarInferiores(struct Nodo **cabeza, float promedio) {
    struct Nodo *actual = *cabeza;
    struct Nodo *anterior = NULL;
    struct Nodo *aEliminar = NULL;
    int eliminados = 0;

    while (actual != NULL) {
        if (!esNodoResumen(actual) && actual->recaudacion < promedio) {
            aEliminar = actual;
            if (anterior == NULL) {
                *cabeza = actual->siguiente;
                actual = *cabeza;
            } else {
                anterior->siguiente = actual->siguiente;
                actual = anterior->siguiente;
            }
            free(aEliminar);
            eliminados++;
        } else {
            anterior = actual;
            actual = actual->siguiente;
        }
    }

    return eliminados;
}

void liberarLista(struct Nodo **cabeza) {
    struct Nodo *actual = *cabeza;
    struct Nodo *siguiente = NULL;

    while (actual != NULL) {
        siguiente = actual->siguiente;
        free(actual);
        actual = siguiente;
    }
    *cabeza = NULL;
}
