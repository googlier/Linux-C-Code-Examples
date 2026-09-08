#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

int generate_random_number() {
    return rand() % MAX_NUM;
}

void print_pattern(int n) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (i == j || i + j == n - 1)
                printf("*");
            else
                printf(" ");
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    int n = generate_random_number();
    printf("Random number: %d\n", n);
    printf("Pattern:\n");
    print_pattern(n);
    return 0;
}