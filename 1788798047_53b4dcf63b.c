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

void FreeSingletonInstance(void* instance) {
    free(instance);
}

int main() {
    srand(time(NULL));

    void* instance1 = SingletonGetInstance();
    void* instance2 = SingletonGetInstance();

    if (instance1 == instance2) {
        printf("Singleton works\n");
    } else {
        printf("Singleton failed\n");
    }

    FreeSingletonInstance(instance1);

    return 0;
}