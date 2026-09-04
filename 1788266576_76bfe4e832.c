#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

void* factory(int type) {
    if (type == 1) {
        return (void*)malloc(sizeof(int));
    } else if (type == 2) {
        return (void*)malloc(sizeof(double));
    } else {
        return NULL;
    }
}

void release(void* obj, int type) {
    if (type == 1) {
        free((int*)obj);
    } else if (type == 2) {
        free((double*)obj);
    }
}

int main() {
    srand(time(NULL));

    int* intObj = (int*)factory(1);
    double* doubleObj = (double*)factory(2);

    if (intObj && doubleObj) {
        *intObj = rand() % 100;
        *doubleObj = (double)rand() / RAND_MAX * 100;

        printf("Int Object: %d\n", *intObj);
        printf("Double Object: %f\n", *doubleObj);

        release(intObj, 1);
        release(doubleObj, 2);
    } else {
        printf("Memory allocation failed.\n");
    }

    return 0;
}