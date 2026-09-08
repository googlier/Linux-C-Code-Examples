#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* SingletonGetInstance() {
    static void* instance = NULL;
    if (instance == NULL) {
        instance = malloc(sizeof(void*));
        printf("Singleton instance created\n");
    }
    return instance;
}

int main() {
    srand(time(NULL));

    void* instance1 = SingletonGetInstance();
    void* instance2 = SingletonGetInstance();

    if (instance1 == instance2) {
        printf("Both instances are the same\n");
    } else {
        printf("Different instances\n");
    }

    free(instance1);
    free(instance2);

    return 0;
}