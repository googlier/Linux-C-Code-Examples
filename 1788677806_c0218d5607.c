#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int value;
} Box;

typedef struct {
    Box *boxes[10];
    int count;
} Container;

void fillContainer(Container *container) {
    srand(time(NULL));
    for (int i = 0; i < 10; i++) {
        container->boxes[i] = (Box *)malloc(sizeof(Box));
        container->boxes[i]->value = rand() % 100;
        container->count++;
    }
}

int sumValues(Container *container) {
    int sum = 0;
    for (int i = 0; i < container->count; i++) {
        sum += container->boxes[i]->value;
    }
    return sum;
}

void cleanUp(Container *container) {
    for (int i = 0; i < container->count; i++) {
        free(container->boxes[i]);
    }
    container->count = 0;
}

int main() {
    Container myContainer;
    fillContainer(&myContainer);
    int total = sumValues(&myContainer);
    printf("Total value: %d\n", total);
    cleanUp(&myContainer);
    return 0;
}