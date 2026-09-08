#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int value;
} Node;

typedef struct {
    Node nodes[SIZE];
    int count;
} Container;

typedef struct {
    Container *container;
    int (*add)(Container*, int);
    int (*remove)(Container*, int);
    void (*display)(Container*);
} Strategy;

int addElement(Container* container, int value) {
    if (container->count < SIZE) {
        container->nodes[container->count].value = value;
        container->count++;
        return 1;
    }
    return 0;
}

int removeElement(Container* container, int value) {
    for (int i = 0; i < container->count; i++) {
        if (container->nodes[i].value == value) {
            for (int j = i; j < container->count - 1; j++) {
                container->nodes[j] = container->nodes[j + 1];
            }
            container->count--;
            return 1;
        }
    }
    return 0;
}

void displayContainer(Container* container) {
    printf("Container: ");
    for (int i = 0; i < container->count; i++) {
        printf("%d ", container->nodes[i].value);
    }
    printf("\n");
}

Strategy createStrategy() {
    Strategy strategy;
    strategy.container = (Container*)malloc(sizeof(Container));
    strategy.container->count = 0;
    strategy.addElement = addElement;
    strategy.removeElement = removeElement;
    strategy.displayContainer = displayContainer;
    return strategy;
}

void freeStrategy(Strategy* strategy) {
    free(strategy->container);
}

int main() {
    srand(time(0));
    Strategy strategy = createStrategy();
    for (int i = 0; i < 15; i++) {
        int value = rand() % 100;
        if (strategy.addElement(strategy.container, value)) {
            printf("Added: %d\n", value);
        } else {
            printf("Failed to add: %d\n", value);
        }
    }
    strategy.displayContainer(strategy.container);
    for (int i = 0; i < 10; i++) {
        int value = rand() % 100;
        if (strategy.removeElement(strategy.container, value)) {
            printf("Removed: %d\n", value);
        } else {
            printf("Failed to remove: %d\n", value);
        }
    }
    strategy.displayContainer(strategy.container);
    freeStrategy(&strategy);
    return 0;
}