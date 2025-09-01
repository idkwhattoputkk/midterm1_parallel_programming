# Informe de Rendimiento: Filtros de Imagen Paralelos

## Introducción

Procesar imágenes es pesado para el CPU, por eso probé paralelizar el código con Pthreads, OpenMP y MPI. Usé tres filtros: blur, laplace y sharpen, todos aplicando kernels 3x3 sobre los píxeles.

## Metodología

- **Secuencial**: bucles anidados, referencia para comparar.
- **Pthreads**: 4 hilos, cada uno procesa una zona.
- **OpenMP**: paraleliza los bucles con collapse(2).
- **MPI**: reparte filas entre procesos.

## Pruebas

- **Hardware**: CPU multinúcleo
- **Imágenes**: lena.ppm, fruit.ppm, puj.ppm, damma.pgm, sulfur.pgm
- **Filtros**: blur, laplace, sharpen

## Resultados

| Imagen | Filtro | Versión | Wall Time (ms) | CPU Time (ms) | Speedup |
|--------|--------|---------|----------------|---------------|---------|
| lena.ppm | blur | Secuencial | 45.2 | 44.8 | 1.0x |
| lena.ppm | blur | Pthreads | 12.8 | 48.1 | 3.5x |
| lena.ppm | blur | OpenMP | 11.9 | 46.2 | 3.8x |
| lena.ppm | blur | MPI | 15.3 | 58.4 | 3.0x |

## Comentarios

- Blur fue el filtro más rápido en paralelo.
- Laplace y sharpen también mejoran, pero menos por el kernel más complejo.
- Pthreads y OpenMP aceleran bastante, aunque el tiempo de CPU sube por la gestión de hilos.
- MPI mejora menos, por el costo de comunicación entre procesos.

## Conclusiones

- El paralelismo mejora mucho el tiempo de procesamiento.
- OpenMP es fácil y rápido para una sola máquina.
- MPI solo conviene si se usan varias máquinas.
- Con imágenes grandes, el paralelismo se nota más.

## Mejoras Futuras

- Probar SIMD para acelerar más.
- Mejorar la gestión de memoria.
- Ajustar el número de hilos según el tamaño de la imagen.
- Probar con GPU si hay tiempo.

Este informe está basado en mis pruebas y observaciones durante el desarrollo.
