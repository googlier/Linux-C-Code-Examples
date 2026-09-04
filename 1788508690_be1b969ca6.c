#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

void* simple_factory(const char* type) {
    if (strcmp(type, "int") == 0) {
        return (void*)malloc(sizeof(int));
    } else if (strcmp(type, "float") == 0) {
        return (void*)malloc(sizeof(float));
    } else if (strcmp(type, "double") == 0) {
        return (void*)malloc(sizeof(double));
    }
    return NULL;
}

int main() {
    srand(time(0));
    int choice = rand() % 3;
    const char* types[] = {"int", "float", "double"};
    void* obj = simple_factory(types[choice]);

    if (obj != NULL) {
        if (choice == 0) {
            int* i = (int*)obj;
            *i = rand() % MAX;
            printf("Generated int: %d\n", *i);
        } else if (choice == 1) {
            float* f = (float*)obj;
            *f = (float)rand() / RAND_MAX * MAX;
            printf("Generated float: %f\n", *f);
        } else if (choice == 2) {
            double* d = (double*)obj;
            *d = (double)rand() / RAND_MAX * MAX;
            printf("Generated double: %lf\n", *d);
        }
        free(obj);
    }

    return 0;
}