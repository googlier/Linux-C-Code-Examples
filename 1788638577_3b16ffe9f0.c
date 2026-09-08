#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern
static int* instance = NULL;

int* getInstance() {
    if(instance == NULL) {
        instance = (int*)malloc(sizeof(int));
        *instance = rand() % 100;
    }
    return instance;
}

void freeInstance() {
    free(instance);
    instance = NULL;
}

// Factory design pattern
typedef int (*CreateFunc)();

CreateFunc createFuncs[] = {getInstance};
int funcCount = sizeof(createFuncs) / sizeof(createFuncs[0]);

int createRandomInstance() {
    srand(time(NULL));
    return createFuncs[rand() % funcCount]();
}

int main() {
    printf("Random instance value: %d\n", createRandomInstance());
    freeInstance();
    return 0;
}