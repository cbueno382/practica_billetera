#include "practica_billetera.h"
#include <stdlib.h>

//Desarrollo de las funciones de la billetera
//Ciclo de vida de la billetera
int iniciar_billetera(Billetera* billetera, int cuenta_id, int maximo) {
    if (billetera == NULL) {  //|| billetera->movimientos == NULL no va acá porque no se ha inicializado la billetera pidiendo memoria aún
        return PUNTERO_NULO;
    }
    billetera->cuenta_id = cuenta_id;
    billetera->saldo = 0.0;
    billetera->cantidad = 0;
    billetera->maximo = maximo;
    billetera->movimientos = (double*)malloc(maximo * sizeof(double));
    if (billetera->movimientos == NULL) {
        return ERROR_MEMORIA;
    }
    return EXITO;
}

//Liberar memoria de la billetera
void liberar_memoria_billetera(Billetera* billetera) {
    if (billetera != NULL && billetera->movimientos != NULL) {
        free(billetera->movimientos);
        billetera->movimientos = NULL;
    }
}

//Operaciones de la billetera
int billetera_depositar(Billetera* billetera, double monto) {
    if (billetera == NULL || billetera->movimientos == NULL) {
        return PUNTERO_NULO;
    }
    if (billetera->cantidad >= billetera->maximo) {
        return ERROR_HISTORIAL_LLENO;
    }
    billetera->saldo += monto;
    billetera->movimientos[billetera->cantidad] = monto;
    billetera->cantidad++;
    return EXITO;
}

int billetera_extraer(Billetera* billetera, double monto) {
    if (billetera == NULL || billetera->movimientos == NULL) {
        return PUNTERO_NULO;
    }
    if (billetera->cantidad >= billetera->maximo) {
        return ERROR_HISTORIAL_LLENO;
    }

    billetera->saldo -= monto;
    billetera->movimientos[billetera->cantidad] = -monto;
    billetera->cantidad++;
    return EXITO;
}

int billetera_aplicar_interes(Billetera* billetera, double porcentaje) {
    if (billetera == NULL || billetera->movimientos == NULL) {
        return PUNTERO_NULO;
    }
    if (billetera->cantidad >= billetera->maximo) {
        return ERROR_HISTORIAL_LLENO;
    }
    double interes = billetera->saldo * porcentaje / 100.0;
    billetera->saldo += interes;
    billetera->movimientos[billetera->cantidad] = interes;
    billetera->cantidad++;
    return EXITO;
}
