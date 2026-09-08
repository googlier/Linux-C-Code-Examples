#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int value;
} Box;

typedef struct {
    Box** boxes;
    int size;
} BoxContainer;

BoxContainer* createContainer(int size) {
    BoxContainer* container = (BoxContainer*)malloc(sizeof(BoxContainer));
    container->size = size;
    container->boxes = (Box**)malloc(size * sizeof(Box*));
    for (int i = 0; i < size; i++) {
        container->boxes[i] = (Box*)malloc(sizeof(Box));
        container->boxes[i]->value = rand() % 100;
    }
    return container;
}

void shuffleBoxes(BoxContainer* container) {
    srand(time(NULL));
    for (int i = container->size - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        Box* temp = container->boxes[i];
        container->boxes[i] = container->boxes[j];
        container->boxes[j] = temp;
    }
}

int main() {
    BoxContainer* container = createContainer(10);
    shuffleBoxes(container);
    for (int i = 0; i < container->size; i++) {
        printf("Box %d: %d\n", i, container->boxes[i]->value);
    }
    for (int i = 0; i < container->size; i++) {
        free(container->boxes[i]);
    }
    free(container->boxes);
    free(container);
    return 0;
}