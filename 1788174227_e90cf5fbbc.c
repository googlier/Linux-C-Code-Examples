#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* CreateInstance(int type) {
    void* instance = NULL;
    switch(type) {
        case 1:
            instance = malloc(sizeof(int));
            *(int*)instance = 42;
            break;
        case 2:
            instance = malloc(sizeof(char));
            *(char*)instance = 'A';
            break;
        default:
            printf("Invalid type\n");
            break;
    }
    return instance;
}

void DestroyInstance(void* instance, int type) {
    switch(type) {
        case 1:
            free(instance);
            break;
        case 2:
            free(instance);
            break;
        default:
            printf("Invalid type\n");
            break;
    }
}

int main() {
    srand(time(NULL));
    int type = rand() % 2 + 1;
    void* instance = CreateInstance(type);
    if(instance) {
        if(type == 1) {
            printf("Integer value: %d\n", *(int*)instance);
        } else if(type == 2) {
            printf("Character value: %c\n", *(char*)instance);
        }
        DestroyInstance(instance, type);
    }
    return 0;
}