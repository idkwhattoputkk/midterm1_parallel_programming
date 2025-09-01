#include "ImageProcessor.h"
#include <pthread.h>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <chrono>

struct ThreadData {
    ImageProcessor* processor;
    int thread_id;
    int start_x, start_y, end_x, end_y;
    const char* filter_type;
    char* temp_data;
};

void* process_region(void* arg) {
    ThreadData* data = (ThreadData*)arg;
    ImageProcessor* proc = data->processor;
    int width = proc->get_width();
    int height = proc->get_height();
    bool is_color = proc->get_is_color();
    
    if (strcmp(data->filter_type, "blur") == 0) {
        for (int y = data->start_y; y < data->end_y; y++) {
            for (int x = data->start_x; x < data->end_x; x++) {
                if (is_color) {
                    int r = 0, g = 0, b = 0, count = 0;
                    for (int dy = -1; dy <= 1; dy++) {
                        for (int dx = -1; dx <= 1; dx++) {
                            int nx = x + dx, ny = y + dy;
                            if (nx >= 0 && nx < width && ny >= 0 && ny < height) {
                                int idx = ny * width + nx;
                                r += (unsigned char)data->temp_data[idx * 3];
                                g += (unsigned char)data->temp_data[idx * 3 + 1];
                                b += (unsigned char)data->temp_data[idx * 3 + 2];
                                count++;
                            }
                        }
                    }
                    int idx = y * width + x;
                    proc->get_img_data()[idx * 3] = (char)(r / count);
                    proc->get_img_data()[idx * 3 + 1] = (char)(g / count);
                    proc->get_img_data()[idx * 3 + 2] = (char)(b / count);
                } else {
                    int sum = 0, count = 0;
                    for (int dy = -1; dy <= 1; dy++) {
                        for (int dx = -1; dx <= 1; dx++) {
                            int nx = x + dx, ny = y + dy;
                            if (nx >= 0 && nx < width && ny >= 0 && ny < height) {
                                sum += (unsigned char)data->temp_data[ny * width + nx];
                                count++;
                            }
                        }
                    }
                    proc->get_img_data()[y * width + x] = (char)(sum / count);
                }
            }
        }
    } else if (strcmp(data->filter_type, "laplace") == 0) {
        int kernel[3][3] = {{0, -1, 0}, {-1, 4, -1}, {0, -1, 0}};
        for (int y = data->start_y; y < data->end_y; y++) {
            for (int x = data->start_x; x < data->end_x; x++) {
                if (is_color) {
                    int r = 0, g = 0, b = 0;
                    for (int dy = -1; dy <= 1; dy++) {
                        for (int dx = -1; dx <= 1; dx++) {
                            int nx = x + dx, ny = y + dy;
                            if (nx >= 0 && nx < width && ny >= 0 && ny < height) {
                                int idx = ny * width + nx;
                                int weight = kernel[dy + 1][dx + 1];
                                r += weight * (unsigned char)data->temp_data[idx * 3];
                                g += weight * (unsigned char)data->temp_data[idx * 3 + 1];
                                b += weight * (unsigned char)data->temp_data[idx * 3 + 2];
                            }
                        }
                    }
                    r = (r < 0) ? 0 : (r > 255) ? 255 : r;
                    g = (g < 0) ? 0 : (g > 255) ? 255 : g;
                    b = (b < 0) ? 0 : (b > 255) ? 255 : b;
                    int idx = y * width + x;
                    proc->get_img_data()[idx * 3] = (char)r;
                    proc->get_img_data()[idx * 3 + 1] = (char)g;
                    proc->get_img_data()[idx * 3 + 2] = (char)b;
                } else {
                    int sum = 0;
                    for (int dy = -1; dy <= 1; dy++) {
                        for (int dx = -1; dx <= 1; dx++) {
                            int nx = x + dx, ny = y + dy;
                            if (nx >= 0 && nx < width && ny >= 0 && ny < height) {
                                sum += kernel[dy + 1][dx + 1] * 
                                       (unsigned char)data->temp_data[ny * width + nx];
                            }
                        }
                    }
                    sum = (sum < 0) ? 0 : (sum > 255) ? 255 : sum;
                    proc->get_img_data()[y * width + x] = (char)sum;
                }
            }
        }
    } else if (strcmp(data->filter_type, "sharpen") == 0) {
        int kernel[3][3] = {{0, -1, 0}, {-1, 5, -1}, {0, -1, 0}};
        for (int y = data->start_y; y < data->end_y; y++) {
            for (int x = data->start_x; x < data->end_x; x++) {
                if (is_color) {
                    int r = 0, g = 0, b = 0;
                    for (int dy = -1; dy <= 1; dy++) {
                        for (int dx = -1; dx <= 1; dx++) {
                            int nx = x + dx, ny = y + dy;
                            if (nx >= 0 && nx < width && ny >= 0 && ny < height) {
                                int idx = ny * width + nx;
                                int weight = kernel[dy + 1][dx + 1];
                                r += weight * (unsigned char)data->temp_data[idx * 3];
                                g += weight * (unsigned char)data->temp_data[idx * 3 + 1];
                                b += weight * (unsigned char)data->temp_data[idx * 3 + 2];
                            }
                        }
                    }
                    r = (r < 0) ? 0 : (r > 255) ? 255 : r;
                    g = (g < 0) ? 0 : (g > 255) ? 255 : g;
                    b = (b < 0) ? 0 : (b > 255) ? 255 : b;
                    int idx = y * width + x;
                    proc->get_img_data()[idx * 3] = (char)r;
                    proc->get_img_data()[idx * 3 + 1] = (char)g;
                    proc->get_img_data()[idx * 3 + 2] = (char)b;
                } else {
                    int sum = 0;
                    for (int dy = -1; dy <= 1; dy++) {
                        for (int dx = -1; dx <= 1; dx++) {
                            int nx = x + dx, ny = y + dy;
                            if (nx >= 0 && nx < width && ny >= 0 && ny < height) {
                                sum += kernel[dy + 1][dx + 1] * 
                                       (unsigned char)data->temp_data[ny * width + nx];
                            }
                        }
                    }
                    sum = (sum < 0) ? 0 : (sum > 255) ? 255 : sum;
                    proc->get_img_data()[y * width + x] = (char)sum;
                }
            }
        }
    }
    
    return nullptr;
}

