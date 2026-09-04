#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

void* Factory(void* data) {
    int* array = (int*)malloc(ARRAY_SIZE * sizeof(int));
    if (!array) return NULL;
    for (int i = 0; i < ARRAY_SIZE; ++i) {
        array[i] = rand() % 100;
    }
    return array;
}

void Process(void* data) {
    int* array = (int*)data;
    for (int i = 0; i < ARRAY_SIZE; ++i) {
        array[i] *= 2;
    }
}

void Destroy(void* data) {
    free(data);
}

void* FactoryMethod(void* context) {
    return Factory(context);
}

void* Command(void* context) {
    void* data = FactoryMethod(context);
    Process(data);
    Destroy(data);
    return NULL;
}

int main() {
    srand(time(NULL));
    void* result = Command(NULL);
    return 0;
}