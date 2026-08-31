```c
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int value;
} Box;

Box* createBox(int value) {
    Box* box = (Box*)malloc(sizeof(Box));
    box->value = value;
    return box;
}

void destroyBox(Box* box) {
    free(box);
}

typedef struct {
    Box** boxes;
    int count;
} Container;

Container* createContainer() {
    Container* container = (Container*)malloc(sizeof(Container));
    container->boxes = (Box**)malloc(SIZE * sizeof(Box*));
    container->count = 0;
    return container;
}

void destroyContainer(Container* container) {
    for (int i = 0; i < container->count; i++) {
        destroyBox(container->boxes[i]);
    }
    free(container->boxes);
    free(container);
}

void addBox(Container* container, Box* box) {
    if (container->count < SIZE) {
        container->boxes[container->count++] = box;
    }
}

int main() {
    srand(time(0));
    Container* container = createContainer();
    for (int i = 0; i < 5; i++) {
        Box* box = createBox(rand() % 100);
        addBox(container, box);
    }
    destroyContainer(container);
    return 0;
}
```