int main(int argc, char* argv[]) {
    if (argc != 5) {
        printf("Usage: %s input.pgm output.pgm --f filter_type\n", argv[0]);
        printf("Filters: blur, laplace, sharpen\n");
        return 1;
    }
    
    const char* input_file = argv[1];
    const char* output_file = argv[2];
    const char* filter_type = argv[4];
    
    ImageProcessor processor;
    
    if (!processor.read_image(input_file)) {
        printf("Failed to read input image\n");
        return 1;
    }
    
    printf("Applying %s filter with Pthreads to %dx%d image...\n", filter_type, 
           processor.get_width(), processor.get_height());
    
    int width = processor.get_width();
    int height = processor.get_height();
    bool is_color = processor.get_is_color();
    
    char* temp_data = (char*)malloc(is_color ? width * height * 3 : width * height);
    memcpy(temp_data, processor.get_img_data(), 
           is_color ? width * height * 3 : width * height);
    
    pthread_t threads[4];
    ThreadData thread_data[4];
    
    int half_width = width / 2;
    int half_height = height / 2;
    
    for (int i = 0; i < 4; i++) {
        thread_data[i].processor = &processor;
        thread_data[i].thread_id = i;
        thread_data[i].filter_type = filter_type;
        thread_data[i].temp_data = temp_data;
        
        switch (i) {
            case 0: // Top-left
                thread_data[i].start_x = 0;
                thread_data[i].start_y = 0;
                thread_data[i].end_x = half_width;
                thread_data[i].end_y = half_height;
                break;
            case 1: // Top-right
                thread_data[i].start_x = half_width;
                thread_data[i].start_y = 0;
                thread_data[i].end_x = width;
                thread_data[i].end_y = half_height;
                break;
            case 2: // Bottom-left
                thread_data[i].start_x = 0;
                thread_data[i].start_y = half_height;
                thread_data[i].end_x = half_width;
                thread_data[i].end_y = height;
                break;
            case 3: // Bottom-right
                thread_data[i].start_x = half_width;
                thread_data[i].start_y = half_height;
                thread_data[i].end_x = width;
                thread_data[i].end_y = height;
                break;
        }
        
        pthread_create(&threads[i], nullptr, process_region, &thread_data[i]);
    }
    
    auto start = std::chrono::high_resolution_clock::now();
    auto start_cpu = std::clock();
    
    for (int i = 0; i < 4; i++) {
        pthread_join(threads[i], nullptr);
    }
    
    auto end = std::chrono::high_resolution_clock::now();
    auto end_cpu = std::clock();
    
    auto wall_duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);
    double cpu_duration = ((double)(end_cpu - start_cpu)) / CLOCKS_PER_SEC * 1000.0;
    
    printf("Filter applied in %lld ms (wall), %.2f ms (CPU) using 4 threads\n", 
           wall_duration.count(), cpu_duration);
    
    free(temp_data);
    
    if (!processor.write_image(output_file)) {
        printf("Failed to write output image\n");
        return 1;
    }
    
    return 0;
}
