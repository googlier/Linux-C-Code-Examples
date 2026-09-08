#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int value;
} Item;

typedef struct {
    Item *items;
    int size;
    int capacity;
} Bag;

Bag* createBag(int capacity) {
    Bag *bag = malloc(sizeof(Bag));
    bag->items = malloc(capacity * sizeof(Item));
    bag->size = 0;
    bag->capacity = capacity;
    return bag;
}

void add(Bag *bag, int value) {
    if (bag->size < bag->capacity) {
        bag->items[bag->size].value = value;
        bag->size++;
    }
}

int removeLast(Bag *bag) {
    if (bag->size > 0) {
        return bag->items[--bag->size].value;
    }
    return -1;
}

void destroyBag(Bag *bag) {
    free(bag->items);
    free(bag);
}

void* createSingleton(void (*init)(void), void (*destroy)(void)) {
    static void *instance = NULL;
    if (instance == NULL) {
        instance = malloc(sizeof(void*));
        (*init)();
    }
    return instance;
}

void destroySingleton(void (*destroy)(void)) {
    static void *instance = NULL;
    if (instance != NULL) {
        (*destroy)();
        instance = NULL;
    }
}

void initSingleton() {
    // Initialization code here
}

void destroySingletonImpl() {
    // Cleanup code here
}

int main() {
    srand(time(0));
    Bag *bag = createBag(10);
    for (int i = 0; i < 15; i++) {
        add(bag, rand() % 100);
    }
    printf("Removed: %d\n", removeLast(bag));
    destroyBag(bag);
    void *singleton = createSingleton(initSingleton, destroySingletonImpl);
    destroySingleton(destroySingletonImpl);
    return 0;
}