#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAGIC_NUMBER "\xDE\xAD\xBE\xEF"

int is_encrypted(const char *filename) {
    FILE *fp = fopen(filename, "rb");
    if (!fp) return 0;
    unsigned char header[4];
    fread(header, 1, 4, fp);
    fclose(fp);
    return memcmp(header, MAGIC_NUMBER, 4) == 0;
}

void encrypt_file(const char *filename) {
    if (is_encrypted(filename)) {
        printf("File %s is already encrypted. Skipping.\n", filename);
        return;
    }

    FILE *fp = fopen(filename, "rb");
    if (!fp) { perror("fopen"); return; }

    fseek(fp, 0, SEEK_END);
    long size = ftell(fp);
    fseek(fp, 0, SEEK_SET);

    unsigned char *buffer = malloc(size);
    fread(buffer, 1, size, fp);
    fclose(fp);

    for (long i = 0; i < size; i++) buffer[i] ^= 0xAA;

    fp = fopen(filename, "wb");
    fwrite(MAGIC_NUMBER, 1, 4, fp);
    fwrite(buffer, 1, size, fp);
    fclose(fp);
    free(buffer);

    printf("File %s encrypted.\n", filename);
}

int main(int argc, char *argv[]) {
    if (argc < 2) { printf("Usage: %s <file_or_files>\n", argv[0]); return 1; }
    for (int i = 1; i < argc; i++) encrypt_file(argv[i]);
    return 0;
}
