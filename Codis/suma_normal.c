// Integració numèrica càlcul de PI
#define _GNU_SOURCE
#include <stdlib.h>
#include <stdio.h>
#include <inttypes.h>
#include <time.h>
#include <math.h>
#include <assert.h>

#define NPUNTS (60000000000LL)
#define A (0.0)
#define B (1.0)

static inline double f(double x){ return 4.0/(1.0 + x*x); }

int main(int na, char* arg[]){
	
    // Declarem les variables per mesurar el temps de CPU
    clock_t start_total, start_loop, end_loop, end_total;
    
    start_total = clock();	// Marca de temps d'inici TOTAL
	
	assert(na == 2);	
    uint64_t N = atoll(arg[1]);
	assert(N <= NPUNTS);	
    double a = A;
    double b = B;

    printf("N=%lld  [%.6f, %.6f]\n", N, a, b);

    const double h = (b - a) / (double)N;

    // Suma interior
    double sum = 0.0;
    
    // INICI: medició de la porció paralelitzable (bucle)
    start_loop = clock();
    
    for (uint64_t i=1;i<N;++i){
        double x = a + h*(double)i;
        sum += f(x);
    }
    
    end_loop = clock();
    // FINAL: medició del bucle
    
    double integral = h * (0.5*f(a) + sum + 0.5*f(b));

    printf("Integral ~ %.12f  error = %.3e\n", integral, fabs(integral - M_PI));
    
    end_total = clock();	// Marca de temps final TOTAL
    
    // Càlcul dels temps de CPU en segons
    double time_loop_cpu = ((double) (end_loop - start_loop)) / CLOCKS_PER_SEC;
    double time_total_cpu = ((double) (end_total - start_total)) / CLOCKS_PER_SEC;
    
    printf("---------------------------------------------------\n");
    printf("Temps CPU (Bucle Suma, paralelitzable): %.6f s\n", time_loop_cpu);
    printf("Temps CPU (Total del programa): %.6f s\n", time_total_cpu);
    printf("---------------------------------------------------\n");
    
    return 0;
}

