#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_ITEMS 10
typedef struct Item {
    int value;
} Item;

typedef struct ItemManager {
    Item items[MAX_ITEMS];
    int count;
    struct ItemManager *instance;
} ItemManager;

ItemManager* ItemManagerGetInstance() {
    static ItemManager* instance = NULL;
    if (instance == NULL) {
        instance = (ItemManager*)malloc(sizeof(ItemManager));
        instance->count = 0;
        instance->instance = instance;
    }
    return instance;
}

void ItemManagerAddItem(int value) {
    ItemManager* manager = ItemManagerGetInstance();
    if (manager->count < MAX_ITEMS) {
        manager->items[manager->count].value = value;
        manager->count++;
    }
}

int ItemManagerGetRandomItem() {
    ItemManager* manager = ItemManagerGetInstance();
    if (manager->count > 0) {
        int index = rand() % manager->count;
        return manager->items[index].value;
    }
    return -1;
}

int main() {
    srand(time(NULL));
    ItemManagerAddItem(10);
    ItemManagerAddItem(20);
    ItemManagerAddItem(30);
    ItemManagerAddItem(40);
    ItemManagerAddItem(50);

    printf("Random Item: %d\n", ItemManagerGetRandomItem());

    return 0;
}