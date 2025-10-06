#include <stdio.h>
#include <string.h>

/*Nombres: DENNYS SILVA Y MATEO GAIBOR */

int main() {
    int ID, opcion, cantidadVendida, cantidadStock = 0, productosVendidosTotales = 0, cantidadNueva;
    int entradaValida = 0, entradaValida2 = 0, entradaValida3 = 0;
    char nombreProducto[50];
    float precioUnitario, descuento = 0.0, precioFinalUnitario, ventaActual = 0.0, gananciasTotales = 0.0;


    do {
        printf("Ingrese el ID del producto (solo numeros):\n");
        if (scanf("%d", &ID) == 1) {
            entradaValida = 1;
        }else {
            printf("Entrada invalida. Vuelva a intentarlo.\n");
            while (getchar() != '\n');
        }
    } while (entradaValida == 0);

    printf("Registre el producto que vendera\n");
    printf("Nombre del producto: ");
    while (getchar() != '\n'); 
    fgets(nombreProducto, sizeof(nombreProducto), stdin);
    nombreProducto[strcspn(nombreProducto, "\n")] = '\0';

   do {
    printf("Ingrese la cantidad en stock del producto (no puede ser negativa):\n");
    
    if (scanf("%d", &cantidadStock) == 1) {
        if (cantidadStock >= 0) {
            entradaValida2 = 1;
        } else {
            printf("La cantidad no puede ser negativa. Vuelva a intentarlo.\n");
        }
    } else {
        printf("Ingresa solo numeros. Vuelva a intentarlo.\n");
        while (getchar() != '\n');
    }
   } while (entradaValida2 == 0);

    do {
    printf("Ingrese el precio unitario (no puede ser negativo):\n");
    
    if (scanf("%f", &precioUnitario) == 1) {
        
        if (precioUnitario >= 0.0) {
            entradaValida3 = 1;
        } else {
            printf("Error: El precio no puede ser negativo. Vuelva a intentarlo.\n");
        }
        
    } else {
        printf("Error: Entrada invalida (solo numeros). Vuelva a intentarlo.\n");
        while (getchar() != '\n');
    }
    } while (entradaValida3 == 0);


    do {
        printf("\n============================================\n");
        printf("MENU DE OPCIONES\n");
        printf("1. Vender producto\n");
        printf("2. Reabastecer el producto\n");
        printf("3. Acerca del producto\n");
        printf("4. Ganancias del dia\n");
        printf("5. SALIR\n");
        printf("Seleccione una opcion (1-5): ");

        if (scanf("%d", &opcion) != 1) {
            printf("Entrada invalida. Ingrese solo un numero.\n");
            while (getchar() != '\n');
            opcion = 0;
        }

        switch (opcion) {
            case 1:
                printf("\n--- VENDER PRODUCTO ---\n");
                printf("Ingrese la cantidad a vender:\n");

                if (scanf("%d", &cantidadVendida) != 1) {
                    printf("Error: debe ingresar un número válido.\n");
                    while (getchar() != '\n');
                    break;
                }

                if (cantidadVendida <= 0) {
                    printf("Ingrese una cantidad mayor a 0.\n");
                    break;
                }

                if (cantidadVendida > cantidadStock) {
                    printf("No dispone de la cantidad necesaria.\n");
                    printf("Stock disponible: %d\n", cantidadStock);
                    break;
                }

                printf("Ingrese un valor de descuento (0 a 100):\n");
                if (scanf("%f", &descuento) != 1) {
                    printf("Error: descuento invalido. Se aplicara 0%%.\n");
                    descuento = 0.0;
                    while (getchar() != '\n');
                }

                if (descuento < 0 || descuento > 100) {
                    printf("Descuento fuera de rango. Se aplicara 0%%.\n");
                    descuento = 0.0;
                }

                precioFinalUnitario = precioUnitario * (1.0 - (descuento / 100.0));
                ventaActual = precioFinalUnitario * cantidadVendida;
                cantidadStock -= cantidadVendida;
                productosVendidosTotales += cantidadVendida;
                gananciasTotales += ventaActual;

                printf("\nVenta realizada con exito.\n");
                printf("Precio final unitario: $%.2f\n", precioFinalUnitario);
                printf("Total a cobrar: $%.2f\n", ventaActual);
                printf("Stock restante: %d\n", cantidadStock);
                break;

            case 2:
                printf("\n--- REABASTECER PRODUCTO ---\n");
                printf("Ingrese la cantidad de producto a agregar:\n");

                if (scanf("%d", &cantidadNueva) != 1) {
                    printf("Error: debe ingresar un número válido.\n");
                    while (getchar() != '\n');
                    break;
                }

                if (cantidadNueva <= 0) {
                    printf("Ingrese una cantidad positiva para reabastecer.\n");
                } else {
                    cantidadStock += cantidadNueva;
                    printf("Stock actualizado. Cantidad disponible: %d\n", cantidadStock);
                }
                break;

            case 3:
                printf("\n--- INFORMACION DEL PRODUCTO ---\n");
                printf("Nombre: %s\n", nombreProducto);
                printf("ID: %d\n", ID);
                printf("Precio unitario: $%.2f\n", precioUnitario);
                printf("Stock disponible: %d\n", cantidadStock);
                break;

            case 4:
                printf("\n--- GANANCIAS ACUMULADAS ---\n");
                printf("Ganancias totales: $%.2f\n", gananciasTotales);
                printf("Productos vendidos: %d\n", productosVendidosTotales);
                break;

            case 5:
                printf("\nHASTA MAÑANA, GRACIAS\n");
                break;

            default:
                printf("\nOpcion invalida. Intente nuevamente.\n");
                break;
        }

    } while (opcion != 5);

    return 0;
}
