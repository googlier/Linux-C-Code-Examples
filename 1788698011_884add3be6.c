#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_ITEMS 100

typedef struct {
    int items[MAX_ITEMS];
    int count;
    int current;
} ItemManager;

ItemManager* ItemManagerGetInstance() {
    static ItemManager instance;
    static int initialized = 0;
    if (!initialized) {
        instance.count = 0;
        instance.current = -1;
        initialized = 1;
    }
    return &instance;
}

void ItemManagerAddItem(ItemManager* manager, int item) {
    if (manager->count < MAX_ITEMS) {
        manager->items[manager->count] = item;
        manager->count++;
    }
}

int ItemManagerGetCurrentItem(ItemManager* manager) {
    if (manager->current >= 0 && manager->current < manager->count) {
        return manager->items[manager->current];
    }
    return -1;
}

void ItemManagerNextItem(ItemManager* manager) {
    if (manager->current < manager->count - 1) {
        manager->current++;
    }
}

int main() {
    srand(time(NULL));
    ItemManager* manager = ItemManagerGetInstance();
    
    for (int i = 0; i < 10; i++) {
        ItemManagerAddItem(manager, rand() % 100);
    }
    
    for (int i = 0; i < manager->count; i++) {
        ItemManagerNextItem(manager);
        printf("Current Item: %d\n", ItemManagerGetCurrentItem(manager));
    }
    
    return 0;
}