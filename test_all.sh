#!/bin/bash

echo "Pruebas del sistema de filtros paralelos"
echo "----------------------------------------"

# Prueba secuencial
echo "Secuencial..."
./bin/filterer images/lena.ppm output_seq.ppm --f blur
if [ $? -eq 0 ]; then
    echo "Secuencial OK"
else
    echo "Secuencial falló"
fi

# Prueba pthreads
echo "Pthreads..."
./bin/pth_filterer images/lena.ppm output_pth.ppm --f blur
if [ $? -eq 0 ]; then
    echo "Pthreads OK"
else
    echo "Pthreads falló"
fi

# Prueba OpenMP
echo "OpenMP..."
./bin/omp_filterer images/lena.ppm output_omp.ppm
if [ $? -eq 0 ]; then
    echo "OpenMP OK"
else
    echo "OpenMP falló"
fi

# Prueba MPI (1 proceso)
echo "MPI..."
mpirun -np 1 ./bin/mpi_filterer images/lena.ppm output_mpi.ppm
if [ $? -eq 0 ]; then
    echo "MPI OK (1 proceso)"
else
    echo "MPI falló"
fi

echo ""
echo "Archivos generados:"
ls -la output_*.pp*

# Limpieza manual (comenta si quieres revisar los archivos)
# rm -f output_*.pp*

echo "Listo. Si algo falla, revisa los binarios o permisos."