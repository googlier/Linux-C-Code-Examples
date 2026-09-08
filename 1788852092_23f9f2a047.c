#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* create_instance(int type) {
    void* instance;
    if (type == 1) {
        instance = malloc(sizeof(int));
        * (int*)instance = 42;
    } else if (type == 2) {
        instance = malloc(sizeof(char));
        * (char*)instance = 'X';
    } else {
        instance = NULL;
    }
    return instance;
}

void destroy_instance(void* instance) {
    if (instance != NULL) {
        free(instance);
    }
}

int main() {
    srand(time(NULL));
    int type = rand() % 3 + 1;
    void* instance = create_instance(type);

    if (instance != NULL) {
        if (type == 1) {
            printf("Integer value: %d\n", *(int*)instance);
        } else if (type == 2) {
            printf("Character value: %c\n", *(char*)instance);
        }
        destroy_instance(instance);
    } else {
        printf("Invalid type\n");
    }

    return 0;
}