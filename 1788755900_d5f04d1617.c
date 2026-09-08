#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* factory_create(int type) {
    if (type == 1) {
        return malloc(sizeof(int));
    } else if (type == 2) {
        return malloc(sizeof(float));
    }
    return NULL;
}

void factory_destroy(void* obj, int type) {
    if (type == 1) {
        free(obj);
    } else if (type == 2) {
        free(obj);
    }
}

int main() {
    srand(time(NULL));

    int obj_type = rand() % 2 + 1;
    void* obj = factory_create(obj_type);

    if (obj != NULL) {
        if (obj_type == 1) {
            int* int_obj = (int*)obj;
            *int_obj = rand() % 100;
            printf("Integer value: %d\n", *int_obj);
        } else if (obj_type == 2) {
            float* float_obj = (float*)obj;
            *float_obj = (float)rand() / RAND_MAX * 100.0;
            printf("Float value: %f\n", *float_obj);
        }
        factory_destroy(obj, obj_type);
    }

    return 0;
}