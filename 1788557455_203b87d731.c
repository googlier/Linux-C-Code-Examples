#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int id;
    int value;
} Item;

typedef struct {
    Item items[100];
    int count;
} ItemCollection;

void addItem(ItemCollection *collection, Item item) {
    collection->items[collection->count++] = item;
}

Item getItem(ItemCollection *collection, int index) {
    return collection->items[index];
}

void shuffleCollection(ItemCollection *collection) {
    srand(time(NULL));
    for (int i = collection->count - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        Item temp = collection->items[i];
        collection->items[i] = collection->items[j];
        collection->items[j] = temp;
    }
}

int main() {
    ItemCollection collection;
    collection.count = 0;

    addItem(&collection, (Item){1, 10});
    addItem(&collection, (Item){2, 20});
    addItem(&collection, (Item){3, 30});

    shuffleCollection(&collection);

    for (int i = 0; i < collection.count; i++) {
        printf("Item ID: %d, Value: %d\n", collection.items[i].id, collection.items[i].value);
    }

    return 0;
}