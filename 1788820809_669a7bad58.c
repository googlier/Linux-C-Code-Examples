#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void print_pattern(int n) {
    int i, j;
    for (i = 1; i <= n; i++) {
        for (j = 1; j <= n - i; j++) {
            printf(" ");
        }
        for (j = 1; j <= 2 * i - 1; j++) {
            printf("*");
        }
        printf("\n");
    }
}

int main() {
    srand(time(0));
    int n = rand() % 10 + 5;
    print_pattern(n);
    return 0;
}