#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* create_object(int type) {
    if (type == 1) {
        return malloc(sizeof(int));
    } else if (type == 2) {
        return malloc(sizeof(double));
    }
    return NULL;
}

void destroy_object(void* obj, int type) {
    if (type == 1) {
        free(obj);
    } else if (type == 2) {
        free(obj);
    }
}

int main() {
    srand(time(NULL));
    int type = rand() % 2 + 1;
    void* obj = create_object(type);
    if (obj != NULL) {
        if (type == 1) {
            int* int_obj = (int*)obj;
            *int_obj = rand() % 100;
            printf("Created int object with value: %d\n", *int_obj);
        } else if (type == 2) {
            double* double_obj = (double*)obj;
            *double_obj = (double)rand() / RAND_MAX;
            printf("Created double object with value: %f\n", *double_obj);
        }
        destroy_object(obj, type);
    }
    return 0;
}