#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* factory_method(int type) {
    void* product = NULL;
    if (type == 1) {
        product = malloc(sizeof(int));
        *((int*)product) = 10;
    } else if (type == 2) {
        product = malloc(sizeof(int));
        *((int*)product) = 20;
    }
    return product;
}

void* factory(int type) {
    return factory_method(type);
}

int main() {
    srand(time(0));
    int type = rand() % 2 + 1;
    void* product = factory(type);
    printf("Product: %d\n", *((int*)product));
    free(product);
    return 0;
}