#ifndef BILLETERA_H
#define BILLETERA_H

#define EXITO 0
#define PUNTERO_NULO -1
#define ERROR_MEMORIA -2
#define ERROR_HISTORIAL_LLENO -3

typedef struct {
	int cuenta_id;
	double saldo;
	double* movimientos;
	int cantidad;
	int maximo;
} Billetera;

// Prototipos de funciones
//Ciclo de vida de la billetera
int iniciar_billetera(Billetera* billetera, int cuenta_id, int maximo);
void liberar_memoria_billetera(Billetera* billetera);

//Operaciones de la billetera
int billetera_depositar(Billetera* billetera, double monto);
int billetera_extraer(Billetera* billetera, double monto);
int billetera_aplicar_interes(Billetera* billetera, double porcentaje);


#endif // BILLETERA_H