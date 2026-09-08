#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

// Factory design pattern
typedef struct {
    void (*create)(int*, int);
} Creator;

void createAscending(int* arr, int size) {
    for (int i = 0; i < size; i++) {
        arr[i] = i + 1;
    }
}

void createDescending(int* arr, int size) {
    for (int i = 0; i < size; i++) {
        arr[i] = size - i;
    }
}

void createRandom(int* arr, int size) {
    srand(time(NULL));
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % 100;
    }
}

Creator creators[3] = {
    {createAscending},
    {createDescending},
    {createRandom}
};

int main() {
    int choice, size = ARRAY_SIZE;
    int array[ARRAY_SIZE];

    printf("1. Ascending\n");
    printf("2. Descending\n");
    printf("3. Random\n");
    printf("Enter your choice: ");
    scanf("%d", &choice);

    if (choice < 1 || choice > 3) {
        printf("Invalid choice\n");
        return 1;
    }

    creators[choice - 1].create(array, size);

    printf("Generated array:\n");
    for (int i = 0; i < size; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");

    return 0;
}