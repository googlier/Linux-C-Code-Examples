#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

typedef struct {
    int data[MAX_NUM];
    int size;
} Container;

typedef struct {
    void (*add)(Container*, int);
    void (*remove)(Container*, int);
} Strategy;

void add_first(Container* container, int value) {
    if (container->size >= MAX_NUM) {
        printf("Container is full\n");
        return;
    }
    for (int i = container->size; i > 0; i--) {
        container->data[i] = container->data[i - 1];
    }
    container->data[0] = value;
    container->size++;
}

void remove_first(Container* container) {
    if (container->size == 0) {
        printf("Container is empty\n");
        return;
    }
    for (int i = 0; i < container->size - 1; i++) {
        container->data[i] = container->data[i + 1];
    }
    container->size--;
}

void add_last(Container* container, int value) {
    if (container->size >= MAX_NUM) {
        printf("Container is full\n");
        return;
    }
    container->data[container->size] = value;
    container->size++;
}

void remove_last(Container* container) {
    if (container->size == 0) {
        printf("Container is empty\n");
        return;
    }
    container->size--;
}

Strategy first_in_first_out = {add_first, remove_first};
Strategy last_in_first_out = {add_last, remove_last};

void execute_strategy(Strategy* strategy, Container* container, int value, int action) {
    if (action == 0) {
        strategy->add(container, value);
    } else {
        strategy->remove(container);
    }
}

int main() {
    srand(time(0));
    Container container = {0};
    Strategy* strategy = &first_in_first_out;

    for (int i = 0; i < 10; i++) {
        execute_strategy(strategy, &container, rand() % 100, rand() % 2);
        printf("Container size: %d\n", container.size);
    }

    strategy = &last_in_first_out;
    for (int i = 0; i < 10; i++) {
        execute_strategy(strategy, &container, rand() % 100, rand() % 2);
        printf("Container size: %d\n", container.size);
    }

    return 0;
}