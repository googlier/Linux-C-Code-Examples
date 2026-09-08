#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int value;
} Item;

Item* createItem(int value) {
    Item* item = (Item*)malloc(sizeof(Item));
    item->value = value;
    return item;
}

void freeItem(Item* item) {
    free(item);
}

typedef struct {
    Item** items;
    int size;
} Collection;

Collection* createCollection() {
    Collection* collection = (Collection*)malloc(sizeof(Collection));
    collection->items = NULL;
    collection->size = 0;
    return collection;
}

void addCollection(Collection* collection, Item* item) {
    collection->items = (Item**)realloc(collection->items, (collection->size + 1) * sizeof(Item*));
    collection->items[collection->size] = item;
    collection->size++;
}

void freeCollection(Collection* collection) {
    for (int i = 0; i < collection->size; i++) {
        freeItem(collection->items[i]);
    }
    free(collection->items);
    free(collection);
}

void bubbleSort(Item** items, int size) {
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            if (items[j]->value > items[j + 1]->value) {
                Item* temp = items[j];
                items[j] = items[j + 1];
                items[j + 1] = temp;
            }
        }
    }
}

int main() {
    srand(time(NULL));
    Collection* collection = createCollection();
    for (int i = 0; i < 10; i++) {
        addCollection(collection, createItem(rand() % 100));
    }

    printf("Unsorted collection:\n");
    for (int i = 0; i < collection->size; i++) {
        printf("%d ", collection->items[i]->value);
    }
    printf("\n");

    bubbleSort(collection->items, collection->size);

    printf("Sorted collection:\n");
    for (int i = 0; i < collection->size; i++) {
        printf("%d ", collection->items[i]->value);
    }
    printf("\n");

    freeCollection(collection);
    return 0;
}