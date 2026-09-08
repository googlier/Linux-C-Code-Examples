#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int value;
    int* array;
} Context;

void* create_context(int* array) {
    Context* ctx = malloc(sizeof(Context));
    ctx->value = 0;
    ctx->array = array;
    return ctx;
}

void destroy_context(void* ctx) {
    free(((Context*)ctx)->array);
    free(ctx);
}

void* factory_method(void* context) {
    int* array = malloc(ARRAY_SIZE * sizeof(int));
    for (int i = 0; i < ARRAY_SIZE; i++) {
        array[i] = rand() % 100;
    }
    return create_context(array);
}

void strategy(Context* ctx, int target) {
    for (int i = 0; i < ARRAY_SIZE; i++) {
        if (ctx->array[i] == target) {
            ctx->value = i;
            return;
        }
    }
    ctx->value = -1;
}

int main() {
    srand(time(0));
    Context* ctx = factory_method(NULL);
    int target = rand() % 100;
    strategy(ctx, target);
    printf("Target %d found at index %d\n", target, ctx->value);
    destroy_context(ctx);
    return 0;
}