#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* SingletonGetInstance(void (*Constructor)(), int *Created);

int main() {
    srand(time(NULL));
    int instanceCreated;
    SingletonGetInstance(&initSingleton, &instanceCreated);
    return 0;
}

void initSingleton() {
    static int instance = 0;
    if (instance == 0) {
        printf("Singleton instance created\n");
        instance = 1;
    } else {
        printf("Singleton instance already created\n");
    }
}

void* SingletonGetInstance(void (*Constructor)(), int *Created) {
    static void* instance = NULL;
    if (instance == NULL) {
        instance = Constructor();
        *Created = 1;
    } else {
        *Created = 0;
    }
    return instance;
}