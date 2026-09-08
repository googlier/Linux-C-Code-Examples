#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* FactoryMethod(int type) {
    if (type == 1) {
        return (void*)malloc(sizeof(int));
    } else if (type == 2) {
        return (void*)malloc(sizeof(char));
    } else {
        return (void*)malloc(sizeof(double));
    }
}

void* ConcreteProduct1() {
    return FactoryMethod(1);
}

void* ConcreteProduct2() {
    return FactoryMethod(2);
}

void* ConcreteProduct3() {
    return FactoryMethod(3);
}

void* Product() {
    int type = rand() % 3 + 1;
    if (type == 1) {
        return ConcreteProduct1();
    } else if (type == 2) {
        return ConcreteProduct2();
    } else {
        return ConcreteProduct3();
    }
}

int main() {
    srand(time(0));
    void* product = Product();
    if (product != NULL) {
        free(product);
    }
    return 0;
}