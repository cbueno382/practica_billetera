#include <stdio.h>
#include "practica_billetera.h"

int main() {
    Billetera billetera_usuario;
    int opcion = 0;
    double monto = 0;
    // Iniciar la billetera
    int resultado = iniciar_billetera(&billetera_usuario, 1001, 5);
    if (resultado != EXITO) {
        printf("Error al iniciar la billetera. Codigo de error: %d\n", resultado);
        return 1;
    }

    //Bucle
    do{
        printf("\n=== BILLETERA #%d | Saldo: $%.2f (Movs: %d/%d) ===\n", billetera_usuario.cuenta_id, billetera_usuario.saldo, billetera_usuario.cantidad, billetera_usuario.maximo);
        printf("1. Depositar\n");
        printf("2. Extraer\n");
        printf("3. Aplicar interes (%%)\n");
        printf("0. Salir\n");
        printf("Seleccione una opcion: ");
        scanf("%d", &opcion);

        if (opcion == 1 || opcion == 2 || opcion == 3) {
            printf("Ingrese monto o porcentaje: ");
            scanf("%lf", &monto);
            int resultado_operacion;
            if (opcion == 1) {
                resultado_operacion = billetera_depositar(&billetera_usuario, monto);
            } else if (opcion == 2) {
                resultado_operacion = billetera_extraer(&billetera_usuario, monto);
            } else if (opcion == 3) {
                resultado_operacion = billetera_aplicar_interes(&billetera_usuario, monto);
            }

            if (resultado_operacion != EXITO) {
                printf("Error en la operacion. Codigo de error: %d\n", resultado_operacion);
            }
        } else if (opcion != 0) {
            printf("Opcion invalida.\n");
        }
    } while (opcion != 0);
    
// Liberar memoria antes de salir
    liberar_memoria_billetera(&billetera_usuario);
    return 0;

}
