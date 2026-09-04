#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int add(int a, int b) {
    return a + b;
}

int main() {
    srand(time(NULL));
    int x = rand() % 100;
    int y = rand() % 100;
    int result = add(x, y);
    printf("Random numbers: %d and %d\n", x, y);
    printf("Their sum is: %d\n", result);
    return 0;
}