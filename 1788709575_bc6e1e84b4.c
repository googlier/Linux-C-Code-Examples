#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* (*strategy[2])(int);
int (*factory(int))(int);

int strategy1(int x) { return x * x; }
int strategy2(int x) { return x + 10; }

void* get_strategy(int type) {
    return (type == 0) ? (void*)strategy1 : (void*)strategy2;
}

int create_factory(int type) {
    return (int)factory;
}

int main() {
    srand(time(NULL));

    int type = rand() % 2;
    strategy[0] = (int (*)(int))get_strategy(type);
    factory = (int (*)(int))create_factory(type);

    int input = rand() % 100;
    int result = strategy[0](input);

    printf("Input: %d, Result: %d\n", input, result);

    return 0;
}