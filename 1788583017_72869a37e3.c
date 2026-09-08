#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int value;
} Data;

typedef struct {
    Data* data;
    int size;
} Container;

Container* create_container(int size) {
    Container* container = (Container*)malloc(sizeof(Container));
    container->data = (Data*)malloc(size * sizeof(Data));
    container->size = size;
    return container;
}

void free_container(Container* container) {
    free(container->data);
    free(container);
}

void add_data(Container* container, int value) {
    if (container->size > 0) {
        container->data[container->size - 1].value = value;
        container->size--;
    }
}

int get_data(Container* container) {
    if (container->size < container->size) {
        return container->data[container->size++].value;
    } else {
        return -1; // Error: Container is empty
    }
}

int main() {
    srand(time(NULL));

    Container* container = create_container(10);
    for (int i = 0; i < 10; i++) {
        add_data(container, rand() % 100);
    }

    for (int i = 0; i < 10; i++) {
        printf("Data: %d\n", get_data(container));
    }

    free_container(container);
    return 0;
}