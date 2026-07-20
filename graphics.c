#include <stdint.h>
#include "mmio.h"
#include "font.h"

extern unsigned char *fb;
extern uint32_t width, height, pitch;

// A safe scratchpad area in memory for our hidden frame assembly (32MB mark)
uint8_t *back_buffer = (uint8_t*)0x02000000;
// Points to where we are currently drawing (either fb or back_buffer)
uint8_t *current_fb;

void init_graphics() {
    current_fb = fb; // Default to live screen
}

void use_back_buffer(int enable) {
    current_fb = enable ? back_buffer : fb;
}

// Copies a specific rectangle from the hidden back buffer straight to the live display
void blit_region(int x, int y, int w, int h) {
    if (x < 0) { w += x; x = 0; }
    if (y < 0) { h += y; y = 0; }
    if (x + w > width)  w = width - x;
    if (y + h > height) h = height - y;

    for (int row = 0; row < h; row++) {
        int offset = ((y + row) * pitch) + (x * 4);
        volatile uint32_t *src = (volatile uint32_t*)(back_buffer + offset);
        volatile uint32_t *dst = (volatile uint32_t*)(fb + offset);
        
        for (int col = 0; col < w; col++) {
            dst[col] = src[col];
        }
    }
}

void draw_sprite(int start_x, int start_y, int img_w, int img_h, const uint32_t* data) {
    for (int y = 0; y < img_h; y++) {
        int screen_y = start_y + y;
        if (screen_y < 0 || screen_y >= height) continue;
        
        int screen_row_offs = screen_y * pitch;
        int src_row_offs = y * img_w;

        for (int x = 0; x < img_w; x++) {
            int screen_x = start_x + x;
            if (screen_x < 0 || screen_x >= width) continue;

            uint32_t pixel = data[src_row_offs + x];
            uint8_t alpha = (pixel >> 24) & 0xFF;
            if (alpha < 128) continue; 

            int offs = screen_row_offs + (screen_x * 4);
           *((volatile uint32_t*)(current_fb + offs)) = pixel;
        }
    }
}

void draw_sprite_scaled(int start_x, int start_y, int target_w, int target_h, int src_w, int src_h, const uint32_t* data) {
    if (target_w <= 0 || target_h <= 0) return;
    
    for (int y = 0; y < target_h; y++) {
        int screen_y = start_y + y;
        if (screen_y < 0 || screen_y >= height) continue;

        int src_y = (y * src_h) / target_h;
        int src_row_offs = src_y * src_w;
        int screen_row_offs = screen_y * pitch;

        for (int x = 0; x < target_w; x++) {
            int screen_x = start_x + x;
            if (screen_x < 0 || screen_x >= width) continue;

            int src_x = (x * src_w) / target_w;
            uint32_t pixel = data[src_row_offs + src_x];
            
            uint8_t alpha = (pixel >> 24) & 0xFF;
            if (alpha < 128) {
                pixel = 0xFF000000; // Force transparent backgrounds to solid black
            }

            int offs = screen_row_offs + (screen_x * 4);
            *((volatile uint32_t*)(current_fb + offs)) = pixel;
        }
    }
}

void draw_sprite_scaled_faded(int start_x, int start_y, int target_w, int target_h, int src_w, int src_h, const uint32_t* data, uint8_t fade) {
    if (target_w <= 0 || target_h <= 0) return;
    
    for (int y = 0; y < target_h; y++) {
        int screen_y = start_y + y;
        if (screen_y < 0 || screen_y >= height) continue;

        int src_y = (y * src_h) / target_h;
        int src_row_offs = src_y * src_w;
        int screen_row_offs = screen_y * pitch;

        for (int x = 0; x < target_w; x++) {
            int screen_x = start_x + x;
            if (screen_x < 0 || screen_x >= width) continue;

            int src_x = (x * src_w) / target_w;
            uint32_t pixel = data[src_row_offs + src_x];
            
            uint8_t alpha = (pixel >> 24) & 0xFF;
            if (alpha < 128) {
                pixel = 0xFF000000; // Solid black background
            } else {
                // Extract channels, apply the fade factor, and pack them back
                uint8_t r = (pixel >> 16) & 0xFF;
                uint8_t g = (pixel >> 8) & 0xFF;
                uint8_t b = pixel & 0xFF;

                r = (r * fade) >> 8;
                g = (g * fade) >> 8;
                b = (b * fade) >> 8;

                pixel = 0xFF000000 | (r << 16) | (g << 8) | b;
            }

            int offs = screen_row_offs + (screen_x * 4);
            *((volatile uint32_t*)(current_fb + offs)) = pixel;
        }
    }
}

