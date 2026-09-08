#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_SIZE 100

typedef struct {
    int value;
} Item;

typedef struct {
    Item* items;
    int size;
    int capacity;
} List;

void initList(List* list) {
    list->items = (Item*)malloc(MAX_SIZE * sizeof(Item));
    list->size = 0;
    list->capacity = MAX_SIZE;
}

void addToList(List* list, int value) {
    if (list->size >= list->capacity) {
        list->capacity *= 2;
        list->items = (Item*)realloc(list->items, list->capacity * sizeof(Item));
    }
    list->items[list->size].value = value;
    list->size++;
}

void shuffleList(List* list) {
    srand(time(NULL));
    for (int i = list->size - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        Item temp = list->items[i];
        list->items[i] = list->items[j];
        list->items[j] = temp;
    }
}

void printList(List* list) {
    for (int i = 0; i < list->size; i++) {
        printf("%d ", list->items[i].value);
    }
    printf("\n");
}

int main() {
    List myList;
    initList(&myList);

    for (int i = 0; i < 10; i++) {
        addToList(&myList, i);
    }

    shuffleList(&myList);

    printList(&myList);

    free(myList.items);
    return 0;
}