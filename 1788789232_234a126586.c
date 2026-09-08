#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* factory_method(int type) {
    if (type == 0) {
        return malloc(sizeof(int));
    } else {
        return malloc(sizeof(float));
    }
}

void* prototype_method(void* original, int type) {
    if (type == 0) {
        int* new_int = (int*)malloc(sizeof(int));
        *new_int = *(int*)original;
        return new_int;
    } else {
        float* new_float = (float*)malloc(sizeof(float));
        *new_float = *(float*)original;
        return new_float;
    }
}

int main() {
    srand(time(0));

    int type = rand() % 2;

    void* object = factory_method(type);

    if (type == 0) {
        int* obj = (int*)object;
        *obj = rand() % 100;
        printf("Original Int: %d\n", *obj);

        void* clone = prototype_method(object, type);
        int* clone_obj = (int*)clone;
        printf("Cloned Int: %d\n", *clone_obj);

        free(clone);
    } else {
        float* obj = (float*)object;
        *obj = (float)(rand() % 100) / 100.0;
        printf("Original Float: %f\n", *obj);

        void* clone = prototype_method(object, type);
        float* clone_obj = (float*)clone;
        printf("Cloned Float: %f\n", *clone_obj);

        free(clone);
    }

    free(object);

    return 0;
}