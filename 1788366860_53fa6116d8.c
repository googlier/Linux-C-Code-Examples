#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* SingletonGetInstance() {
    static void* instance = NULL;
    if (instance == NULL) {
        instance = malloc(sizeof(void*));
    }
    return instance;
}

int main() {
    srand(time(NULL));
    int* singletonInstance1 = (int*)SingletonGetInstance();
    int* singletonInstance2 = (int*)SingletonGetInstance();

    if (singletonInstance1 == singletonInstance2) {
        printf("Singleton pattern works\n");
    } else {
        printf("Singleton pattern fails\n");
    }

    free(singletonInstance1);
    free(singletonInstance2);

    return 0;
}