#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* strategy(void* data) {
    int* value = (int*)data;
    *value = *value * 2;
    return NULL;
}

void* context(void* (*strategy_func)(void*), void* data) {
    strategy_func(data);
    return NULL;
}

int main() {
    srand(time(0));
    int value = rand() % 100;
    context(strategy, &value);
    printf("Result: %d\n", value);
    return 0;
}