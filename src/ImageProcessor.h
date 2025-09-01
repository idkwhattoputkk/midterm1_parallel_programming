#ifndef IMAGE_PROCESSOR_H
#define IMAGE_PROCESSOR_H

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <chrono>

class ImageProcessor {
protected:
    int width, height, max_value;
    char* magic_number;
    char* img_data;
    int pixel_count;
    bool is_color;
    
public:
    ImageProcessor();
    ~ImageProcessor();
    
    bool read_image(const char* filename);
    bool write_image(const char* filename);
    void apply_filter(const char* filter_type);
    void blur_filter();
    void laplace_filter();
    void sharpen_filter();
    
    int get_width() const { return width; }
    int get_height() const { return height; }
    int get_max_value() const { return max_value; }
    bool get_is_color() const { return is_color; }
    char* get_img_data() { return img_data; }
    int get_pixel_count() const { return pixel_count; }
    void set_img_data(char* data) { img_data = data; }
    
protected:
    void process_pixel(int x, int y, const char* filter_type);
    int get_pixel_index(int x, int y);
    void set_pixel(int x, int y, int value);
    void set_pixel_rgb(int x, int y, int r, int g, int b);
    int get_pixel_value(int x, int y);
    void get_pixel_rgb(int x, int y, int& r, int& g, int& b);
    bool is_valid_coord(int x, int y);
};

#endif
