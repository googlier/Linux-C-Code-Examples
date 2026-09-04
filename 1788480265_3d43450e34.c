#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* create_object(int type) {
    if (type == 0) {
        return malloc(sizeof(int));
    } else {
        return malloc(sizeof(double));
    }
}

void destroy_object(void* obj, int type) {
    if (type == 0) {
        free(obj);
    } else {
        free(obj);
    }
}

void* clone_object(void* obj, int type) {
    void* new_obj = create_object(type);
    if (type == 0) {
        int* int_obj = (int*)obj;
        int* new_int_obj = (int*)new_obj;
        *new_int_obj = *int_obj;
    } else {
        double* double_obj = (double*)obj;
        double* new_double_obj = (double*)new_obj;
        *new_double_obj = *double_obj;
    }
    return new_obj;
}

int main() {
    srand(time(NULL));

    int type = rand() % 2;
    void* obj = create_object(type);
    void* cloned_obj = clone_object(obj, type);

    if (type == 0) {
        int* int_obj = (int*)obj;
        int* cloned_int_obj = (int*)cloned_obj;
        *int_obj = rand() % 100;
        printf("Original: %d\n", *int_obj);
        printf("Cloned: %d\n", *cloned_int_obj);
    } else {
        double* double_obj = (double*)obj;
        double* cloned_double_obj = (double*)cloned_obj;
        *double_obj = (double)rand() / RAND_MAX * 100;
        printf("Original: %f\n", *double_obj);
        printf("Cloned: %f\n", *cloned_double_obj);
    }

    destroy_object(obj, type);
    destroy_object(cloned_obj, type);

    return 0;
}