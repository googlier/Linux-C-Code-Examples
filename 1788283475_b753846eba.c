#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* SingletonCreate(void) {
    static void* instance = NULL;
    if (instance == NULL) {
        instance = malloc(sizeof(void*));
    }
    return instance;
}

void SingletonDestroy(void) {
    free(SingletonCreate());
    SingletonCreate() = NULL;
}

int main() {
    srand(time(NULL));

    void* instance1 = SingletonCreate();
    void* instance2 = SingletonCreate();

    if (instance1 == instance2) {
        printf("Singleton instance created successfully\n");
        SingletonDestroy();
    } else {
        printf("Singleton instance creation failed\n");
    }

    return 0;
}