# Resumen de Resultados de Pruebas

## Entorno de Pruebas
- **Sistema**: macOS, procesador Intel/Apple Silicon
- **Compilador**: GCC/G++ con soporte C++11
- **Imagen de prueba**: lena.ppm (512x512, color)
- **Filtro**: Blur (promedio 3x3)

## Comparación de Rendimiento

| Versión | Wall Time (ms) | CPU Time (ms) | Speedup vs Secuencial |
|---------|----------------|---------------|----------------------|
| Secuencial | 6 | 6.05 | 1.0x |
| Pthreads (4 hilos) | 1 | 7.02 | 6.0x |
| OpenMP | 27 | 15.72 | 0.22x |
| MPI (4 procesos) | 7 | 6.54 | 0.86x |

## Comentarios

- La versión Pthreads fue la más rápida en mi máquina, dividiendo la imagen en 4 partes.
- OpenMP salió más lento de lo esperado, parece que en macOS hay mucho overhead.
- MPI tampoco fue tan eficiente, probablemente por el costo de comunicación entre procesos.
- La imagen de 512x512 puede ser pequeña para notar ventajas de paralelismo.

## Recomendaciones

- Para una sola máquina, Pthreads es lo mejor.
- OpenMP es fácil de programar pero no siempre rinde bien en macOS.
- MPI solo vale la pena si se usan varias máquinas.
- Con imágenes más grandes (>1024x1024) el paralelismo debería mejorar.

## Notas

- Los resultados pueden variar según el hardware.
- En mi caso, Pthreads escaló bien.
- El ancho de banda de memoria puede limitar el rendimiento con imágenes grandes.
