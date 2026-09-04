#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 10

void* create_instance(int type) {
    if(type == 0) {
        int* instance = (int*)malloc(sizeof(int));
        *instance = rand() % MAX;
        return instance;
    } else if(type == 1) {
        char* instance = (char*)malloc(sizeof(char));
        *instance = 'A' + rand() % 26;
        return instance;
    } else {
        return NULL;
    }
}

void destroy_instance(void* instance, int type) {
    if(type == 0) {
        free(instance);
    } else if(type == 1) {
        free(instance);
    }
}

int main() {
    srand(time(NULL));

    void* instance1 = create_instance(0);
    void* instance2 = create_instance(1);

    printf("Instance 1: %d\n", *(int*)instance1);
    printf("Instance 2: %c\n", *(char*)instance2);

    destroy_instance(instance1, 0);
    destroy_instance(instance2, 1);

    return 0;
}