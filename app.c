#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include <dirent.h>
#include <unistd.h>
#include <sys/stat.h>
#include "compressor.h"
#define MAX_SIZE 1024
#define BUF_SIZE 8192

/**
 * Returns `path` dimension in bytes.
 */
off_t file_size(const char *path) {
    struct stat s;
    if (stat(path, &s) != 0) return -1;
    return s.st_size;
}

/**
 * Recursive traversal of `path`.
 * Compress files which dimension is greather than `size`.
 */
void walk(char* path, size_t size) {
    char fullpath[MAX_SIZE];
    DIR *dir = opendir(path); 
    // Bc of recursion you must check each time if fullpath is a directory.
    if (dir == NULL) return; 
    
    struct dirent *filename;
    
    while((filename = readdir(dir)) != NULL) {
        if (strcmp(filename->d_name, ".") == 0 || strcmp(filename->d_name, "..") == 0){
            continue;
        }
        
        snprintf(fullpath, MAX_SIZE, "%s/%s", path, filename->d_name);
        
        if (filename->d_type == DT_REG) {
            off_t filesize = file_size(fullpath);
            if ((size_t)filesize >= size) {
                char outpath[MAX_SIZE];
                snprintf(outpath, MAX_SIZE, "%s.gz", fullpath);
                compress_file(fullpath, outpath);
                printf("File %s compressed.\n", filename->d_name);
                // then remove the file
                remove(fullpath);
            }
        }
        else if (filename->d_type == DT_DIR) walk(fullpath, size);
    }
    closedir(dir);
}

int main(int argc, char **argv){
    size_t size;
    char   path[MAX_SIZE];

    if (argc < 3) {
        printf("Usage: %s --path --size\n", argv[0]);
        exit(1);
    }

    if (argv[1][0] != '/') {
        printf("%s is not an absolute path.\n", argv[1]);
        exit(1);
    }

    if (access(argv[1], F_OK) < 0) {
        printf("%s does not exist.\n", argv[1]);
        exit(1);
    }

    DIR *check = opendir(argv[1]);
    if (check == NULL) {
        printf("%s must be a directory.\n", argv[1]);
        exit(1);
    }
    closedir(check);

    size = atoi(argv[2]);
    if (size == 0) {
        printf("--size parameter must be greater than zero.\n");
        exit(1);
    }

    strcpy(path, argv[1]);
    
    walk(path, size);

    return 0;
}