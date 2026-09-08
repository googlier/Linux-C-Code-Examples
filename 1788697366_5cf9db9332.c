#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* SingletonGetInstance(void (*createInstance)(void)) {
    static void* instance = NULL;
    if (instance == NULL) {
        instance = createInstance();
    }
    return instance;
}

void CreateMySingletonInstance(void) {
    printf("Singleton instance created\n");
}

int main() {
    srand(time(NULL));
    void* instance = SingletonGetInstance(&CreateMySingletonInstance);
    instance = SingletonGetInstance(&CreateMySingletonInstance);
    return 0;
}