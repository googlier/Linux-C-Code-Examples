#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

typedef struct {
    int value;
} Item;

void* create_item(int value) {
    Item* item = (Item*)malloc(sizeof(Item));
    item->value = value;
    return item;
}

void destroy_item(void* item) {
    free(item);
}

void swap(Item* a, Item* b) {
    Item temp = *a;
    *a = *b;
    *b = temp;
}

void shuffle(Item items[], int n) {
    srand(time(NULL));
    for (int i = n - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        swap(&items[i], &items[j]);
    }
}

int partition(Item items[], int low, int high) {
    Item pivot = items[high];
    int i = low - 1;
    for (int j = low; j <= high - 1; j++) {
        if (items[j].value < pivot.value) {
            i++;
            swap(&items[i], &items[j]);
        }
    }
    swap(&items[i + 1], &items[high]);
    return i + 1;
}

void quick_sort(Item items[], int low, int high) {
    if (low < high) {
        int pi = partition(items, low, high);
        quick_sort(items, low, pi - 1);
        quick_sort(items, pi + 1, high);
    }
}

int main() {
    Item items[ARRAY_SIZE];
    for (int i = 0; i < ARRAY_SIZE; i++) {
        items[i] = *(Item*)create_item(rand() % 1000);
    }
    shuffle(items, ARRAY_SIZE);
    quick_sort(items, 0, ARRAY_SIZE - 1);
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", items[i].value);
    }
    for (int i = 0; i < ARRAY_SIZE; i++) {
        destroy_item((void*)&items[i]);
    }
    return 0;
}