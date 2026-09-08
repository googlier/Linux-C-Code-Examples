#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* create_object(int type) {
    switch(type) {
        case 1:
            return malloc(sizeof(int));
        case 2:
            return malloc(sizeof(float));
        default:
            return NULL;
    }
}

void destroy_object(void* object, int type) {
    switch(type) {
        case 1:
            free(object);
            break;
        case 2:
            free(object);
            break;
    }
}

int main() {
    srand(time(NULL));
    int type = rand() % 2 + 1;
    void* obj = create_object(type);
    
    if (obj == NULL) {
        printf("Failed to create object\n");
        return 1;
    }
    
    if (type == 1) {
        int* int_obj = (int*)obj;
        *int_obj = rand() % 100;
        printf("Integer value: %d\n", *int_obj);
    } else {
        float* float_obj = (float*)obj;
        *float_obj = (float)rand() / RAND_MAX * 100.0;
        printf("Float value: %.2f\n", *float_obj);
    }
    
    destroy_object(obj, type);
    return 0;
}