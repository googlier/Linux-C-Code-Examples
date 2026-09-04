#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100

void* factory_method(int type);
void* product_a();
void* product_b();

int main() {
    srand(time(0));

    void* product = factory_method(rand() % 2);

    if (product) {
        printf("Product created successfully\n");
    } else {
        printf("Failed to create product\n");
    }

    return 0;
}

void* factory_method(int type) {
    if (type == 0) {
        return product_a();
    } else if (type == 1) {
        return product_b();
    }
    return NULL;
}

void* product_a() {
    int* data = (int*)malloc(sizeof(int) * SIZE);
    for (int i = 0; i < SIZE; i++) {
        data[i] = rand() % 100;
    }
    return data;
}

void* product_b() {
    float* data = (float*)malloc(sizeof(float) * SIZE);
    for (int i = 0; i < SIZE; i++) {
        data[i] = (float)(rand() % 100) / 10.0;
    }
    return data;
}