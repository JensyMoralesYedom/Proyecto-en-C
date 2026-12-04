/*
 * Universidad Catolica del Cibao (UCATECI)
 * Asignatura : Estructura de Datos (ISC 011 001 / ISC 089 001)
 * Proyecto   : Administracion de sucursales de UCATECI mediante
 *              listas simplemente enlazadas
 * Lenguaje   : C  (programa de consola, tema rojo y naranja)
 * Autores    : Yadier Abreu (2024-0615), Jensy Morales (2024-0821)
 *
 * Compilar y ejecutar en Dev-C++: F11.
 * Nota: el archivo esta escrito solo con caracteres ASCII; los acentos (AA, EE,
 * II, OO, UU) y los simbolos de las cajas (B_...) son macros que salen en UTF-8.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
#include <time.h>

#ifdef _WIN32
#include <windows.h>
#ifndef ENABLE_VIRTUAL_TERMINAL_PROCESSING
#define ENABLE_VIRTUAL_TERMINAL_PROCESSING 0x0004
#endif
#endif

#define CODIGO_RESUMEN_PROVINCIA 100
#define CODIGO_RESUMEN_SUCURSAL  0
#define TOLERANCIA               0.0001   /* evita errores de redondeo al comparar floats */
#define ANCHO                    61       /* ancho interior de las cajas */

/* ---------- Simbolos para dibujar (UTF-8) ---------- */
#define B_DH  "\342\225\220"   /* = */
#define B_DV  "\342\225\221"   /* | */
#define B_DTL "\342\225\224"
#define B_DTR "\342\225\227"
#define B_DBL "\342\225\232"
#define B_DBR "\342\225\235"
#define B_DML "\342\225\240"
#define B_DMR "\342\225\243"
#define B_SH  "\342\224\200"
#define B_SV  "\342\224\202"
#define B_STL "\342\224\214"
#define B_STR "\342\224\220"
#define B_SBL "\342\224\224"
#define B_SBR "\342\224\230"
#define B_SML "\342\224\234"
#define B_SMR "\342\224\244"
#define B_STC "\342\224\254"
#define B_SBC "\342\224\264"
#define B_SX  "\342\224\274"
#define B_BLOQUE "\342\226\210"
#define B_PUNTO "\342\200\242"
#define B_FLECHA "\302\273"

/* ---------- Letras acentuadas (UTF-8) ---------- */
#define AA "\303\241"
#define EE "\303\251"
#define II "\303\255"
#define OO "\303\263"
#define UU "\303\272"
#define OM "\303\223"

/* ---------- PROCESO 1: Estructura de datos ---------- */
struct Nodo {
    int provincia;
    int sucursal;
    float recaudacion;
    struct Nodo *siguiente;
};

/* ---------- Prototipos: lista ---------- */
struct Nodo *crearNodo(int provincia, int sucursal, float recaudacion);
void insertarOrdenado(struct Nodo **cabeza, int provincia, int sucursal, float recaudacion);
float calcularTotal(const struct Nodo *cabeza);
float calcularPromedio(const struct Nodo *cabeza, int *cantidad);
void insertarResumen(struct Nodo **cabeza, float total);
void actualizarResumen(struct Nodo *cabeza, float nuevoTotal);
int debeEliminarse(const struct Nodo *nodo, float promedio);
int eliminarInferiores(struct Nodo **cabeza, float promedio);
int liberarLista(struct Nodo **cabeza);
int esNodoResumen(const struct Nodo *nodo);
int existeSucursal(const struct Nodo *cabeza, int sucursal);

/* ---------- Prototipos: presentacion ---------- */
void mostrarPortada(void);
void mostrarLista(const struct Nodo *cabeza);

/* =====================================================================
 *  CONSOLA: colores (rojo y naranja), limpieza y utilidades de texto
 * ===================================================================== */

enum { C_RESET, C_ROJO, C_NARANJA, C_BLANCO, C_GRIS, C_TITULO };

static int modoVT = 1;   /* 1 = secuencias ANSI disponibles */

#ifdef _WIN32
static HANDLE hSalida = NULL;
static WORD atributosOriginales = 7;
static UINT paginaOriginal = 0;
#endif

