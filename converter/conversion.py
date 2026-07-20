from PIL import Image

img = Image.open("E:/project_lightyear_n64/converter/logo.png").convert("RGBA")
width, height = img.size

with open("lightyear_logo.h", "w") as f:
    f.write(f"#define LIGHTYEAR_LOGO_WIDTH {width}\n")
    f.write(f"#define LIGHTYEAR_LOGO_HEIGHT {height}\n")
    f.write("const uint32_t lightyear_logo_data[] = {\n")
    
    for y in range(height):
        for x in range(width):
            r, g, b, a = img.getpixel((x, y))
            # Format as 0xAARRGGBB
            pixel = (a << 24) | (r << 16) | (g << 8) | b
            f.write(f"0x{pixel:08X}, ")
        f.write("\n")
    f.write("};")