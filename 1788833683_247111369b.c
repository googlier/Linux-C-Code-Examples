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
    srand(time(0));
    int num = rand() % 100;
    void* instance = SingletonGetInstance();
    printf("Random Number: %d\nInstance: %p\n", num, instance);
    return 0;
}