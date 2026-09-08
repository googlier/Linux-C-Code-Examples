#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100

void* factory(void* param) {
    int* data = (int*)malloc(sizeof(int) * SIZE);
    if (!data) return NULL;
    for (int i = 0; i < SIZE; i++) {
        data[i] = rand() % 100;
    }
    return data;
}

void* strategy(void* data, int (*operation)(int, int)) {
    int* result = (int*)malloc(sizeof(int) * SIZE);
    if (!result) return NULL;
    int* values = (int*)data;
    for (int i = 0; i < SIZE; i++) {
        result[i] = operation(values[i], i);
    }
    return result;
}

int add(int a, int b) {
    return a + b;
}

int multiply(int a, int b) {
    return a * (b + 1);
}

int main() {
    srand(time(NULL));
    void* data = factory(NULL);
    void* sum = strategy(data, add);
    void* product = strategy(data, multiply);

    printf("Original Data:\n");
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", ((int*)data)[i]);
    }
    printf("\n");

    printf("Sum:\n");
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", ((int*)sum)[i]);
    }
    printf("\n");

    printf("Product:\n");
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", ((int*)product)[i]);
    }
    printf("\n");

    free(data);
    free(sum);
    free(product);

    return 0;
}