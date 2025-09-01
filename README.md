# Sistema de Filtros de Imagen Paralelos

Proyecto para comparar versiones secuencial, Pthreads, OpenMP y MPI en filtros de imágenes PPM/PGM.

## Descripción

Se implementan tres filtros: blur, laplace y sharpen, usando cuatro formas de paralelismo:

- **Secuencial**: versión básica
- **Pthreads**: 4 hilos, cada uno procesa una parte de la imagen
- **OpenMP**: paraleliza bucles sobre filas/píxeles
- **MPI**: reparte filas entre procesos

## Requisitos

- GCC/G++ con C++11
- OpenMP
- Pthreads
- OpenMPI
- Make

## Instalación

```bash
# Ubuntu/Debian
sudo apt-get install -y g++ make libopenmpi-dev openmpi-bin

# macOS
brew install open-mpi
```

## Compilación

```bash
make all
```

## Uso

```bash
./bin/filterer input.ppm output.ppm --f blur
./bin/pth_filterer input.pgm output.pgm --f blur
./bin/omp_filterer input.pgm output.pgm
mpirun -np 4 ./bin/mpi_filterer input.pgm output.pgm
```

## Imágenes de Prueba

Coloca las imágenes en la carpeta `images/`:
- `lena.ppm`
- `fruit.ppm`
- `puj.ppm`
- `damma.pgm`
- `sulfur.pgm`

## Estructura

```
/
├── src/
├── docker/
├── images/
├── results/
├── Makefile
└── README.md
```

## Filtros

- **Blur**: promedio 3x3
- **Laplace**: detección de bordes
- **Sharpen**: realce de detalles

## Notas

- Si OpenMP no compila, revisa el flag `-fopenmp`.
- Si MPI falla, revisa la instalación.
- Si hay problemas de permisos, revisa los archivos.
