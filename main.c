#include <stdio.h>
#include "inventario.h"
#include "lectura.h"

int main() {
    char nombres[MAX][50];  // Arreglo para nombres
    float precios[MAX];     // Arreglo para precios
    int opcion;
    int contador = 0;
    
    do {
        printf("\n--- MENU DE INVENTARIO ---\n");
        printf("1. Ingresar productos\n");
        printf("2. Calcular el precio total del inventario\n");
        printf("3. Encontrar el producto mas caro y el mas barato\n");
        printf("4. Calcular el precio promedio de los productos\n");
        printf("5. Buscar un producto por nombre\n");
        printf("6. Mostrar todos los productos\n");
        printf("0. Salir\n");
        
        opcion = ingresoEntre("Seleccione una opcion", 0, 6);
        
        switch (opcion) {
            case 1:
                contador = menuIngresarProductos(nombres, precios, contador);
                break;
            case 2:
                if (contador == 0) {
                    printf("No hay productos en el inventario.\n");
                } else {
                    float total = calcularPrecioTotal(precios, contador);
                    printf("\nPRECIO TOTAL DEL INVENTARIO: $%.2f\n", total);
                }
                break;
                
            case 3:
                if (contador == 0) {
                    printf("No hay productos en el inventario.\n");
                } else {
                    encontrarExtremos(nombres, precios, contador);
                }
                break;
                
            case 4:
                if (contador == 0) {
                    printf("No hay productos en el inventario.\n");
                } else {
                    float promedio = calcularPromedio(precios, contador);
                    printf("\nPRECIO PROMEDIO: $%.2f\n", promedio);
                }
                break;
                
            case 5:
                if (contador == 0) {
                    printf("No hay productos en el inventario.\n");
                } else {
                    buscarPorNombre(nombres, precios, contador);
                }
                break;
                
            case 6:
                if (contador == 0) {
                    printf("No hay productos en el inventario.\n");
                } else {
                    mostrarInventario(nombres, precios, contador);
                }
                break;
                
            case 0:
                printf("Saliendo del programa...\n");
                break;
                
            default:
                printf("Opcion no valida.\n");
                break;
        }
    } while(opcion != 0);
    
    return 0;
}