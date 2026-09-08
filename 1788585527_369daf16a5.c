#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int value;
} Item;

typedef struct {
    Item items[10];
    int count;
} Container;

void initContainer(Container *container) {
    container->count = 0;
}

void addItem(Container *container, Item item) {
    if (container->count < 10) {
        container->items[container->count++] = item;
    } else {
        printf("Container is full\n");
    }
}

Item getRandomItem(Container *container) {
    if (container->count == 0) {
        printf("Container is empty\n");
        return (Item){0};
    }
    int index = rand() % container->count;
    return container->items[index];
}

int main() {
    srand(time(NULL));
    Container container;
    initContainer(&container);
    addItem(&container, (Item){42});
    addItem(&container, (Item){7});
    Item randomItem = getRandomItem(&container);
    printf("Random item: %d\n", randomItem.value);
    return 0;
}