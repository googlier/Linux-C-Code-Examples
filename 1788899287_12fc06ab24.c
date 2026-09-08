#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int value;
} Box;

typedef struct {
    Box boxes[SIZE];
    int count;
} BoxContainer;

BoxContainer createContainer() {
    BoxContainer container;
    container.count = 0;
    return container;
}

void addBox(BoxContainer *container, int value) {
    if (container->count < SIZE) {
        container->boxes[container->count].value = value;
        container->count++;
    }
}

int getBoxValue(BoxContainer *container, int index) {
    if (index >= 0 && index < container->count) {
        return container->boxes[index].value;
    }
    return -1;
}

void shuffleContainer(BoxContainer *container) {
    srand(time(NULL));
    for (int i = container->count - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        Box temp = container->boxes[i];
        container->boxes[i] = container->boxes[j];
        container->boxes[j] = temp;
    }
}

int main() {
    BoxContainer container = createContainer();
    addBox(&container, 10);
    addBox(&container, 20);
    addBox(&container, 30);
    addBox(&container, 40);
    addBox(&container, 50);

    shuffleContainer(&container);

    for (int i = 0; i < container.count; i++) {
        printf("Box %d: %d\n", i, getBoxValue(&container, i));
    }

    return 0;
}