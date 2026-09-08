#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

typedef struct {
    int value;
    int* array;
} Context;

void* SingletonGetInstance(Context* context) {
    static Context* instance = NULL;
    if (instance == NULL) {
        instance = context;
    }
    return instance;
}

void InitializeContext(Context* context) {
    context->value = rand() % 100;
    context->array = (int*)malloc(sizeof(int) * ARRAY_SIZE);
    for (int i = 0; i < ARRAY_SIZE; i++) {
        context->array[i] = rand() % 100;
    }
}

void PrintArray(Context* context) {
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", context->array[i]);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    Context context;
    InitializeContext(&context);
    SingletonGetInstance(&context);
    PrintArray(&context);
    free(context.array);
    return 0;
}