void draw_sprite_faded(int start_x, int start_y, int img_w, int img_h, const uint32_t* data, uint8_t fade) {
    for (int y = 0; y < img_h; y++) {
        int screen_y = start_y + y;
        if (screen_y < 0 || screen_y >= height) continue;
        
        int screen_row_offs = screen_y * pitch;
        int src_row_offs = y * img_w;

        for (int x = 0; x < img_w; x++) {
            int screen_x = start_x + x;
            if (screen_x < 0 || screen_x >= width) continue;

            uint32_t pixel = data[src_row_offs + x];
            uint8_t alpha = (pixel >> 24) & 0xFF;
            
            if (alpha < 128) continue; // Skip transparency outlines

            // Pull colors, multiply by our fade factor, and pack back down
            uint8_t r = (pixel >> 16) & 0xFF;
            uint8_t g = (pixel >> 8) & 0xFF;
            uint8_t b = pixel & 0xFF;

            r = (r * fade) >> 8;
            g = (g * fade) >> 8;
            b = (b * fade) >> 8;

            pixel = 0xFF000000 | (r << 16) | (g << 8) | b;

            int offs = screen_row_offs + (screen_x * 4);
           *((volatile uint32_t*)(current_fb + offs)) = pixel;
        }
    }
}

void clear_screen(uint32_t color) {
    uint64_t wide_color = ((uint64_t)color << 32) | color;
    volatile uint64_t *fb64 = (volatile uint64_t*)current_fb;
    int total_pixels = (pitch / 4) * height;
    for (int i = 0; i < total_pixels / 2; i++) {
        fb64[i] = wide_color;
    }
}

void clear_region(int x, int y, int w, int h, uint32_t color) {
    if (x < 0) { w += x; x = 0; }
    if (y < 0) { h += y; y = 0; }
    if (x + w > width)  w = width - x;
    if (y + h > height) h = height - y;

    for (int row = 0; row < h; row++) {
        volatile uint32_t *fb_line = (volatile uint32_t*)(current_fb + ((y + row) * pitch) + (x * 4));
        for (int col = 0; col < w; col++) {
            fb_line[col] = color;
        }
    }
}

void draw_char(char c, int start_x, int start_y, int scale, uint32_t color) {
    if (c < 32 || c > 126) return;
    const unsigned char *glyph = font8x8[c - 32];
    
    for (int row = 0; row < 8; row++) {
        for (int col = 0; col < 8; col++) {
            if ((glyph[row] >> (7 - col)) & 1) {
                for(int dy = 0; dy < scale; dy++){
                    int screen_y = start_y + (row * scale) + dy;
                    if (screen_y < 0 || screen_y >= height) continue;
                    int row_offs = screen_y * pitch;

                    for(int dx = 0; dx < scale; dx++){
                        int screen_x = start_x + (col * scale) + dx;
                        if (screen_x >= 0 && screen_x < width) {
                            int offs = row_offs + (screen_x * 4);
                            *((volatile uint32_t*)(current_fb + offs)) = color;
                        }
                    }
                }
            }
        }
    }
}

void draw_string(const char *str, int x, int y, int scale, uint32_t color) {
    int cur_x = x;
    while (*str) {
        draw_char(*str, cur_x, y, scale, color);
        cur_x += (8 * scale) + (1 * scale); 
        str++;
    }
}