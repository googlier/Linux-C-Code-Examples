#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int value;
} Box;

typedef struct {
    Box boxes[10];
    int count;
} BoxContainer;

BoxContainer* createContainer() {
    BoxContainer* container = (BoxContainer*)malloc(sizeof(BoxContainer));
    container->count = 0;
    return container;
}

void addBox(BoxContainer* container, Box box) {
    if (container->count < 10) {
        container->boxes[container->count] = box;
        container->count++;
    }
}

int searchBox(BoxContainer* container, int value) {
    for (int i = 0; i < container->count; i++) {
        if (container->boxes[i].value == value) {
            return i;
        }
    }
    return -1;
}

void destroyContainer(BoxContainer* container) {
    free(container);
}

int main() {
    srand(time(NULL));
    BoxContainer* container = createContainer();
    for (int i = 0; i < 5; i++) {
        Box box = {rand() % 100};
        addBox(container, box);
    }
    int searchValue = rand() % 100;
    int index = searchBox(container, searchValue);
    if (index != -1) {
        printf("Box with value %d found at index %d\n", searchValue, index);
    } else {
        printf("Box with value %d not found\n", searchValue);
    }
    destroyContainer(container);
    return 0;
}