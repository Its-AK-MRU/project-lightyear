#include <stdint.h>
#include "lightyear_logo.h"
#include "timer.h"

extern int init_framebuffer();
extern uint32_t width, height;

extern void init_graphics();
extern void use_back_buffer(int enable);
extern void blit_region(int x, int y, int w, int h);

extern void draw_sprite(int start_x, int start_y, int img_w, int img_h, const uint32_t* data);
extern void draw_sprite_faded(int start_x, int start_y, int img_w, int img_h, const uint32_t* data, uint8_t fade);
extern void clear_screen(uint32_t color);
extern void clear_region(int x, int y, int w, int h, uint32_t color);
extern void draw_string(const char *str, int x, int y, int scale, uint32_t color);

void main() {
    if (!init_framebuffer()) {
        while(1);
    }

    init_graphics();
    use_back_buffer(0);        // 1. Point directly to the live display hardware
    clear_screen(0xFF000000);  // 2. Obliterate any leftover pixels from the last run

    const char* intro_text = "- AK presents -";
    int text_scale = 5; 
    
    int total_text_width = 15 * 9 * text_scale; 
    int text_x = (width / 2) - (total_text_width / 2);
    int text_y = (height / 2) - (4 * text_scale);

    // --- Phase 1: Intro Text Display & Fade Out ---
    use_back_buffer(1);        // 3. NOW switch to the back buffer for animations
    clear_screen(0xFF000000);  // Clear the hidden buffer so it's fresh too
    
    // Hold static presentation text
    draw_string(intro_text, text_x, text_y, text_scale, 0xFFFFFFFF);
    blit_region(text_x, text_y, total_text_width, 8 * text_scale);
    delay_ms(1500);

    // Fade presentation text out
    for (int alpha = 255; alpha >= 0; alpha -= 15) {
        clear_region(text_x, text_y, total_text_width, 8 * text_scale, 0xFF000000);
        
        uint32_t faded_text_color = 0xFF000000 | (alpha << 16) | (alpha << 8) | alpha;
        draw_string(intro_text, text_x, text_y, text_scale, faded_text_color);
        
        blit_region(text_x, text_y, total_text_width, 8 * text_scale);
        delay_ms(20);
    }

    // Clean pause
    clear_screen(0xFF000000);
    blit_region(text_x, text_y, total_text_width, 8 * text_scale);
    delay_ms(300);

    // --- Phase 2: Native Size Logo Fade In ---
    int logo_w = LIGHTYEAR_LOGO_WIDTH;
    int logo_h = LIGHTYEAR_LOGO_HEIGHT;
    int logo_x = (width / 2) - (logo_w / 2);
    int logo_y = (height / 2) - (logo_h / 2);

    // Smoothly step up color channels from 0 up to 255 opacity
    for (int fade = 0; fade <= 255; fade += 5) {
        clear_region(logo_x, logo_y, logo_w, logo_h, 0xFF000000);
        
        draw_sprite_faded(logo_x, logo_y, logo_w, logo_h, lightyear_logo_data, fade);
        
        // Push the static frame window to display hardware
        blit_region(logo_x, logo_y, logo_w, logo_h);
        delay_ms(15);
    }

    // --- Phase 3: Secure Final Front-Buffer State ---
    use_back_buffer(0);
    clear_screen(0xFF000000);
    draw_sprite(logo_x, logo_y, logo_w, logo_h, lightyear_logo_data);

    while (1) {
        asm volatile("nop");
    }
}