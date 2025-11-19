#include <stdio.h>
#include <string.h>
#include "inventario.h"
#include "lectura.h"

// Función para ingresar un producto 
void ingresarProducto(char nombres[][50], float precios[], int indice) {
    printf("Nombre del producto: ");
    fgets(nombres[indice], 50, stdin);
    nombres[indice][strcspn(nombres[indice], "\n")] = '\0';
    
    precios[indice] = ingresaFloat("Precio del producto");
}

// Función para mostrar un producto
void mostrarProducto(char nombre[], float precio, int indice) {
    printf("%2d. %-30s $%8.2f\n", indice + 1, nombre, precio);
}

// Función para calcular el precio total
float calcularPrecioTotal(float precios[], int contador) {
    float total = 0;
    int i;
    for(i = 0; i < contador; i++) {
        total += precios[i];
    }
    return total;
}

// Función para encontrar productos más caro y más barato
void encontrarExtremos(char nombres[][50], float precios[], int contador) {
    int indiceCaro = 0, indiceBarato = 0;
    int i;
    
    for(i = 1; i < contador; i++) {
        if(precios[i] > precios[indiceCaro]) {
            indiceCaro = i;
        }
        if(precios[i] < precios[indiceBarato]) {
            indiceBarato = i;
        }
    }
    
    printf("\nPRODUCTO MAS CARO:\n");
    mostrarProducto(nombres[indiceCaro], precios[indiceCaro], indiceCaro);
    printf("\nPRODUCTO MAS BARATO:\n");
    mostrarProducto(nombres[indiceBarato], precios[indiceBarato], indiceBarato);
}

// Función para calcular el precio promedio
float calcularPromedio(float precios[], int contador) {
    float total = calcularPrecioTotal(precios, contador);
    return total / contador;
}

// Función para buscar producto por nombre
void buscarPorNombre(char nombres[][50], float precios[], int contador) {
    char nombreBuscado[50];
    int i, encontrado = 0;
    
    printf("Ingrese el nombre a buscar: ");
    fgets(nombreBuscado, sizeof(nombreBuscado), stdin);
    nombreBuscado[strcspn(nombreBuscado, "\n")] = '\0';
    
    printf("\n--- RESULTADOS DE BUSQUEDA ---\n");
    for(i = 0; i < contador; i++) {
        if(strcmp(nombres[i], nombreBuscado) == 0) {
            mostrarProducto(nombres[i], precios[i], i);
            encontrado = 1;
        }
    }
    
    if(!encontrado) {
        printf("No se encontro el producto '%s'\n", nombreBuscado);
    }
}

// Función para mostrar todo el inventario
void mostrarInventario(char nombres[][50], float precios[], int contador) {
    int i;
    printf("\n--- INVENTARIO COMPLETO (%d productos) ---\n", contador);
    for(i = 0; i < contador; i++) {
        mostrarProducto(nombres[i], precios[i], i);
    }
    
    float total = calcularPrecioTotal(precios, contador);
    float promedio = calcularPromedio(precios, contador);
    printf("\n--- RESUMEN ---\n");
    printf("Total inventario: $%.2f\n", total);
    printf("Precio promedio:  $%.2f\n", promedio);
}

// Función: Submenú para ingresar múltiples productos
int menuIngresarProductos(char nombres[][50], float precios[], int contador) {
    int opcionSubmenu;
    int nuevoContador = contador;  // Trabajamos con una copia
    
    do {
        printf("\n--- SUBMENU INGRESAR PRODUCTOS ---\n");
        printf("Productos actuales: %d/%d\n", nuevoContador, MAX);
        printf("1. Agregar nuevo producto\n");
        printf("2. Ver productos ingresados\n");
        printf("0. Volver al menu principal\n");
        
        opcionSubmenu = ingresoEntre("Seleccione una opcion", 0, 2);
        
        switch (opcionSubmenu) {
            case 1:
                if (nuevoContador >= MAX) {
                    printf("Inventario lleno. No se pueden agregar mas productos.\n");
                } else {
                    printf("\n--- INGRESAR PRODUCTO %d ---\n", nuevoContador + 1);
                    ingresarProducto(nombres, precios, nuevoContador);
                    nuevoContador++;  // Incrementamos la copia
                    printf("Producto ingresado exitosamente.\n");
                }
                break;
                
            case 2:
                if (nuevoContador == 0) {
                    printf("No hay productos ingresados.\n");
                } else {
                    printf("\n--- PRODUCTOS INGRESADOS (%d) ---\n", nuevoContador);
                    int i;
                    for(i = 0; i < nuevoContador; i++) {
                        mostrarProducto(nombres[i], precios[i], i);
                    }
                }
                break;
        }
    } while(opcionSubmenu != 0);
    
    return nuevoContador;  // Devolvemos el nuevo valor
}