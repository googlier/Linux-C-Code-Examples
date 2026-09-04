#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* factory_method(int type) {
    if (type == 1) {
        return (void*)malloc(sizeof(int));
    } else if (type == 2) {
        return (void*)malloc(sizeof(float));
    } else {
        return NULL;
    }
}

void* decorator(void* obj, int type) {
    if (type == 1) {
        int* casted_obj = (int*)obj;
        *casted_obj += 10;
    } else if (type == 2) {
        float* casted_obj = (float*)obj;
        *casted_obj *= 2.0;
    }
    return obj;
}

int main() {
    srand(time(NULL));

    int type = rand() % 3 + 1;
    void* obj = factory_method(type);

    if (obj != NULL) {
        obj = decorator(obj, type);

        if (type == 1) {
            int* casted_obj = (int*)obj;
            printf("Result: %d\n", *casted_obj);
        } else if (type == 2) {
            float* casted_obj = (float*)obj;
            printf("Result: %.2f\n", *casted_obj);
        }

        free(obj);
    }

    return 0;
}