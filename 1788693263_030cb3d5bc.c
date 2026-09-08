#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int value;
} Data;

typedef struct {
    Data* data;
    int size;
} Container;

typedef struct {
    Container container;
    void (*add)(Container*, Data*);
} Strategy;

void strategy_add(Strategy* strategy, Container* container, Data* data) {
    if (container->size >= 10) return;
    container->data[container->size] = *data;
    container->size++;
}

void strategy_init(Strategy* strategy) {
    strategy->container.data = (Data*)malloc(10 * sizeof(Data));
    strategy->container.size = 0;
    strategy->add = strategy_add;
}

void strategy_free(Strategy* strategy) {
    free(strategy->container.data);
}

int main() {
    Strategy strategy;
    strategy_init(&strategy);

    for (int i = 0; i < 15; i++) {
        Data data;
        data.value = i;
        strategy.add(&strategy, &strategy.container, &data);
    }

    printf("Size: %d\n", strategy.container.size);

    strategy_free(&strategy);

    return 0;
}