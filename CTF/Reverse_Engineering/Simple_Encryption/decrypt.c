// Program created to decrypt a reverse engineered encryption chanllenge
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

int r = 0;
uint32_t seed = 0;
unsigned int shift = 0;
FILE *file;



int main(void) {
    uint8_t buffer[29];

    file = fopen("flag.enc", "rb");
    fread(&seed, 4, 1, file);
    srand(seed);
    fread(buffer, 1, 28, file);
    fclose(file);

    for (int i = 0; i < 28; i++) {
        r = rand();
        shift = rand() & 7;
        if (shift != 0){
        buffer[i] = (buffer[i] >> shift) | (buffer[i] << (8 - shift));
        }
        buffer[i] = buffer[i] ^ r;
    }
    buffer[28] = '\0';
    printf("%s\n", buffer);
    return 0;
}