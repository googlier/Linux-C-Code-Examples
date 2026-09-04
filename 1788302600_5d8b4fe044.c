#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* factory_method(int type) {
    if (type == 1) {
        return malloc(sizeof(int));
    } else if (type == 2) {
        return malloc(sizeof(float));
    } else {
        return NULL;
    }
}

void* simple_factory(int type) {
    void* product = factory_method(type);
    if (product != NULL) {
        memset(product, 0, type == 1 ? sizeof(int) : sizeof(float));
    }
    return product;
}

int main() {
    srand(time(NULL));

    int type = rand() % 3;
    void* product = simple_factory(type);

    if (product != NULL) {
        if (type == 1) {
            printf("Int product created: %d\n", *(int*)product);
        } else if (type == 2) {
            printf("Float product created: %f\n", *(float*)product);
        }
        free(product);
    } else {
        printf("Product creation failed\n");
    }

    return 0;
}