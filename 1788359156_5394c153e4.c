#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* Singleton_GetInstance() {
    static void* instance = NULL;
    if (instance == NULL) {
        instance = malloc(sizeof(void*));
    }
    return instance;
}

int main() {
    srand(time(NULL));
    void* instance1 = Singleton_GetInstance();
    void* instance2 = Singleton_GetInstance();
    if (instance1 == instance2) {
        printf("Singleton pattern is working correctly.\n");
    } else {
        printf("Singleton pattern is not working correctly.\n");
    }
    return 0;
}