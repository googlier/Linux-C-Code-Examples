#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Factory Design Pattern
typedef struct {
    void (*create)(int*);
} Factory;

void create_array(int *arr) {
    for (int i = 0; i < ARRAY_SIZE; i++) {
        arr[i] = rand() % 100;
    }
}

Factory factory = { create_array };

int main() {
    srand(time(NULL));
    int arr[ARRAY_SIZE];
    factory.create(arr);

    printf("Random Array: ");
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}