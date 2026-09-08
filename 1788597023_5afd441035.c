#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_SIZE 100

typedef struct {
    int value;
} Data;

typedef struct {
    Data* data;
    int size;
} Container;

typedef struct {
    void (*add)(Container*, Data*);
    void (*remove)(Container*, int);
    void (*print)(Container*);
} Strategy;

void strategy_add(Container* container, Data* data) {
    container->data[container->size++] = *data;
}

void strategy_remove(Container* container, int index) {
    if (index >= 0 && index < container->size) {
        for (int i = index; i < container->size - 1; i++) {
            container->data[i] = container->data[i + 1];
        }
        container->size--;
    }
}

void strategy_print(Container* container) {
    for (int i = 0; i < container->size; i++) {
        printf("%d ", container->data[i].value);
    }
    printf("\n");
}

Strategy* create_strategy() {
    Strategy* strategy = (Strategy*)malloc(sizeof(Strategy));
    strategy->add = strategy_add;
    strategy->remove = strategy_remove;
    strategy->print = strategy_print;
    return strategy;
}

void destroy_strategy(Strategy* strategy) {
    free(strategy);
}

int main() {
    srand(time(0));

    Container container = {NULL, 0};
    container.data = (Data*)malloc(MAX_SIZE * sizeof(Data));

    Strategy* strategy = create_strategy();

    for (int i = 0; i < 10; i++) {
        Data data = {rand() % 100};
        strategy->add(&container, &data);
    }

    strategy->print(&container);

    strategy->remove(&container, rand() % container.size);

    strategy->print(&container);

    destroy_strategy(strategy);
    free(container.data);

    return 0;
}