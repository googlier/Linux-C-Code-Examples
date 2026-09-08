#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int array[SIZE];
} ArrayHolder;

ArrayHolder* createArrayHolder() {
    ArrayHolder* holder = (ArrayHolder*)malloc(sizeof(ArrayHolder));
    srand(time(NULL));
    for (int i = 0; i < SIZE; i++) {
        holder->array[i] = rand() % 100;
    }
    return holder;
}

void printArray(ArrayHolder* holder) {
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", holder->array[i]);
    }
    printf("\n");
}

void sortArray(ArrayHolder* holder) {
    int temp;
    for (int i = 0; i < SIZE - 1; i++) {
        for (int j = 0; j < SIZE - i - 1; j++) {
            if (holder->array[j] > holder->array[j + 1]) {
                temp = holder->array[j];
                holder->array[j] = holder->array[j + 1];
                holder->array[j + 1] = temp;
            }
        }
    }
}

int main() {
    ArrayHolder* holder = createArrayHolder();
    printf("Original array: ");
    printArray(holder);
    sortArray(holder);
    printf("Sorted array: ");
    printArray(holder);
    free(holder);
    return 0;
}