static void iniciarConsola(void) {
#ifdef _WIN32
    CONSOLE_SCREEN_BUFFER_INFO info;
    DWORD modo = 0;

    hSalida = GetStdHandle(STD_OUTPUT_HANDLE);
    if (GetConsoleScreenBufferInfo(hSalida, &info)) {
        atributosOriginales = info.wAttributes;
    }
    paginaOriginal = GetConsoleOutputCP();
    SetConsoleOutputCP(65001);                       /* UTF-8 */
    SetConsoleTitleA("UCATECI - Administracion de Sucursales");

    modoVT = 0;
    if (GetConsoleMode(hSalida, &modo) &&
        SetConsoleMode(hSalida, modo | ENABLE_VIRTUAL_TERMINAL_PROCESSING)) {
        modoVT = 1;                                   /* colores 256 */
    }
#endif
}

static void restaurarConsola(void) {
#ifdef _WIN32
    fflush(stdout);
    if (!modoVT) {
        SetConsoleTextAttribute(hSalida, atributosOriginales);
    }
    SetConsoleOutputCP(paginaOriginal);
#endif
    if (modoVT) {
        fputs("\033[0m", stdout);
    }
    fflush(stdout);
}

/* Colores: con ANSI usa rojo (196) y naranja (208); sin ANSI usa los colores
   de consola mas parecidos (rojo y amarillo oscuro). */
static void color(int c) {
#ifdef _WIN32
    if (!modoVT) {
        WORD a;
        switch (c) {
            case C_ROJO:    a = FOREGROUND_RED | FOREGROUND_INTENSITY; break;
            case C_NARANJA: a = FOREGROUND_RED | FOREGROUND_GREEN; break;
            case C_BLANCO:  a = FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE | FOREGROUND_INTENSITY; break;
            case C_GRIS:    a = FOREGROUND_INTENSITY; break;
            case C_TITULO:  a = BACKGROUND_RED | FOREGROUND_RED | FOREGROUND_GREEN |
                                FOREGROUND_BLUE | FOREGROUND_INTENSITY; break;
            default:        a = atributosOriginales; break;
        }
        fflush(stdout);
        SetConsoleTextAttribute(hSalida, a);
        return;
    }
#endif
    switch (c) {
        case C_ROJO:    fputs("\033[38;5;196m", stdout); break;
        case C_NARANJA: fputs("\033[38;5;208m", stdout); break;
        case C_BLANCO:  fputs("\033[97m", stdout); break;
        case C_GRIS:    fputs("\033[38;5;245m", stdout); break;
        case C_TITULO:  fputs("\033[1;97;48;5;160m", stdout); break;
        default:        fputs("\033[0m", stdout); break;
    }
}

/* Color 256 para el degradado del logo (rojo -> naranja). */
static void colorN(int n) {
    if (modoVT) {
        printf("\033[1;38;5;%dm", n);
    } else {
        color(n <= 203 ? C_ROJO : C_NARANJA);
    }
}

static void limpiar(void) {
#ifdef _WIN32
    if (!modoVT) {
        fflush(stdout);
        system("cls");
        return;
    }
#endif
    fputs("\033[2J\033[H", stdout);
}

/* Largo visible de un texto UTF-8 (cuenta caracteres, no bytes). */
static int anchoVisible(const char *s) {
    int n = 0;
    for (; *s; s++) {
        if (((unsigned char)*s & 0xC0) != 0x80) {
            n++;
        }
    }
    return n;
}

static void repetir(const char *s, int veces) {
    while (veces-- > 0) {
        fputs(s, stdout);
    }
}

/* alineacion: 0 izquierda, 1 centro, 2 derecha */
static void imprimirPad(const char *s, int ancho, int alineacion) {
    int visible = anchoVisible(s);
    int falta = (ancho > visible) ? ancho - visible : 0;
    int izq = (alineacion == 0) ? 0 : (alineacion == 1 ? falta / 2 : falta);

    repetir(" ", izq);
    fputs(s, stdout);
    repetir(" ", falta - izq);
}

/* ---------- Cajas ---------- */
static void bordeSuperior(void) {
    color(C_ROJO);
    fputs(B_DTL, stdout);
    repetir(B_DH, ANCHO);
    fputs(B_DTR, stdout);
    color(C_RESET);
    putchar('\n');
}

