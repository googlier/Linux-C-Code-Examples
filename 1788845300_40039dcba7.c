#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* create_object(int type) {
    if (type == 1) {
        return malloc(sizeof(int));
    } else {
        return malloc(sizeof(double));
    }
}

void destroy_object(void* object) {
    free(object);
}

void* copy_object(void* object, int type) {
    if (type == 1) {
        int* new_object = (int*)malloc(sizeof(int));
        *new_object = *(int*)object;
        return new_object;
    } else {
        double* new_object = (double*)malloc(sizeof(double));
        *new_object = *(double*)object;
        return new_object;
    }
}

int main() {
    srand(time(NULL));
    int type = rand() % 2 + 1;
    void* object = create_object(type);

    void* copy = copy_object(object, type);

    printf("Original: %d\n", *(int*)object);
    printf("Copy: %d\n", *(int*)copy);

    destroy_object(object);
    destroy_object(copy);

    return 0;
}