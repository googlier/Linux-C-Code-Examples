#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* CreateObject(int type) {
    switch (type) {
        case 1:
            return malloc(sizeof(int));
        case 2:
            return malloc(sizeof(char));
        default:
            return NULL;
    }
}

void DestroyObject(void* obj, int type) {
    switch (type) {
        case 1:
            free(obj);
            break;
        case 2:
            free(obj);
            break;
    }
}

int main() {
    srand(time(NULL));
    int type = rand() % 2 + 1;
    void* obj = CreateObject(type);
    if (obj) {
        printf("Object created successfully\n");
        DestroyObject(obj, type);
        printf("Object destroyed successfully\n");
    } else {
        printf("Failed to create object\n");
    }
    return 0;
}