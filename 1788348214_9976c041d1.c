#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

typedef struct {
    int value;
} Item;

typedef struct {
    Item* items;
    int count;
    int capacity;
} Array;

Array* createArray(int initialCapacity) {
    Array* arr = (Array*)malloc(sizeof(Array));
    arr->items = (Item*)malloc(initialCapacity * sizeof(Item));
    arr->count = 0;
    arr->capacity = initialCapacity;
    return arr;
}

void freeArray(Array* arr) {
    free(arr->items);
    free(arr);
}

void addToArray(Array* arr, int value) {
    if (arr->count >= arr->capacity) {
        arr->capacity *= 2;
        arr->items = (Item*)realloc(arr->items, arr->capacity * sizeof(Item));
    }
    arr->items[arr->count].value = value;
    arr->count++;
}

int findItem(Array* arr, int target) {
    for (int i = 0; i < arr->count; i++) {
        if (arr->items[i].value == target) {
            return i;
        }
    }
    return -1;
}

void sortArray(Array* arr) {
    for (int i = 0; i < arr->count - 1; i++) {
        for (int j = 0; j < arr->count - i - 1; j++) {
            if (arr->items[j].value > arr->items[j + 1].value) {
                Item temp = arr->items[j];
                arr->items[j] = arr->items[j + 1];
                arr->items[j + 1] = temp;
            }
        }
    }
}

void shuffleArray(Array* arr) {
    srand(time(NULL));
    for (int i = arr->count - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        Item temp = arr->items[i];
        arr->items[i] = arr->items[j];
        arr->items[j] = temp;
    }
}

int main() {
    Array* arr = createArray(10);
    for (int i = 0; i < MAX_NUM; i++) {
        addToArray(arr, rand() % MAX_NUM);
    }
    shuffleArray(arr);
    sortArray(arr);
    for (int i = 0; i < arr->count; i++) {
        printf("%d ", arr->items[i].value);
    }
    printf("\n");
    freeArray(arr);
    return 0;
}