#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <string.h>
#define SIZE 8
int main(void){
    unsigned char buf[SIZE];
    FILE *in = fopen("forno_antolini_logo.png", "rb");

    size_t n;
    while((n = fread(buf, 1, SIZE, in)) != 0) {
        for (size_t i = 0; i < n; i++) {
            for(int j = sizeof(buf[i]) * 8 - 1; j >= 0; j--) {
                printf("%d", (buf[i] >> j) & 1);
            }
        }
        memset(buf, 0, sizeof(buf));
    }
}