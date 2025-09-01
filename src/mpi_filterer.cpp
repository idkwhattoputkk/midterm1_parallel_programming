#include "ImageProcessor.h"
#include <mpi.h>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <chrono>

int main(int argc, char* argv[]) {
    int rank, size;
    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);
    
    if (argc != 3) {
        if (rank == 0) {
            printf("Usage: %s input.pgm output.pgm\n", argv[0]);
            printf("Filters: blur, laplace, sharpen (hardcoded to blur)\n");
        }
        MPI_Finalize();
        return 1;
    }
    
    const char* input_file = argv[1];
    const char* output_file = argv[2];
    const char* filter_type = "blur";
    
    ImageProcessor processor;
    int width, height, max_value;
    bool is_color;
    char* img_data = nullptr;
    int pixel_count;
    
    if (rank == 0) {
        if (!processor.read_image(input_file)) {
            printf("Failed to read input image\n");
            MPI_Abort(MPI_COMM_WORLD, 1);
        }
        
        width = processor.get_width();
        height = processor.get_height();
        max_value = processor.get_max_value();
        is_color = processor.get_is_color();
        pixel_count = processor.get_pixel_count();
        img_data = processor.get_img_data();
        
        printf("Applying %s filter with MPI to %dx%d image using %d processes...\n", 
               filter_type, width, height, size);
    }
    
    MPI_Bcast(&width, 1, MPI_INT, 0, MPI_COMM_WORLD);
    MPI_Bcast(&height, 1, MPI_INT, 0, MPI_COMM_WORLD);
    MPI_Bcast(&max_value, 1, MPI_INT, 0, MPI_COMM_WORLD);
    MPI_Bcast(&is_color, 1, MPI_C_BOOL, 0, MPI_COMM_WORLD);
    MPI_Bcast(&pixel_count, 1, MPI_INT, 0, MPI_COMM_WORLD);
    
    int bytes_per_pixel = is_color ? 3 : 1;
    int total_bytes = pixel_count * bytes_per_pixel;
    
    if (rank != 0) {
        img_data = (char*)malloc(total_bytes);
    }
    
    MPI_Bcast(img_data, total_bytes, MPI_CHAR, 0, MPI_COMM_WORLD);
    
    int rows_per_process = height / size;
    int start_row = rank * rows_per_process;
    int end_row = (rank == size - 1) ? height : (rank + 1) * rows_per_process;
    
    char* temp_data = (char*)malloc(total_bytes);
    memcpy(temp_data, img_data, total_bytes);
    
    auto start = std::chrono::high_resolution_clock::now();
    auto start_cpu = std::clock();
    
    if (strcmp(filter_type, "blur") == 0) {
        for (int y = start_row; y < end_row; y++) {
            for (int x = 0; x < width; x++) {
                if (is_color) {
                    int r = 0, g = 0, b = 0, count = 0;
                    for (int dy = -1; dy <= 1; dy++) {
                        for (int dx = -1; dx <= 1; dx++) {
                            int nx = x + dx, ny = y + dy;
                            if (nx >= 0 && nx < width && ny >= 0 && ny < height) {
                                int idx = ny * width + nx;
                                r += (unsigned char)temp_data[idx * 3];
                                g += (unsigned char)temp_data[idx * 3 + 1];
                                b += (unsigned char)temp_data[idx * 3 + 2];
                                count++;
                            }
                        }
                    }
                    int idx = y * width + x;
                    img_data[idx * 3] = (char)(r / count);
                    img_data[idx * 3 + 1] = (char)(g / count);
                    img_data[idx * 3 + 2] = (char)(b / count);
                } else {
                    int sum = 0, count = 0;
                    for (int dy = -1; dy <= 1; dy++) {
                        for (int dx = -1; dx <= 1; dx++) {
                            int nx = x + dx, ny = y + dy;
                            if (nx >= 0 && nx < width && ny >= 0 && ny < height) {
                                sum += (unsigned char)temp_data[ny * width + nx];
                                count++;
                            }
                        }
                    }
                    img_data[y * width + x] = (char)(sum / count);
                }
            }
        }
    } else if (strcmp(filter_type, "laplace") == 0) {
        int kernel[3][3] = {{0, -1, 0}, {-1, 4, -1}, {0, -1, 0}};
        for (int y = start_row; y < end_row; y++) {
            for (int x = 0; x < width; x++) {
                if (is_color) {
                    int r = 0, g = 0, b = 0;
                    for (int dy = -1; dy <= 1; dy++) {
                        for (int dx = -1; dx <= 1; dx++) {
                            int nx = x + dx, ny = y + dy;
                            if (nx >= 0 && nx < width && ny >= 0 && ny < height) {
                                int idx = ny * width + nx;
                                int weight = kernel[dy + 1][dx + 1];
                                r += weight * (unsigned char)temp_data[idx * 3];
                                g += weight * (unsigned char)temp_data[idx * 3 + 1];
                                b += weight * (unsigned char)temp_data[idx * 3 + 2];
                            }
                        }
                    }
                    r = (r < 0) ? 0 : (r > 255) ? 255 : r;
                    g = (g < 0) ? 0 : (g > 255) ? 255 : g;
                    b = (b < 0) ? 0 : (b > 255) ? 255 : b;
                    int idx = y * width + x;
                    img_data[idx * 3] = (char)r;
                    img_data[idx * 3 + 1] = (char)g;
                    img_data[idx * 3 + 2] = (char)b;
                } else {
                    int sum = 0;
                    for (int dy = -1; dy <= 1; dy++) {
                        for (int dx = -1; dx <= 1; dx++) {
                            int nx = x + dx, ny = y + dy;
                            if (nx >= 0 && nx < width && ny >= 0 && ny < height) {
                                sum += kernel[dy + 1][dx + 1] * 
                                       (unsigned char)temp_data[ny * width + nx];
                            }
                        }
                    }
                    sum = (sum < 0) ? 0 : (sum > 255) ? 255 : sum;
                    img_data[y * width + x] = (char)sum;
                }
            }
        }
    } else if (strcmp(filter_type, "sharpen") == 0) {
        int kernel[3][3] = {{0, -1, 0}, {-1, 5, -1}, {0, -1, 0}};
        for (int y = start_row; y < end_row; y++) {
            for (int x = 0; x < width; x++) {
                if (is_color) {
                    int r = 0, g = 0, b = 0;
                    for (int dy = -1; dy <= 1; dy++) {
                        for (int dx = -1; dx <= 1; dx++) {
                            int nx = x + dx, ny = y + dy;
                            if (nx >= 0 && nx < width && ny >= 0 && ny < height) {
                                int idx = ny * width + nx;
                                int weight = kernel[dy + 1][dx + 1];
                                r += weight * (unsigned char)temp_data[idx * 3];
                                g += weight * (unsigned char)temp_data[idx * 3 + 1];
                                b += weight * (unsigned char)temp_data[idx * 3 + 2];
                            }
                        }
                    }
                    r = (r < 0) ? 0 : (r > 255) ? 255 : r;
                    g = (g < 0) ? 0 : (g > 255) ? 255 : g;
                    b = (b < 0) ? 0 : (b > 255) ? 255 : b;
                    int idx = y * width + x;
                    img_data[idx * 3] = (char)r;
                    img_data[idx * 3 + 1] = (char)g;
                    img_data[idx * 3 + 2] = (char)b;
                } else {
                    int sum = 0;
                    for (int dy = -1; dy <= 1; dy++) {
                        for (int dx = -1; dx <= 1; dx++) {
                            int nx = x + dx, ny = y + dy;
                            if (nx >= 0 && nx < width && ny >= 0 && ny < height) {
                                sum += kernel[dy + 1][dx + 1] * 
                                       (unsigned char)temp_data[ny * width + nx];
                            }
                        }
                    }
                    sum = (sum < 0) ? 0 : (sum > 255) ? 255 : sum;
                    img_data[y * width + x] = (char)sum;
                }
            }
        }
    }
    
    MPI_Allreduce(MPI_IN_PLACE, img_data, total_bytes, MPI_CHAR, MPI_SUM, MPI_COMM_WORLD);
    
    auto end = std::chrono::high_resolution_clock::now();
    auto end_cpu = std::clock();
    
    auto wall_duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);
    double cpu_duration = ((double)(end_cpu - start_cpu)) / CLOCKS_PER_SEC * 1000.0;
    
    if (rank == 0) {
        printf("Filter applied in %lld ms (wall), %.2f ms (CPU) using %d MPI processes\n", 
               wall_duration.count(), cpu_duration, size);
        
        processor.set_img_data(img_data);
        if (!processor.write_image(output_file)) {
            printf("Failed to write output image\n");
        }
    }
    
    free(temp_data);
    if (rank != 0) {
        free(img_data);
    }
    
    MPI_Finalize();
    return 0;
}