static void bordeMedio(void) {
    color(C_ROJO);
    fputs(B_DML, stdout);
    repetir(B_DH, ANCHO);
    fputs(B_DMR, stdout);
    color(C_RESET);
    putchar('\n');
}

static void bordeInferior(void) {
    color(C_ROJO);
    fputs(B_DBL, stdout);
    repetir(B_DH, ANCHO);
    fputs(B_DBR, stdout);
    color(C_RESET);
    putchar('\n');
}

static void lineaCaja(int colTexto, const char *texto, int alineacion) {
    color(C_ROJO);
    fputs(B_DV, stdout);
    color(colTexto);
    imprimirPad(texto, ANCHO, alineacion);
    color(C_ROJO);
    fputs(B_DV, stdout);
    color(C_RESET);
    putchar('\n');
}

/* Mensajes sueltos: "  texto" en el color pedido. */
static void mensaje(int col, const char *formato, ...) {
    char buffer[300];
    va_list args;

    va_start(args, formato);
    vsnprintf(buffer, sizeof(buffer), formato, args);
    va_end(args);

    color(col);
    printf("  %s\n", buffer);
    color(C_RESET);
}

static void tituloProceso(const char *numero, const char *texto) {
    char buffer[120];

    snprintf(buffer, sizeof(buffer), "%s  -  %s", numero, texto);
    bordeSuperior();
    lineaCaja(C_TITULO, buffer, 1);
    bordeInferior();
    putchar('\n');
}

static void pausa(const char *texto) {
    char descarte[16];

    putchar('\n');
    color(C_GRIS);
    printf("  %s ", texto);
    color(C_RESET);
    fflush(stdout);
    if (fgets(descarte, sizeof(descarte), stdin) == NULL) {
        putchar('\n');
    }
}

/* =====================================================================
 *  LECTURA SEGURA DE DATOS
 * ===================================================================== */

/* Lee un entero entre minimo y maximo. Devuelve 0 si se acabo la entrada. */
static int leerEntero(const char *pregunta, int minimo, int maximo, int *valor) {
    char linea[64];
    char *fin;
    long numero;

    while (1) {
        color(C_NARANJA);
        printf("  %s %s: ", B_FLECHA, pregunta);
        color(C_RESET);
        fflush(stdout);
        if (fgets(linea, sizeof(linea), stdin) == NULL) {
            return 0;
        }
        numero = strtol(linea, &fin, 10);
        if (fin == linea) {
            mensaje(C_ROJO, "! Entrada inv" AA "lida. Escriba un n" UU "mero entero.");
            continue;
        }
        while (*fin == ' ' || *fin == '\t' || *fin == '\n' || *fin == '\r') {
            fin++;
        }
        if (*fin != '\0') {
            mensaje(C_ROJO, "! Entrada inv" AA "lida. Escriba solo un n" UU "mero entero.");
            continue;
        }
        if (numero < minimo || numero > maximo) {
            mensaje(C_ROJO, "! Valor fuera de rango (%d a %d).", minimo, maximo);
            continue;
        }
        *valor = (int)numero;
        return 1;
    }
}

/* Lee un numero real no negativo (acepta coma o punto decimal). */
static int leerReal(const char *pregunta, float *valor) {
    char linea[64];
    char *fin;
    char *coma;
    double numero;

    while (1) {
        color(C_NARANJA);
        printf("  %s %s: ", B_FLECHA, pregunta);
        color(C_RESET);
        fflush(stdout);
        if (fgets(linea, sizeof(linea), stdin) == NULL) {
            return 0;
        }
        coma = strchr(linea, ',');
        if (coma != NULL) {
            *coma = '.';
        }
        numero = strtod(linea, &fin);
        if (fin == linea) {
            mensaje(C_ROJO, "! Entrada inv" AA "lida. Escriba un n" UU "mero.");
            continue;
        }
        while (*fin == ' ' || *fin == '\t' || *fin == '\n' || *fin == '\r') {
            fin++;
        }
        if (*fin != '\0') {
            mensaje(C_ROJO, "! Entrada inv" AA "lida. Escriba solo un n" UU "mero.");
            continue;
        }
        if (numero < 0.0 || numero > 1.0e9) {
            mensaje(C_ROJO, "! La recaudaci" OO "n debe estar entre 0 y 1000000000.");
            continue;
        }
        *valor = (float)numero;
        return 1;
    }
}

