#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

void* factory(int type) {
    if (type == 0) {
        int* num = (int*)malloc(sizeof(int));
        *num = rand() % MAX;
        return (void*)num;
    } else if (type == 1) {
        double* value = (double*)malloc(sizeof(double));
        *value = (double)rand() / RAND_MAX * MAX;
        return (void*)value;
    }
    return NULL;
}

void use_product(void* product, int type) {
    if (type == 0) {
        int* num = (int*)product;
        printf("Integer product: %d\n", *num);
    } else if (type == 1) {
        double* value = (double*)product;
        printf("Double product: %f\n", *value);
    }
}

int main() {
    srand(time(NULL));
    int type = rand() % 2;
    void* product = factory(type);
    use_product(product, type);
    free(product);
    return 0;
}