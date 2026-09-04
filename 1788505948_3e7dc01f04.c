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

void* Factory(void* arg) {
    Data* d = (Data*)malloc(sizeof(Data));
    d->value = rand() % 100;
    return d;
}

void* Decorator(void* arg) {
    Data* originalData = (Data*)arg;
    Data* newData = (Data*)malloc(sizeof(Data));
    newData->value = originalData->value * 2;
    return newData;
}

void Display(void* arg) {
    Data* data = (Data*)arg;
    printf("Value: %d\n", data->value);
}

int main() {
    srand(time(NULL));
    Container container;
    container.size = 5;
    container.data = (Data*)malloc(container.size * sizeof(Data));

    for (int i = 0; i < container.size; i++) {
        container.data[i] = *(Data*)Factory((void*)&container.data[i]);
        container.data[i] = *(Data*)Decorator((void*)&container.data[i]);
        Display((void*)&container.data[i]);
    }

    free(container.data);
    return 0;
}