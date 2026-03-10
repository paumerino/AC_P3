#!/bin/bash

# ===========================
# SCRIPT ROQUER PARALELITZAT
# ===========================

# COMPILAR
cc -O3 suma_paralel.c -lm -o suma_paralel -pthread
if [ $? -ne 0 ]; then
    echo "Error al compilar $CODI_FONT"
    exit 1
fi

ARXIU_SORTIDA="resultats_roquer_paralel.txt"
echo "N		T	INTEGRAL		ELAPSED		CPU" > $ARXIU_SORTIDA

# Valors de N (10G, 20G, 40G, 60G)
N_VALORS=(10000000000 20000000000 40000000000 60000000000)

# Valors de Nthreads
T_VALORS=(2 4 8 16 32 64 128 256)



# BUCLE EXECUCIÓ PER TOTES LES COMBINACIONS N x Nthreads
for N in "${N_VALORS[@]}"; do
    for T in "${T_VALORS[@]}"; do
    	
    	OUTPUT=$(srun -p roquer -c 12 time ./suma_paralel "$N" "$T" 2>&1)
    	
    	echo "Executant: N=$N, Threads=$T ..."
    	
    	
    	# FILTRAR DADES
    	INTEGRAL=$(echo "$OUTPUT" | grep "Integral" | awk '{print $3}')
    	ELAPSED=$(echo "$OUTPUT" | grep "elapsed" | awk -F "elapsed" '{print $1}' | awk '{print $NF}')
    	CPU_PERCENT=$(echo "$OUTPUT" | grep "elapsed" | awk -F "CPU" '{print $1}' | awk '{print $NF}')
    	
    	echo "$N	$T	$INTEGRAL		$ELAPSED		$CPU_PERCENT" >> $ARXIU_SORTIDA
    done
done
    	
