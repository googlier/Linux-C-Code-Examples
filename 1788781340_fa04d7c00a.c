#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* Singleton(void* (*creator)(), void* (*destructor)(), void* (*clone)()) {
    static void* instance = NULL;
    static void* (*creator_ptr)() = creator;
    static void* (*destructor_ptr)() = destructor;
    static void* (*clone_ptr)() = clone;

    if (instance == NULL) {
        instance = creator_ptr();
    }
    return instance;
}

typedef struct {
    int value;
} Data;

Data* DataCreate() {
    Data* data = (Data*)malloc(sizeof(Data));
    data->value = rand() % 100;
    return data;
}

void DataDestroy(Data* data) {
    free(data);
}

Data* DataClone(Data* data) {
    Data* clone = (Data*)malloc(sizeof(Data));
    clone->value = data->value;
    return clone;
}

int main() {
    srand(time(NULL));

    Data* data = (Data*)Singleton(DataCreate, DataDestroy, DataClone);
    printf("Data value: %d\n", data->value);

    return 0;
}