#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* create_pattern(int size, int (*create_func)(int)) {
    void* pattern = malloc(size * sizeof(int));
    for (int i = 0; i < size; i++) {
        ((int*)pattern)[i] = create_func(i);
    }
    return pattern;
}

int fibonacci(int n) {
    if (n <= 1) return n;
    return fibonacci(n - 1) + fibonacci(n - 2);
}

int main() {
    srand(time(NULL));
    int size = rand() % 10 + 5;
    void* pattern = create_pattern(size, fibonacci);
    for (int i = 0; i < size; i++) {
        printf("%d ", ((int*)pattern)[i]);
    }
    printf("\n");
    free(pattern);
    return 0;
}