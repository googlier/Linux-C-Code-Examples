#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int value;
} Box;

typedef struct {
    Box *boxes;
    int size;
} Container;

Container* createContainer(int size) {
    Container *container = (Container*)malloc(sizeof(Container));
    container->boxes = (Box*)malloc(size * sizeof(Box));
    container->size = size;
    return container;
}

void fillContainer(Container *container, int max_value) {
    srand(time(NULL));
    for(int i = 0; i < container->size; i++) {
        container->boxes[i].value = rand() % (max_value + 1);
    }
}

void printContainer(Container *container) {
    for(int i = 0; i < container->size; i++) {
        printf("%d ", container->boxes[i].value);
    }
    printf("\n");
}

void shuffleContainer(Container *container) {
    srand(time(NULL));
    for(int i = container->size - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        Box temp = container->boxes[i];
        container->boxes[i] = container->boxes[j];
        container->boxes[j] = temp;
    }
}

int main() {
    Container *container = createContainer(10);
    fillContainer(container, 100);
    printContainer(container);
    shuffleContainer(container);
    printContainer(container);
    free(container->boxes);
    free(container);
    return 0;
}