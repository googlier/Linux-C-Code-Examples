#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(NULL));
    int n = rand() % 10 + 1;

    for (int i = 0; i < n; i++) {
        printf("*");
    }
    printf("\n");

    return 0;
}