/* Pide provincia, sucursal y recaudacion e inserta ordenadamente.
   Devuelve 1 si inserto una sucursal; 0 si el usuario ingreso provincia 0. */
static int leerSucursal(struct Nodo **lista, const char *preguntaProvincia) {
    int provincia = 0;
    int sucursal = 0;
    float recaudacion = 0.0f;

    if (!leerEntero(preguntaProvincia, 0, CODIGO_RESUMEN_PROVINCIA - 1, &provincia)) {
        return 0;
    }
    if (provincia == 0) {
        return 0;
    }
    while (1) {
        if (!leerEntero("N" UU "mero de sucursal", 1, 1000000, &sucursal)) {
            return 0;
        }
        if (existeSucursal(*lista, sucursal)) {
            mensaje(C_ROJO, "! El n" UU "mero de sucursal %d ya existe. No se puede repetir.", sucursal);
            continue;
        }
        break;
    }
    if (!leerReal("Recaudaci" OO "n mensual (millones de pesos)", &recaudacion)) {
        return 0;
    }

    insertarOrdenado(lista, provincia, sucursal, recaudacion);
    return 1;
}

/* =====================================================================
 *  PROGRAMA PRINCIPAL
 * ===================================================================== */
int main(void) {
    struct Nodo *lista = NULL;               /* lista vacia (Proceso 1) */
    const struct Nodo *actual = NULL;
    int cantidadOriginal = 0;
    float totalOriginal = 0.0f;
    float promedio = 0.0f;
    int eliminados = 0;
    int liberados = 0;
    float totalActualizado = 0.0f;
    char texto[160];

    iniciarConsola();
    limpiar();
    mostrarPortada();

    /* PROCESO 2: ingreso ordenado hasta provincia == 0 */
    tituloProceso("PROCESO 2", "INGRESO DE SUCURSALES");
    mensaje(C_GRIS, "Escriba 0 en el c" OO "digo de provincia para finalizar.");
    mensaje(C_GRIS, "El c" OO "digo 100 est" AA " reservado para el nodo de resumen.");
    putchar('\n');

    while (leerSucursal(&lista, "C" OO "digo de provincia (0 para terminar)")) {
        mensaje(C_NARANJA, B_PUNTO " Sucursal registrada ordenadamente.");
        putchar('\n');
    }

    /* El promedio se calcula solo con las sucursales originales
       (antes de insertar el resumen y antes de eliminar). */
    promedio = calcularPromedio(lista, &cantidadOriginal);

    /* PROCESO 3: mostrar lista original */
    pausa("Presione Enter para ver la lista original...");
    limpiar();
    tituloProceso("PROCESO 3", "LISTA ORIGINAL DE SUCURSALES");
    mostrarLista(lista);

    /* PROCESO 4: nodo de resumen al final */
    pausa("Presione Enter para insertar el nodo de resumen...");
    limpiar();
    tituloProceso("PROCESO 4", "NODO DE RESUMEN AL FINAL");
    totalOriginal = calcularTotal(lista);
    insertarResumen(&lista, totalOriginal);
    mensaje(C_NARANJA, "Nodo de resumen insertado: Provincia = %d, Sucursal = %d, Total = %.2f",
            CODIGO_RESUMEN_PROVINCIA, CODIGO_RESUMEN_SUCURSAL, totalOriginal);
    putchar('\n');
    mostrarLista(lista);

    /* PROCESO 5: promedio */
    pausa("Presione Enter para calcular el promedio...");
    limpiar();
    tituloProceso("PROCESO 5", "PROMEDIO DE RECAUDACI" OM "N");
    bordeSuperior();
    snprintf(texto, sizeof(texto), "Sucursales originales: %d", cantidadOriginal);
    lineaCaja(C_BLANCO, texto, 1);
    bordeMedio();
    snprintf(texto, sizeof(texto), "Promedio general: %.2f millones de pesos", promedio);
    lineaCaja(C_NARANJA, texto, 1);
    bordeInferior();

    /* PROCESO 6: eliminar inferiores al promedio */
    pausa("Presione Enter para eliminar las sucursales inferiores al promedio...");
    limpiar();
    tituloProceso("PROCESO 6", "ELIMINACI" OM "N DE INFERIORES AL PROMEDIO");
    if (cantidadOriginal > 0) {
        mensaje(C_NARANJA, "Promedio de referencia: %.2f millones de pesos", promedio);
        putchar('\n');
        actual = lista;
        while (actual != NULL) {
            if (debeEliminarse(actual, promedio)) {
                mensaje(C_ROJO, "%s Se eliminar" AA ": provincia %d, sucursal %d (%.2f M)",
                        B_FLECHA, actual->provincia, actual->sucursal, actual->recaudacion);
            }
            actual = actual->siguiente;
        }
        eliminados = eliminarInferiores(&lista, promedio);
        if (eliminados == 0) {
            mensaje(C_NARANJA, "Ninguna sucursal est" AA " por debajo del promedio.");
        }
        totalActualizado = calcularTotal(lista);
        actualizarResumen(lista, totalActualizado);
        putchar('\n');
        mensaje(C_NARANJA, "Sucursales eliminadas: %d", eliminados);
    } else {
        mensaje(C_NARANJA, "La lista no tiene sucursales para evaluar.");
        totalActualizado = calcularTotal(lista);
    }
    putchar('\n');
    mostrarLista(lista);

    /* PROCESO 7: nueva sucursal ordenada, resumen actualizado */
    pausa("Presione Enter para ingresar una nueva sucursal...");
    limpiar();
    tituloProceso("PROCESO 7", "INGRESO DE UNA NUEVA SUCURSAL");
    mensaje(C_GRIS, "Escriba 0 en el c" OO "digo de provincia para no agregar ninguna.");
    putchar('\n');
    if (leerSucursal(&lista, "C" OO "digo de provincia de la nueva sucursal")) {
        totalActualizado = calcularTotal(lista);
        actualizarResumen(lista, totalActualizado);
        putchar('\n');
        mensaje(C_NARANJA, B_PUNTO " Nueva sucursal insertada y nodo de resumen actualizado.");
    } else {
        putchar('\n');
        mensaje(C_NARANJA, "No se agreg" OO " ninguna nueva sucursal.");
        totalActualizado = calcularTotal(lista);
    }
    putchar('\n');
    mostrarLista(lista);

    /* PROCESO 8: resultados finales y liberacion de memoria */
    pausa("Presione Enter para ver los resultados finales...");
    limpiar();
    tituloProceso("PROCESO 8", "RESULTADOS FINALES");
    mostrarLista(lista);
    putchar('\n');
    bordeSuperior();
    lineaCaja(C_TITULO, "TOTAL ACTUALIZADO DE RECAUDACIONES", 1);
    snprintf(texto, sizeof(texto), "%.2f millones de pesos", totalActualizado);
    lineaCaja(C_NARANJA, texto, 1);
    bordeInferior();

    liberados = liberarLista(&lista);
    putchar('\n');
    mensaje(C_NARANJA, "Memoria liberada con free(): %d nodo(s). Programa finalizado.", liberados);

    pausa("Presione Enter para salir...");
    restaurarConsola();
    return 0;
}

