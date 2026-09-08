#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LENGTH 100

void print_pattern(int n) {
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= i; j++) {
            printf("* ");
        }
        printf("\n");
    }
}

int main() {
    srand(time(0));
    int n = rand() % 10 + 1;

    printf("Random number: %d\n", n);
    printf("Pattern for %d:\n", n);
    print_pattern(n);

    return 0;
}