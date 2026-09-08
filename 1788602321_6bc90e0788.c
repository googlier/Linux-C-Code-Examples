#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

void* factoryMethod(int type) {
    if (type == 1) {
        return malloc(sizeof(int));
    } else if (type == 2) {
        return malloc(sizeof(float));
    } else {
        return NULL;
    }
}

void* productMethod(void* product, int type) {
    if (type == 1) {
        int* p = (int*)product;
        *p = rand() % 100;
        return product;
    } else if (type == 2) {
        float* p = (float*)product;
        *p = (float)(rand() % 100) / 100.0;
        return product;
    } else {
        return NULL;
    }
}

void* prototypeMethod(void* prototype, int type) {
    if (type == 1) {
        int* newProduct = (int*)factoryMethod(1);
        *newProduct = *(int*)prototype;
        return newProduct;
    } else if (type == 2) {
        float* newProduct = (float*)factoryMethod(2);
        *newProduct = *(float*)prototype;
        return newProduct;
    } else {
        return NULL;
    }
}

int main() {
    srand(time(NULL));

    int* prototypeInt = (int*)factoryMethod(1);
    *prototypeInt = 42;
    int* productInt = (int*)prototypeMethod(prototypeInt, 1);
    printf("Int Product: %d\n", *productInt);

    float* prototypeFloat = (float*)factoryMethod(2);
    *prototypeFloat = 3.14;
    float* productFloat = (float*)prototypeMethod(prototypeFloat, 2);
    printf("Float Product: %f\n", *productFloat);

    free(prototypeInt);
    free(productInt);
    free(prototypeFloat);
    free(productFloat);

    return 0;
}