/* =====================================================================
 *  PORTADA
 * ===================================================================== */
void mostrarPortada(void) {
    static const char *letras[7][5] = {
        {"#   #", "#   #", "#   #", "#   #", " ### "},   /* U */
        {" ####", "#    ", "#    ", "#    ", " ####"},   /* C */
        {" ### ", "#   #", "#####", "#   #", "#   #"},   /* A */
        {"#####", "  #  ", "  #  ", "  #  ", "  #  "},   /* T */
        {"#####", "#    ", "#### ", "#    ", "#####"},   /* E */
        {" ####", "#    ", "#    ", "#    ", " ####"},   /* C */
        {"#####", "  #  ", "  #  ", "  #  ", "#####"}    /* I */
    };
    static const int degradado[5] = {196, 202, 208, 208, 214};
    time_t ahora = time(NULL);
    struct tm *infoTiempo = localtime(&ahora);
    char fechaHora[64];
    char linea[400];
    int fila, l, c;

    if (infoTiempo != NULL) {
        strftime(fechaHora, sizeof(fechaHora), "%d/%m/%Y %H:%M:%S", infoTiempo);
    } else {
        snprintf(fechaHora, sizeof(fechaHora), "No disponible");
    }

    bordeSuperior();
    lineaCaja(C_BLANCO, "", 1);

    /* Logo "UCATECI" con letras de bloques y degradado rojo -> naranja */
    for (fila = 0; fila < 5; fila++) {
        linea[0] = '\0';
        for (l = 0; l < 7; l++) {
            for (c = 0; c < 5; c++) {
                strcat(linea, letras[l][fila][c] == '#' ? B_BLOQUE : " ");
            }
            if (l < 6) {
                strcat(linea, " ");
            }
        }
        color(C_ROJO);
        fputs(B_DV, stdout);
        colorN(degradado[fila]);
        imprimirPad(linea, ANCHO, 1);
        color(C_ROJO);
        fputs(B_DV, stdout);
        color(C_RESET);
        putchar('\n');
    }

    lineaCaja(C_BLANCO, "", 1);
    lineaCaja(C_NARANJA, "UNIVERSIDAD CAT" OM "LICA DEL CIBAO", 1);
    lineaCaja(C_BLANCO, "Asignatura: Estructura de Datos (ISC 011 / ISC 089)", 1);
    lineaCaja(C_BLANCO, "Proyecto Final: Administraci" OO "n de Sucursales en C", 1);
    bordeMedio();
    lineaCaja(C_NARANJA, "  Desarrollado por:", 0);
    lineaCaja(C_BLANCO,  "     " B_FLECHA " Yadier Abreu    -  Matr" II "cula 2024-0615", 0);
    lineaCaja(C_BLANCO,  "     " B_FLECHA " Jensy Morales   -  Matr" II "cula 2024-0821", 0);
    bordeMedio();
    snprintf(linea, sizeof(linea), "  Fecha y hora: %s", fechaHora);
    lineaCaja(C_NARANJA, linea, 0);
    bordeInferior();
    putchar('\n');
}

