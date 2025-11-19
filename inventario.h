#define MAX 10

void ingresarProducto(char nombres[][50], float precios[], int indice);
void mostrarProducto(char nombre[], float precio, int indice);
float calcularPrecioTotal(float precios[], int contador);
void encontrarExtremos(char nombres[][50], float precios[], int contador);
float calcularPromedio(float precios[], int contador);
void buscarPorNombre(char nombres[][50], float precios[], int contador);
void mostrarInventario(char nombres[][50], float precios[], int contador);
int menuIngresarProductos(char nombres[][50], float precios[], int contador);

