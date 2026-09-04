#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

// Factory Pattern
typedef struct {
    void (*create)();
} Factory;

void createInt() {
    int num = rand() % 100;
    printf("Generated integer: %d\n", num);
}

void createDouble() {
    double num = (double)rand() / RAND_MAX;
    printf("Generated double: %f\n", num);
}

Factory intFactory = {createInt};
Factory doubleFactory = {createDouble};

int main() {
    srand(time(NULL));
    Factory* factories[2] = {&intFactory, &doubleFactory};
    int choice = rand() % 2;

    factories[choice]->create();

    return 0;
}