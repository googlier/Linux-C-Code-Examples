#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void print_pattern(int n) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            printf("* ");
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    int n = rand() % 10 + 5;
    print_pattern(n);
    return 0;
}