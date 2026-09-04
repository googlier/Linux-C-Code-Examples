#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* create_object(char type) {
    if (type == 'S') {
        return malloc(sizeof(int));
    } else if (type == 'D') {
        return malloc(sizeof(double));
    } else {
        return NULL;
    }
}

void destroy_object(void* obj, char type) {
    if (type == 'S') {
        free(obj);
    } else if (type == 'D') {
        free(obj);
    }
}

void* apply_strategy(void* obj, char type) {
    if (type == 'S') {
        int* int_obj = (int*)obj;
        *int_obj = *int_obj + 10;
        return obj;
    } else if (type == 'D') {
        double* double_obj = (double*)obj;
        *double_obj = *double_obj * 2.0;
        return obj;
    } else {
        return NULL;
    }
}

int main() {
    srand(time(NULL));

    char type = rand() % 2 == 0 ? 'S' : 'D';

    void* obj = create_object(type);

    if (obj != NULL) {
        obj = apply_strategy(obj, type);
        if (type == 'S') {
            int* int_obj = (int*)obj;
            printf("Object value: %d\n", *int_obj);
        } else if (type == 'D') {
            double* double_obj = (double*)obj;
            printf("Object value: %f\n", *double_obj);
        }
        destroy_object(obj, type);
    }

    return 0;
}