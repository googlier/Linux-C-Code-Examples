#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int value;
} Box;

typedef struct {
    Box *box;
    int size;
} BoxContainer;

BoxContainer* createContainer(int size) {
    BoxContainer *container = (BoxContainer*)malloc(sizeof(BoxContainer));
    container->box = (Box*)malloc(size * sizeof(Box));
    container->size = size;
    srand(time(0));
    for (int i = 0; i < size; i++) {
        container->box[i].value = rand() % 100;
    }
    return container;
}

void shuffle(BoxContainer *container) {
    for (int i = container->size - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        Box temp = container->box[i];
        container->box[i] = container->box[j];
        container->box[j] = temp;
    }
}

int main() {
    int size = 10;
    BoxContainer *container = createContainer(size);
    shuffle(container);
    printf("Shuffled container: ");
    for (int i = 0; i < size; i++) {
        printf("%d ", container->box[i].value);
    }
    printf("\n");
    free(container->box);
    free(container);
    return 0;
}