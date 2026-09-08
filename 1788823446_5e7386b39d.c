#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

void* SingletonGetInstance() {
    static void* instance = NULL;
    if (instance == NULL) {
        instance = malloc(sizeof(void*));
        *instance = (void*)rand();
    }
    return instance;
}

int main() {
    srand(time(0));

    void* instance1 = SingletonGetInstance();
    void* instance2 = SingletonGetInstance();

    if (instance1 == instance2) {
        printf("Singleton works! Both instances are the same.\n");
    } else {
        printf("Singleton failed! Instances are different.\n");
    }

    free(instance1);
    free(instance2);

    return 0;
}