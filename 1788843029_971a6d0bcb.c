#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int data[SIZE];
    int count;
} Container;

Container* createContainer() {
    Container* container = (Container*)malloc(sizeof(Container));
    container->count = 0;
    return container;
}

void addElement(Container* container, int value) {
    if (container->count < SIZE) {
        container->data[container->count++] = value;
    }
}

int removeElement(Container* container) {
    if (container->count > 0) {
        return container->data[--container->count];
    }
    return -1;
}

void printContainer(Container* container) {
    printf("Container elements: ");
    for (int i = 0; i < container->count; i++) {
        printf("%d ", container->data[i]);
    }
    printf("\n");
}

int main() {
    srand(time(0));
    Container* container = createContainer();
    for (int i = 0; i < 5; i++) {
        addElement(container, rand() % 100);
    }
    printContainer(container);
    while (container->count > 0) {
        printf("Removed: %d\n", removeElement(container));
    }
    free(container);
    return 0;
}