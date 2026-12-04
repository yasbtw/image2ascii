#include <stdio.h>
#include <stdint.h>

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

int main(int argc, char *argv[]) {
    if (argc < 2){
        printf("Usage: %s <image_path> [output_width]\n", argv[0]);
        return 1;
    }
    const char *ascii_chars = " .:-=+*#%@";
    const int num_chars = strlen(ascii_chars);
    int width, height;
    uint8_t *pixels = stbi_load(argv[1], &width, &height, NULL, 1);
    if (pixels == NULL) {
        printf("Error loading image: %s\n", stbi_failure_reason());
        return 1;
    }
    int pos = 0;
    printf("Loaded %dx%d image\n", width, height);
    char* output = malloc((width + 1)*(height + 1));
    int target_width = (argc > 2) ? atoi(argv[2]) : 20;
    int target_height = target_width/2;
    for (int y = 0; y < target_height; y++) {
        for (int x = 0; x < target_width; x++) {
            int src_x = (int)((double)x / target_width * width);
            int src_y = (int)((double)y / target_height * height);
            uint8_t brightness = pixels[src_y * width + src_x];
            int char_index = (brightness * (num_chars - 1)) / 255;
            output[pos++] = ascii_chars[char_index];
        }
        output[pos++] = '\n';
    }
    printf("%s", output);
    free(output);
    stbi_image_free(pixels);
    return 0;
}
