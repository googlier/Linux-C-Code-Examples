#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

typedef struct {
    int value;
} Data;

void* factory_method(const char* type, void* data) {
    if (strcmp(type, "simple") == 0) {
        return malloc(sizeof(Data));
    } else if (strcmp(type, "decorator") == 0) {
        return malloc(sizeof(Data));
    }
    return NULL;
}

void decorate(void* object, int value) {
    Data* data = (Data*)object;
    data->value += value;
}

int main() {
    srand(time(NULL));

    void* objects[ARRAY_SIZE];
    for (int i = 0; i < ARRAY_SIZE; i++) {
        objects[i] = factory_method(rand() % 2 ? "simple" : "decorator", NULL);
    }

    for (int i = 0; i < ARRAY_SIZE; i++) {
        decorate(objects[i], rand() % 100);
    }

    for (int i = 0; i < ARRAY_SIZE; i++) {
        Data* data = (Data*)objects[i];
        printf("Object %d: Value = %d\n", i, data->value);
        free(objects[i]);
    }

    return 0;
}