#include "ImageProcessor.h"
#include <omp.h>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <chrono>

int main(int argc, char* argv[]) {
    if (argc != 3) {
        printf("Usage: %s input.pgm output.pgm\n", argv[0]);
        printf("Filters: blur, laplace, sharpen (hardcoded to blur for demo)\n");
        return 1;
    }
    
    const char* input_file = argv[1];
    const char* output_file = argv[2];
    const char* filter_type = "blur"; // Hardcoded for demo
    
    ImageProcessor processor;
    
    if (!processor.read_image(input_file)) {
        printf("Failed to read input image\n");
        return 1;
    }
    
    printf("Applying %s filter with OpenMP to %dx%d image...\n", filter_type, 
           processor.get_width(), processor.get_height());
    
    int width = processor.get_width();
    int height = processor.get_height();
    bool is_color = processor.get_is_color();
    
    char* temp_data = (char*)malloc(is_color ? width * height * 3 : width * height);
    memcpy(temp_data, processor.get_img_data(), 
           is_color ? width * height * 3 : width * height);
    
    auto start = std::chrono::high_resolution_clock::now();
    auto start_cpu = std::clock();
    
    if (strcmp(filter_type, "blur") == 0) {
        #pragma omp parallel for collapse(2)
        for (int y = 0; y < height; y++) {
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
                    processor.get_img_data()[idx * 3] = (char)(r / count);
                    processor.get_img_data()[idx * 3 + 1] = (char)(g / count);
                    processor.get_img_data()[idx * 3 + 2] = (char)(b / count);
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
                    processor.get_img_data()[y * width + x] = (char)(sum / count);
                }
            }
        }
    } else if (strcmp(filter_type, "laplace") == 0) {
        int kernel[3][3] = {{0, -1, 0}, {-1, 4, -1}, {0, -1, 0}};
        #pragma omp parallel for collapse(2)
        for (int y = 0; y < height; y++) {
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
                    processor.get_img_data()[idx * 3] = (char)r;
                    processor.get_img_data()[idx * 3 + 1] = (char)g;
                    processor.get_img_data()[idx * 3 + 2] = (char)b;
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
                    processor.get_img_data()[y * width + x] = (char)sum;
                }
            }
        }
    } else if (strcmp(filter_type, "sharpen") == 0) {
        int kernel[3][3] = {{0, -1, 0}, {-1, 5, -1}, {0, -1, 0}};
        #pragma omp parallel for collapse(2)
        for (int y = 0; y < height; y++) {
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
                    processor.get_img_data()[idx * 3] = (char)r;
                    processor.get_img_data()[idx * 3 + 1] = (char)g;
                    processor.get_img_data()[idx * 3 + 2] = (char)b;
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
                    processor.get_img_data()[y * width + x] = (char)sum;
                }
            }
        }
    }
    
    auto end = std::chrono::high_resolution_clock::now();
    auto end_cpu = std::clock();
    
    auto wall_duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);
    double cpu_duration = ((double)(end_cpu - start_cpu)) / CLOCKS_PER_SEC * 1000.0;
    
    printf("Filter applied in %lld ms (wall), %.2f ms (CPU) using OpenMP\n", 
           wall_duration.count(), cpu_duration);
    
    free(temp_data);
    
    if (!processor.write_image(output_file)) {
        printf("Failed to write output image\n");
        return 1;
    }
    
    return 0;
}
