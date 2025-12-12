#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define MAX_LIBROS 10

struct Libro {
    int id;
    char titulo[100];
    char autor[50];
    int anio;
    char estado[20];
};

// ======= PROTOTIPOS =======
int leerEntero(const char *mensaje);
void leerCadena(const char *mensaje, char *cadena, int max);
void registrarLibro(struct Libro libros[], int *contador);
void mostrarLibros(struct Libro libros[], int contador);
void buscarLibro(struct Libro libros[], int contador);
void actualizarEstado(struct Libro libros[], int contador);
void eliminarLibro(struct Libro libros[], int *contador);
int menu();

// ======= FUNCIÓN MAIN =======
int main() {
    struct Libro libros[MAX_LIBROS];
    int contador = 0;
    int opcion;

    do {
        opcion = menu();

        switch (opcion) {
            case 1: registrarLibro(libros, &contador); break;
            case 2: mostrarLibros(libros, contador); break;
            case 3: buscarLibro(libros, contador); break;
            case 4: actualizarEstado(libros, contador); break;
            case 5: eliminarLibro(libros, &contador); break;
            case 6: printf("Saliendo...\n"); break;
        }

    } while (opcion != 6);

    return 0;
}

// ======= VALIDACIÓN DE ENTEROS =======
int leerEntero(const char *mensaje) {
    char entrada[50];
    int valido = 0;
    int numero;

    while (!valido) {
        printf("%s", mensaje);
        fgets(entrada, sizeof(entrada), stdin);

        // verificar que solo existan números
        int soloNumeros = 1;
        for (int i = 0; i < strlen(entrada) - 1; i++) {
            if (!isdigit(entrada[i])) {
                soloNumeros = 0;
                break;
            }
        }

        if (soloNumeros) {
            numero = atoi(entrada);
            valido = 1;
        } else {
            printf("Entrada inválida. Ingrese solo números enteros.\n");
        }
    }

    return numero;
}

// ======== VALIDACIÓN DE CADENAS ========
void leerCadena(const char *mensaje, char *cadena, int max) {
    int valido = 0;

    while (!valido) {
        printf("%s", mensaje);
        fgets(cadena, max, stdin);
        cadena[strcspn(cadena, "\n")] = '\0';

        // validar que no esté vacía ni llena de espacios
        int soloEspacios = 1;
        for (int i = 0; cadena[i] != '\0'; i++) {
            if (!isspace(cadena[i])) {
                soloEspacios = 0;
                break;
            }
        }

        if (strlen(cadena) == 0 || soloEspacios) {
            printf("Entrada inválida. No puede estar vacía.\n");
        } else {
            valido = 1;
        }
    }
}

// ======== MENÚ VALIDADO ========
int menu() {
    printf("\n===== MENU BIBLIOTECA =====\n");
    printf("1. Registrar libro\n");
    printf("2. Mostrar libros\n");
    printf("3. Buscar libro\n");
    printf("4. Actualizar estado del libro\n");
    printf("5. Eliminar libro\n");
    printf("6. Salir\n");

    int opcion = leerEntero("Seleccione una opcion: ");

    while (opcion < 1 || opcion > 6) {
        printf("Opción fuera de rango.\n");
        opcion = leerEntero("Seleccione una opcion válida: ");
    }

    return opcion;
}

// ======= REGISTRAR LIBRO =======
void registrarLibro(struct Libro libros[], int *contador) {
    if (*contador >= MAX_LIBROS) {
        printf("No se pueden agregar más libros.\n");
        return;
    }

    struct Libro nuevo;

    nuevo.id = leerEntero("Ingrese ID del libro: ");

    // validar ID único
    for (int i = 0; i < *contador; i++) {
        if (libros[i].id == nuevo.id) {
            printf("El ID ya existe.\n");
            return;
        }
    }

    leerCadena("Ingrese titulo: ", nuevo.titulo, 100);
    leerCadena("Ingrese autor: ", nuevo.autor, 50);
    nuevo.anio = leerEntero("Ingrese año de publicacion: ");

    strcpy(nuevo.estado, "Disponible");

    libros[*contador] = nuevo;
    (*contador)++;

    printf("Libro registrado correctamente.\n");
}

// ======= MOSTRAR LIBROS =======
void mostrarLibros(struct Libro libros[], int contador) {
    if (contador == 0) {
        printf("No hay libros registrados.\n");
        return;
    }

    printf("\n%-5s %-30s %-20s %-10s %-12s\n", "ID", "Titulo", "Autor", "Año", "Estado");
    printf("-------------------------------------------------------------------------------\n");

    for (int i = 0; i < contador; i++) {
        printf("%-5d %-30s %-20s %-10d %-12s\n",
               libros[i].id,
               libros[i].titulo,
               libros[i].autor,
               libros[i].anio,
               libros[i].estado);
    }
}

// ======= BUSCAR LIBRO =======
void buscarLibro(struct Libro libros[], int contador) {
    if (contador == 0) {
        printf("No hay libros registrados.\n");
        return;
    }

    int opcion = leerEntero("Buscar por: 1-ID | 2-Titulo: ");

    if (opcion == 1) {
        int id = leerEntero("Ingrese ID: ");

        for (int i = 0; i < contador; i++) {
            if (libros[i].id == id) {
                printf("\nID: %d\nTitulo: %s\nAutor: %s\nAño: %d\nEstado: %s\n",
                       libros[i].id, libros[i].titulo, libros[i].autor, libros[i].anio, libros[i].estado);
                return;
            }
        }
        printf("No se encontró el libro.\n");

    } else if (opcion == 2) {
        char titulo[100];
        leerCadena("Ingrese el titulo: ", titulo, 100);

        for (int i = 0; i < contador; i++) {
            if (strcmp(libros[i].titulo, titulo) == 0) {
                printf("\nID: %d\nTitulo: %s\nAutor: %s\nAño: %d\nEstado: %s\n",
                       libros[i].id, libros[i].titulo, libros[i].autor, libros[i].anio, libros[i].estado);
                return;
            }
        }

        printf("No se encontró el libro.\n");
    }
}

// ======= ACTUALIZAR ESTADO =======
void actualizarEstado(struct Libro libros[], int contador) {
    if (contador == 0) {
        printf("No hay libros registrados.\n");
        return;
    }

    int id = leerEntero("Ingrese ID del libro: ");

    for (int i = 0; i < contador; i++) {
        if (libros[i].id == id) {
            if (strcmp(libros[i].estado, "Disponible") == 0)
                strcpy(libros[i].estado, "Prestado");
            else
                strcpy(libros[i].estado, "Disponible");

            printf("Estado actualizado.\n");
            return;
        }
    }

    printf("No se encontró el libro.\n");
}

// ======= ELIMINAR LIBRO =======
void eliminarLibro(struct Libro libros[], int *contador) {
    if (*contador == 0) {
        printf("No hay libros registrados.\n");
        return;
    }

    int id = leerEntero("Ingrese ID del libro a eliminar: ");

    for (int i = 0; i < *contador; i++) {
        if (libros[i].id == id) {
            for (int j = i; j < *contador - 1; j++)
                libros[j] = libros[j + 1];

            (*contador)--;
            printf("Libro eliminado correctamente.\n");
            return;
        }
    }

    printf("No se encontró el ID.\n");
}
