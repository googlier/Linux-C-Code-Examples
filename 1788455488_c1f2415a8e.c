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

void* FactoryMethod(int type) {
    if (type == 0) {
        Container* container = (Container*)malloc(sizeof(Container));
        container->data = (Data*)malloc(sizeof(Data));
        container->size = 1;
        return (void*)container;
    } else {
        // Implement other types if needed
        return NULL;
    }
}

void* PrototypeMethod(void* prototype) {
    if (prototype != NULL) {
        Container* original = (Container*)prototype;
        Container* copy = (Container*)malloc(sizeof(Container));
        copy->data = (Data*)malloc(sizeof(Data));
        copy->size = original->size;
        copy->data->value = original->data->value;
        return (void*)copy;
    } else {
        return NULL;
    }
}

int main() {
    srand(time(NULL));

    Container* original = (Container*)FactoryMethod(0);
    original->data->value = rand() % 100;

    Container* copy = (Container*)PrototypeMethod(original);

    printf("Original value: %d\n", original->data->value);
    printf("Copy value: %d\n", copy->data->value);

    free(original->data);
    free(original);
    free(copy->data);
    free(copy);

    return 0;
}