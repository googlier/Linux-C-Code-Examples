#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int value;
} Data;

typedef struct {
    Data *data;
    int size;
} Container;

void* factory_create(const char* type) {
    if (strcmp(type, "container") == 0) {
        Container *container = (Container*)malloc(sizeof(Container));
        container->data = NULL;
        container->size = 0;
        return container;
    }
    return NULL;
}

void factory_destroy(void* object, const char* type) {
    if (strcmp(type, "container") == 0) {
        Container *container = (Container*)object;
        if (container->data != NULL) {
            free(container->data);
        }
        free(container);
    }
}

void container_add(Container *container, int value) {
    container->data = realloc(container->data, (container->size + 1) * sizeof(Data));
    container->data[container->size].value = value;
    container->size++;
}

int container_get_value(Container *container, int index) {
    if (index >= 0 && index < container->size) {
        return container->data[index].value;
    }
    return -1;
}

int main() {
    srand(time(NULL));

    Container *container = (Container*)factory_create("container");
    for (int i = 0; i < 10; i++) {
        container_add(container, rand() % 100);
    }

    printf("Container values: ");
    for (int i = 0; i < container->size; i++) {
        printf("%d ", container_get_value(container, i));
    }
    printf("\n");

    factory_destroy(container, "container");
    return 0;
}