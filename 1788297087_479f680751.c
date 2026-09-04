#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* create_object(int type) {
    if (type == 1) {
        return (void*)malloc(sizeof(int));
    } else if (type == 2) {
        return (void*)malloc(sizeof(char));
    } else {
        return (void*)malloc(sizeof(double));
    }
}

void destroy_object(void* object, int type) {
    if (type == 1) {
        free((int*)object);
    } else if (type == 2) {
        free((char*)object);
    } else {
        free((double*)object);
    }
}

int main() {
    srand(time(NULL));
    int type = rand() % 3 + 1;
    void* object = create_object(type);

    if (type == 1) {
        int* int_obj = (int*)object;
        *int_obj = rand() % 100;
        printf("Integer value: %d\n", *int_obj);
    } else if (type == 2) {
        char* char_obj = (char*)object;
        *char_obj = 'A' + rand() % 26;
        printf("Character value: %c\n", *char_obj);
    } else {
        double* double_obj = (double*)object;
        *double_obj = (double)rand() / RAND_MAX;
        printf("Double value: %f\n", *double_obj);
    }

    destroy_object(object, type);
    return 0;
}