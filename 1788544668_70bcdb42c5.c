#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

typedef struct {
    int value;
} Item;

typedef struct {
    Item items[ARRAY_SIZE];
    int count;
} Container;

typedef struct {
    Container *container;
    int (*add_item)(Container *, int);
    int (*remove_item)(Container *, int);
} ContainerManager;

int add_item(Container *container, int value) {
    if (container->count < ARRAY_SIZE) {
        container->items[container->count].value = value;
        container->count++;
        return 1;
    }
    return 0;
}

int remove_item(Container *container, int value) {
    for (int i = 0; i < container->count; i++) {
        if (container->items[i].value == value) {
            for (int j = i; j < container->count - 1; j++) {
                container->items[j] = container->items[j + 1];
            }
            container->count--;
            return 1;
        }
    }
    return 0;
}

void print_container(Container *container) {
    for (int i = 0; i < container->count; i++) {
        printf("%d ", container->items[i].value);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    Container container = {NULL, 0};
    ContainerManager manager = {&container, add_item, remove_item};

    for (int i = 0; i < 10; i++) {
        int value = rand() % 100;
        manager.add_item(&container, value);
    }

    printf("Container after adding items:\n");
    print_container(&container);

    for (int i = 0; i < 5; i++) {
        int value = rand() % 100;
        manager.remove_item(&container, value);
    }

    printf("Container after removing items:\n");
    print_container(&container);

    return 0;
}