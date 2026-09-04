#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* Singleton(void* (*create)()) {
    static void* instance = NULL;
    if (instance == NULL) {
        instance = create();
    }
    return instance;
}

void* CreateObject() {
    int* obj = malloc(sizeof(int));
    *obj = rand() % 100;
    return obj;
}

int main() {
    srand(time(NULL));
    int* obj1 = (int*)Singleton(CreateObject);
    int* obj2 = (int*)Singleton(CreateObject);
    printf("Object1: %d\n", *obj1);
    printf("Object2: %d\n", *obj2);
    if (*obj1 == *obj2) {
        printf("Same instance\n");
    } else {
        printf("Different instances\n");
    }
    free(obj1);
    free(obj2);
    return 0;
}