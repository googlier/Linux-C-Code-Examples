#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

void* create_instance(int type) {
    if (type == 1) {
        int* instance = (int*)malloc(sizeof(int));
        *instance = rand() % MAX_NUM;
        return instance;
    } else if (type == 2) {
        char* instance = (char*)malloc(10 * sizeof(char));
        sprintf(instance, "Instance %d", rand() % 10);
        return instance;
    }
    return NULL;
}

void display_instance(void* instance, int type) {
    if (type == 1) {
        printf("Integer: %d\n", *(int*)instance);
    } else if (type == 2) {
        printf("String: %s\n", (char*)instance);
    }
}

void free_instance(void* instance, int type) {
    if (type == 1) {
        free(instance);
    } else if (type == 2) {
        free(instance);
    }
}

int main() {
    srand(time(NULL));

    void* instance1 = create_instance(1);
    void* instance2 = create_instance(2);

    display_instance(instance1, 1);
    display_instance(instance2, 2);

    free_instance(instance1, 1);
    free_instance(instance2, 2);

    return 0;
}