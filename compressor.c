#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <stdlib.h>
#include "compressor.h"

/**
 * Binary compression using Run-Length Encoding (RLE) algorithm.
 */
int compress_file(const char *in_file, const char *out_file) {
    FILE *in = fopen(in_file,    "rb");
    FILE *out = fopen(out_file,  "wb");

    if(!in) { 
        perror("my_compressor(): error occured in file opening.\n"); 
        return 1;
    }
    
    if(!out) {
        perror("my_compressor(): error occured in file opening.\n"); 
        fclose(in);
        return 1;
    }

    int prev = fgetc(in);
    if(prev == EOF) {
        fclose(in);
        fclose(out);
        return 1;
    }

    size_t  count = 1;
    char    curr;

    while((curr = fgetc(in)) != EOF) {
        if (curr == prev) count++;
        else {
            fprintf(out, "%c%zu", prev, count);
            prev = curr;
            count = 1;
        }
    }
    fprintf(out, "%c%zu", prev, count);

    fclose(in); 
    fclose(out);
    return 0;
}