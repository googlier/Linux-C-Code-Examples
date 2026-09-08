#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

// Singleton Pattern
typedef struct {
    int* data;
    int size;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    if (instance.data == NULL) {
        instance.data = (int*)malloc(ARRAY_SIZE * sizeof(int));
        instance.size = ARRAY_SIZE;
        for (int i = 0; i < ARRAY_SIZE; i++) {
            instance.data[i] = rand() % 100;
        }
    }
    return &instance;
}

// Strategy Pattern
typedef struct Strategy {
    void (*operation)(int* data, int size);
} Strategy;

void sumOperation(int* data, int size) {
    int sum = 0;
    for (int i = 0; i < size; i++) {
        sum += data[i];
    }
    printf("Sum: %d\n", sum);
}

void averageOperation(int* data, int size) {
    int sum = 0;
    for (int i = 0; i < size; i++) {
        sum += data[i];
    }
    printf("Average: %.2f\n", (float)sum / size);
}

// Context Pattern
typedef struct Context {
    Strategy* strategy;
    int* data;
    int size;
} Context;

void setStrategy(Context* context, Strategy* strategy) {
    context->strategy = strategy;
}

void executeStrategy(Context* context) {
    context->strategy->operation(context->data, context->size);
}

int main() {
    srand(time(NULL));

    Singleton* singleton = getInstance();
    int* data = singleton->data;
    int size = singleton->size;

    Strategy sumStrategy = {sumOperation};
    Strategy averageStrategy = {averageOperation};

    Context context;
    context.data = data;
    context.size = size;

    setStrategy(&context, &sumStrategy);
    executeStrategy(&context);

    setStrategy(&context, &averageStrategy);
    executeStrategy(&context);

    free(data);
    return 0;
}