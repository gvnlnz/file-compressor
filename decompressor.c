#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <stdlib.h>
#include "decompressor.h"

/**
 * Binary decompression using Run-Length Encoding (RLE)
 */
int decompress_file(const char *in_file, const char *out_file) {
    FILE *in = fopen(in_file,    "rb");
    FILE *out = fopen(out_file,  "wb");

    if(!in) { 
        perror("decompress_file(): error occured in file opening.\n"); 
        return 1;
    }
    
    if(!out) {
        perror("decompress_file(): error occured in file opening.\n"); 
        fclose(in);
        return 1;
    }

    int curr, count, ch;

    while((curr = fgetc(in)) != EOF) {
        count = 0;
        while((ch = fgetc(in)) != EOF && ch >= '0' && ch <= '9') {
            count = count * 10 + (ch - '0'); // decimal shift left
        }

        for (int i = 0; i < count; i++) {
            fputc(curr, out);
        }
        
        if (ch == EOF) break;
        // if you peek e.g. "A", "B", "C", ... put in the file again to not lose them
        ungetc(ch, in); 
    }

    fclose(in); 
    fclose(out);
    return 0;
}

int main (int argc, char **argv) {
    if (argc < 3) {
        puts("use: decompressor.c <input_file> <output_file>\n");
        exit(1);
    }

    char *in = argv[1];
    char *out = argv[2];
    int test = decompress_file(in, out);
    printf("decompressed. test = %d\n", test);
    return 0;
}