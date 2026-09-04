#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int value;
} Box;

typedef struct {
    Box *box;
    int size;
    int capacity;
} BoxContainer;

void initContainer(BoxContainer *container, int capacity) {
    container->capacity = capacity;
    container->size = 0;
    container->box = (Box *)malloc(capacity * sizeof(Box));
}

void addBox(BoxContainer *container, int value) {
    if (container->size < container->capacity) {
        container->box[container->size].value = value;
        container->size++;
    } else {
        printf("Container is full\n");
    }
}

void printBoxes(BoxContainer *container) {
    for (int i = 0; i < container->size; i++) {
        printf("%d ", container->box[i].value);
    }
    printf("\n");
}

int main() {
    srand(time(0));

    BoxContainer container;
    initContainer(&container, 5);

    for (int i = 0; i < 10; i++) {
        addBox(&container, rand() % 100);
    }

    printBoxes(&container);

    free(container.box);

    return 0;
}