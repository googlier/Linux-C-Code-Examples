#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_ITEMS 100
typedef struct {
    int items[MAX_ITEMS];
    int count;
} ItemContainer;

ItemContainer* container = NULL;

ItemContainer* getContainer() {
    if (container == NULL) {
        container = (ItemContainer*)malloc(sizeof(ItemContainer));
        container->count = 0;
        srand(time(NULL));
        for (int i = 0; i < MAX_ITEMS; i++) {
            container->items[i] = rand() % 100;
        }
    }
    return container;
}

void printItems() {
    ItemContainer* cont = getContainer();
    for (int i = 0; i < cont->count; i++) {
        printf("%d ", cont->items[i]);
    }
    printf("\n");
}

int main() {
    printItems();
    return 0;
}