/* =====================================================================
 *  TABLA DE SUCURSALES (PROCESO 3)
 * ===================================================================== */
static const int ANCHO_COL[5] = {4, 9, 9, 16, 9};
static const int ALINEA_COL[5] = {1, 1, 1, 2, 0};

static void lineaTabla(const char *izq, const char *med, const char *der) {
    int i;

    color(C_ROJO);
    fputs(izq, stdout);
    for (i = 0; i < 5; i++) {
        repetir(B_SH, ANCHO_COL[i] + 2);
        fputs(i < 4 ? med : der, stdout);
    }
    color(C_RESET);
    putchar('\n');
}

static void filaTabla(int colTexto, int centrarTodo, const char *celdas[5]) {
    int i;

    color(C_ROJO);
    fputs(B_SV, stdout);
    for (i = 0; i < 5; i++) {
        color(colTexto);
        putchar(' ');
        imprimirPad(celdas[i], ANCHO_COL[i], centrarTodo ? 1 : ALINEA_COL[i]);
        putchar(' ');
        color(C_ROJO);
        fputs(B_SV, stdout);
    }
    color(C_RESET);
    putchar('\n');
}

/* Recorre la lista del primer al ultimo nodo y la dibuja como tabla. */
void mostrarLista(const struct Nodo *cabeza) {
    const struct Nodo *actual = cabeza;
    const char *celdas[5];
    char sNumero[16], sProvincia[16], sSucursal[16], sRecaudacion[32];
    int indice = 1;
    int filas = 0;

    if (actual == NULL) {
        bordeSuperior();
        lineaCaja(C_NARANJA, "La lista est" AA " vac" II "a.", 1);
        bordeInferior();
        return;
    }

    lineaTabla(B_STL, B_STC, B_STR);
    celdas[0] = "No.";
    celdas[1] = "Provincia";
    celdas[2] = "Sucursal";
    celdas[3] = "Recaudaci" OO "n (M)";
    celdas[4] = "Nota";
    filaTabla(C_NARANJA, 1, celdas);
    lineaTabla(B_SML, B_SX, B_SMR);

    while (actual != NULL) {
        snprintf(sProvincia, sizeof(sProvincia), "%d", actual->provincia);
        snprintf(sSucursal, sizeof(sSucursal), "%d", actual->sucursal);
        snprintf(sRecaudacion, sizeof(sRecaudacion), "%.2f", actual->recaudacion);
        celdas[1] = sProvincia;
        celdas[2] = sSucursal;
        celdas[3] = sRecaudacion;

        if (esNodoResumen(actual)) {
            if (filas > 0) {
                lineaTabla(B_SML, B_SX, B_SMR);
            }
            celdas[0] = "*";
            celdas[4] = "RESUMEN";
            filaTabla(C_NARANJA, 0, celdas);
        } else {
            snprintf(sNumero, sizeof(sNumero), "%d", indice);
            celdas[0] = sNumero;
            celdas[4] = "";
            filaTabla(C_BLANCO, 0, celdas);
            indice++;
        }
        filas++;
        actual = actual->siguiente;
    }
    lineaTabla(B_SBL, B_SBC, B_SBR);
}

