#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int array[SIZE];
} Container;

typedef struct {
    Container *container;
    int index;
} Iterator;

Iterator* createIterator(Container *container) {
    Iterator *iterator = (Iterator*)malloc(sizeof(Iterator));
    iterator->container = container;
    iterator->index = 0;
    return iterator;
}

int hasNext(Iterator *iterator) {
    return iterator->index < SIZE;
}

int next(Iterator *iterator) {
    return iterator->container->array[iterator->index++];
}

void shuffleArray(int array[], int size) {
    srand(time(0));
    for(int i = size - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int temp = array[i];
        array[i] = array[j];
        array[j] = temp;
    }
}

int main() {
    Container container = {{1, 2, 3, 4, 5, 6, 7, 8, 9, 10}};
    shuffleArray(container.array, SIZE);
    Iterator *iterator = createIterator(&container);

    while(hasNext(iterator)) {
        printf("%d ", next(iterator));
    }

    free(iterator);
    return 0;
}