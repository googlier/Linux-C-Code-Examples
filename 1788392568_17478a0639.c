#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* SingletonGetInstance(void (*createInstance)(void), int (*isCreated)(void)) {
    static void* instance = NULL;
    if (isCreated() == 0) {
        instance = createInstance();
    }
    return instance;
}

void CreateSingletonInstance(void) {
    printf("Singleton instance created\n");
}

int CheckSingletonInstanceCreated(void) {
    static int created = 0;
    if (created == 0) {
        created = 1;
        return 0;
    }
    return 1;
}

int main() {
    srand(time(0));
    int instanceCount = 0;

    void* instance = SingletonGetInstance(CreateSingletonInstance, CheckSingletonInstanceCreated);

    for (int i = 0; i < 5; i++) {
        void* newInstance = SingletonGetInstance(CreateSingletonInstance, CheckSingletonInstanceCreated);
        if (instance == newInstance) {
            instanceCount++;
        }
    }

    printf("Singleton instance reused %d times\n", instanceCount);

    return 0;
}