/* =====================================================================
 *  OPERACIONES SOBRE LA LISTA ENLAZADA
 * ===================================================================== */

int esNodoResumen(const struct Nodo *nodo) {
    return (nodo != NULL &&
            nodo->provincia == CODIGO_RESUMEN_PROVINCIA &&
            nodo->sucursal == CODIGO_RESUMEN_SUCURSAL);
}

int existeSucursal(const struct Nodo *cabeza, int sucursal) {
    const struct Nodo *actual = cabeza;

    while (actual != NULL) {
        if (!esNodoResumen(actual) && actual->sucursal == sucursal) {
            return 1;
        }
        actual = actual->siguiente;
    }
    return 0;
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

/* Inserta ordenando por provincia y luego por sucursal.
   Nunca inserta despues del nodo de resumen ni repite numero de sucursal. */
void insertarOrdenado(struct Nodo **cabeza, int provincia, int sucursal, float recaudacion) {
    struct Nodo *nuevo;
    struct Nodo *actual;

    if (existeSucursal(*cabeza, sucursal)) {
        return;
    }

    nuevo = crearNodo(provincia, sucursal, recaudacion);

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

/* Suma las recaudaciones de las sucursales (sin contar el nodo de resumen). */
float calcularTotal(const struct Nodo *cabeza) {
    const struct Nodo *actual = cabeza;
    double total = 0.0;

    while (actual != NULL) {
        if (!esNodoResumen(actual)) {
            total += actual->recaudacion;
        }
        actual = actual->siguiente;
    }
    return (float)total;
}

/* Promedio solo de sucursales (excluye el nodo de resumen). */
float calcularPromedio(const struct Nodo *cabeza, int *cantidad) {
    const struct Nodo *actual = cabeza;
    double suma = 0.0;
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
    return (float)(suma / conteo);
}

/* Agrega el nodo especial (100, 0, total) al final de la lista. */
void insertarResumen(struct Nodo **cabeza, float total) {
    struct Nodo *nuevo = crearNodo(CODIGO_RESUMEN_PROVINCIA, CODIGO_RESUMEN_SUCURSAL, total);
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

/* Una sucursal se elimina si esta por debajo del promedio.
   El resumen nunca se elimina; las iguales al promedio se conservan. */
int debeEliminarse(const struct Nodo *nodo, float promedio) {
    return (!esNodoResumen(nodo) &&
            (double)nodo->recaudacion < (double)promedio - TOLERANCIA);
}

/* Elimina sucursales inferiores al promedio (cabeza, intermedios o ultimo).
   Devuelve la cantidad de nodos eliminados. */
int eliminarInferiores(struct Nodo **cabeza, float promedio) {
    struct Nodo *actual = *cabeza;
    struct Nodo *anterior = NULL;
    struct Nodo *aEliminar = NULL;
    int eliminados = 0;

    while (actual != NULL) {
        if (debeEliminarse(actual, promedio)) {
            aEliminar = actual;
            if (anterior == NULL) {
                *cabeza = actual->siguiente;               /* eliminar la cabeza */
                actual = *cabeza;
            } else {
                anterior->siguiente = actual->siguiente;   /* intermedio o ultimo */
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

/* Libera todos los nodos. Devuelve cuantos libero. */
int liberarLista(struct Nodo **cabeza) {
    struct Nodo *actual = *cabeza;
    struct Nodo *siguiente = NULL;
    int liberados = 0;

    while (actual != NULL) {
        siguiente = actual->siguiente;
        free(actual);
        liberados++;
        actual = siguiente;
    }
    *cabeza = NULL;
    return liberados;
}
