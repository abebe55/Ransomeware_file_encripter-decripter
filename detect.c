#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <sys/stat.h>

#define MAGIC_NUMBER "\xDE\xAD\xBE\xEF"

int is_encrypted(const char *filename) {
    FILE *fp = fopen(filename, "rb");
    if (!fp) return 0;
    unsigned char header[4];
    fread(header, 1, 4, fp);
    fclose(fp);
    return memcmp(header, MAGIC_NUMBER, 4) == 0;
}

void detect_file(const char *filename) {
    if (is_encrypted(filename))
        printf("Likely encrypted: %s\n", filename);
    else
        printf("Not encrypted: %s\n", filename);
}

void detect_dir(const char *dirpath) {
    struct dirent *entry;
    DIR *dp = opendir(dirpath);
    if (!dp) { perror("opendir"); return; }

    while ((entry = readdir(dp))) {
        if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0) continue;
        char path[512];
        snprintf(path, sizeof(path), "%s/%s", dirpath, entry->d_name);

        struct stat st;
        if (stat(path, &st) == -1) continue;
        if (S_ISDIR(st.st_mode)) detect_dir(path);
        else detect_file(path);
    }
    closedir(dp);
}

int main(int argc, char *argv[]) {
    if (argc < 2) { printf("Usage: %s <file_or_directory>\n", argv[0]); return 1; }
    for (int i = 1; i < argc; i++) {
        struct stat st;
        if (stat(argv[i], &st) == -1) continue;
        if (S_ISDIR(st.st_mode)) detect_dir(argv[i]);
        else detect_file(argv[i]);
    }
    return 0;
}

