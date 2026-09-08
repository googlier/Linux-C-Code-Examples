#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

void* FactoryMethod(int type);

int main() {
    srand(time(0));
    int type = rand() % 2;
    void* obj = FactoryMethod(type);
    if (type == 0) {
        int* intObj = (int*)obj;
        printf("Random integer: %d\n", *intObj);
        free(intObj);
    } else {
        double* doubleObj = (double*)obj;
        printf("Random double: %f\n", *doubleObj);
        free(doubleObj);
    }
    return 0;
}

void* FactoryMethod(int type) {
    if (type == 0) {
        int* intObj = (int*)malloc(sizeof(int));
        *intObj = rand() % MAX;
        return intObj;
    } else {
        double* doubleObj = (double*)malloc(sizeof(double));
        *doubleObj = ((double)rand() / RAND_MAX) * MAX;
        return doubleObj;
    }
}