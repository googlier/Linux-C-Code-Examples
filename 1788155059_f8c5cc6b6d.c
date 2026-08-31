#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* SingletonGetInstance(void (*initFunc)()) {
    static void* instance = NULL;
    if (instance == NULL) {
        instance = initFunc();
    }
    return instance;
}

void SingletonInit() {
    printf("Singleton instance created\n");
}

int main() {
    srand(time(NULL));
    int* singleton = SingletonGetInstance(SingletonInit);
    singleton = SingletonGetInstance(SingletonInit);
    return 0;
}