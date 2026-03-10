// Integració numèrica càlcul de PI
#define _GNU_SOURCE
#include <stdlib.h>
#include <stdio.h>
#include <inttypes.h>
#include <time.h>
#include <math.h>
#include <assert.h>
#include <pthread.h>

#define NPUNTS (60000000000LL)
#define A (0.0)
#define B (1.0)

// Estructura per passar dades als threads
typedef struct {
	uint64_t start_i;	// índex inicial (inclusiu) per al bucle
	uint64_t end_i;		// índex final (exclusiu) per al bucle
	double suma_parcial;	// suma parcial calculada pel thread
	double h;		// amplada de l'interval (constant)
	double a;		// límit inferior (constant)
} thread_data_t;

static inline double f(double x){ return 4.0/(1.0 + x*x); }

void* thread_calcul_suma(void* arg) {
    // Converteix l'argument genèric a l'estructura de dades
    thread_data_t *data = (thread_data_t *) arg;
	
    // Inicialitza la suma parcial
    data->suma_parcial = 0.0;
	
    // Bucle de la suma interior: calcula la porció assignada
    // El bucle va des de start_i fins a end_i - 1
    for (uint64_t i = data->start_i; i < data->end_i; i++) {
	double x = data->a + data->h * (double)i;
	data->suma_parcial += f(x);
    }
    pthread_exit(NULL);
}

int main(int na, char* arg[]){
	
	//assert(na == 2);
	assert(na == 3);	
    uint64_t N = atoll(arg[1]);
    uint64_t Nthreads = atoll(arg[2]);
	assert(N <= NPUNTS);
	assert(Nthreads >= 1);	
    double a = A;
    double b = B;

    printf("N=%lld  [%.6f, %.6f]\n", N, a, b);

    const double h = (b - a) / (double)N;


    // Preparació paralelització
    // Càlcul de la porció d'iteracions per a cada thread (N/Nthreads)
    uint64_t N_chunk = N/Nthreads;
    double suma_total = 0.0;
    
    pthread_t threads[Nthreads];	// Array per IDs dels threads
    thread_data_t thread_args[Nthreads];	// Array per dades dels threads
    uint64_t i;
    
    // Creació de Threads
    for (i = 0; i < Nthreads; i++) {
    	// Càlcul de la porció
    	thread_args[i].start_i = i * N_chunk + 1;
    	thread_args[i].end_i = (i + 1) * N_chunk + 1;
    	
    	// Ajust del darrer thread per cobrir totes les iteracions (si N no és divisible)
    	if (i == Nthreads - 1) {
    		thread_args[i].end_i = N;	// l'últim thread va fins a N (límit exclusiu)
    	}
    	
    	// Passar les constants al thread
    	thread_args[i].h = h;
    	thread_args[i].a = a;
    	
    	// Crear el thread i començar l'execució
    	if (pthread_create(&threads[i], NULL, thread_calcul_suma, (void *)&thread_args[i]) != 0) {
    		perror("Error creant el thread");
    		return 1;
    	}
    }
    
    // Espera threads i suma de resultats
    for (i = 0; i < Nthreads; i++) {
    	pthread_join(threads[i], NULL);		// espera que el thread 'i' finalitzi
    	suma_total += thread_args[i].suma_parcial;	// acumula el resultat parcial
    }

    
    double integral = h * (0.5*f(a) + suma_total + 0.5*f(b));

    printf("Integral ~ %.12f  error = %.3e\n", integral, fabs(integral - M_PI));
    
    return 0;
}

