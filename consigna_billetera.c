#include <stdio.h>
#include <stdlib.h>

// Estructura declarada directamente en el archivo principal
struct Billetera {
	int cuenta_id;
	double saldo;
	double* movimientos;
	int cant;
	int max;
};

void GestionarBilletera(struct Billetera* b, int op, double val1, double val2) {
	if (op == 1) { 
		b->cuenta_id = (int)val1;
		b->saldo = 0.0;
		b->cant = 0;
		b->max = (int)val2;
		b->movimientos = (double*)malloc(b->max * sizeof(double));
		if (b->movimientos == NULL) {
			printf("Error fatal de memoria!\n");
			exit(1);
		}
		printf("Billetera %d iniciada.\n", b->cuenta_id);
	}
	else if (op == 2) { // Depositar
		if (b->cant < b->max) {
			b->saldo += val1;
			b->movimientos[b->cant] = val1;
			b->cant++;
			printf("Deposito exitoso. Saldo: %.2f\n", b->saldo);
		} else {
			printf("Error: Historial de movimientos lleno!\n");
		}
	}
	else if (op == 3) { // Extraer
		if (b->cant < b->max) {
			b->saldo -= val1;
			b->movimientos[b->cant] = -val1;
			b->cant++;
			printf("Extraccion exitosa. Saldo: %.2f\n", b->saldo);
		} else {
			printf("Error: Historial de movimientos lleno!\n");
		}
	}
	else if (op == 4) { // Aplicar interes porcentual sobre el saldo
		if (b->cant < b->max) {
			double ganancia = b->saldo * (val1 / 100.0);
			b->saldo += ganancia;
			b->movimientos[b->cant] = ganancia;
			b->cant++;
			printf("Interes acreditado: %.2f. Saldo: %.2f\n", ganancia, b->saldo);
		} else {
			printf("Error: Historial de movimientos lleno!\n");
		}
	}
}

int main() {
	struct Billetera b1;
	int opcion = 0;
	double monto = 0;
	
	GestionarBilletera(&b1, 1, 1001, 5);
	
	do {
		printf("\n=== BILLETERA #%d | Saldo: $%.2f (Movs: %d/%d) ===\n", b1.cuenta_id, b1.saldo, b1.cant, b1.max);
		printf("1. Depositar\n");
		printf("2. Extraer\n");
		printf("3. Aplicar interes (%%)\n");
		printf("0. Salir\n");
		printf("Elija una opcion: ");
		scanf("%d", &opcion);
		
		if (opcion >= 1 && opcion <= 3) {
			printf("Ingrese monto o porcentaje: ");
			scanf("%lf", &monto);
			
			GestionarBilletera(&b1, opcion + 1, monto, 0);
		} else if (opcion != 0) {
			printf("Opcion invalida.\n");
		}
		
	} while (opcion != 0);
	
	return 0;
}
