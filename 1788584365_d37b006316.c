#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

int generate_random_number() {
    return rand() % MAX_NUM;
}

void print_pattern(int n) {
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= i; j++) {
            printf("*");
        }
        printf("\n");
    }
}

int main() {
    srand(time(0));
    int n = generate_random_number();
    print_pattern(n);
    return 0;
}