#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* create_instance(int type) {
    if (type == 1) {
        return malloc(sizeof(int));
    } else if (type == 2) {
        return malloc(sizeof(char));
    } else {
        return NULL;
    }
}

void destroy_instance(void* instance, int type) {
    if (instance != NULL) {
        if (type == 1) {
            free((int*)instance);
        } else if (type == 2) {
            free((char*)instance);
        }
    }
}

int main() {
    srand(time(NULL));
    int type = rand() % 2 + 1;
    void* instance = create_instance(type);
    if (instance != NULL) {
        printf("Instance created successfully\n");
        destroy_instance(instance, type);
        printf("Instance destroyed successfully\n");
    } else {
        printf("Failed to create instance\n");
    }
    return 0;
}