#include "ImageProcessor.h"
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <chrono>

int main(int argc, char* argv[]) {
    if (argc != 5) {
        printf("Usage: %s input.ppm output.ppm --f filter_type\n", argv[0]);
        printf("Filters: blur, laplace, sharpen\n");
        return 1;
    }
    
    const char* input_file = argv[1];
    const char* output_file = argv[2];
    const char* filter_type = argv[4]; // filter_type is the 5th argument
    
    ImageProcessor processor;
    
    if (!processor.read_image(input_file)) {
        printf("Failed to read input image\n");
        return 1;
    }
    
    printf("Applying %s filter to %dx%d image...\n", filter_type, 
           processor.get_width(), processor.get_height());
    
    auto start = std::chrono::high_resolution_clock::now();
    auto start_cpu = std::clock();
    
    processor.apply_filter(filter_type);
    
    auto end = std::chrono::high_resolution_clock::now();
    auto end_cpu = std::clock();
    
    auto wall_duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);
    double cpu_duration = ((double)(end_cpu - start_cpu)) / CLOCKS_PER_SEC * 1000.0;
    
    printf("Filter applied in %lld ms (wall), %.2f ms (CPU)\n", 
           wall_duration.count(), cpu_duration);
    
    if (!processor.write_image(output_file)) {
        printf("Failed to write output image\n");
        return 1;
    }
    
    return 0;
}
