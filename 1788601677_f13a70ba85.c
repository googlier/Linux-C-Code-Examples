#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int data;
    int *array;
    int size;
} DataHolder;

typedef struct {
    void (*add)(DataHolder *, int);
    int (*remove)(DataHolder *);
    void (*display)(DataHolder *);
} DataHolderOperations;

void addOperation(DataHolder *holder, int value) {
    if (holder->size == ARRAY_SIZE) {
        printf("Array is full!\n");
        return;
    }
    holder->array[holder->size++] = value;
}

int removeOperation(DataHolder *holder) {
    if (holder->size == 0) {
        printf("Array is empty!\n");
        return -1;
    }
    int value = holder->array[--holder->size];
    return value;
}

void displayOperation(DataHolder *holder) {
    printf("Array contents: ");
    for (int i = 0; i < holder->size; i++) {
        printf("%d ", holder->array[i]);
    }
    printf("\n");
}

DataHolderOperations dataHolderOps = {
    .add = addOperation,
    .remove = removeOperation,
    .display = displayOperation
};

int main() {
    srand(time(NULL));
    DataHolder holder;
    holder.array = (int *)malloc(ARRAY_SIZE * sizeof(int));
    holder.size = 0;

    for (int i = 0; i < 20; i++) {
        dataHolderOps.add(&holder, rand() % 100);
    }

    dataHolderOps.display(&holder);

    for (int i = 0; i < 10; i++) {
        int removedValue = dataHolderOps.remove(&holder);
        if (removedValue != -1) {
            printf("Removed: %d\n", removedValue);
        }
    }

    dataHolderOps.display(&holder);

    free(holder.array);
    return 0;
}