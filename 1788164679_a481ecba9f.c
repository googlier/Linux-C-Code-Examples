#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int fibonacci(int n) {
    int a = 0, b = 1, temp;
    if (n <= 1) return n;
    for (int i = 2; i <= n; i++) {
        temp = a + b;
        a = b;
        b = temp;
    }
    return b;
}

void* custom_malloc(size_t size) {
    void* ptr = malloc(size);
    if (ptr == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(1);
    }
    return ptr;
}

int main() {
    srand(time(NULL));
    int num = rand() % 20;
    printf("Fibonacci of %d is %d\n", num, fibonacci(num));
    int* arr = (int*)custom_malloc(num * sizeof(int));
    for (int i = 0; i < num; i++) {
        arr[i] = rand() % 100;
    }
    printf("Random numbers: ");
    for (int i = 0; i < num; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
    free(arr);
    return 0;
}