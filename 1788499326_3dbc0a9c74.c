#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* SingletonGetInstance(void);

typedef struct Singleton {
    int value;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance() {
    static Singleton instance = {42, NULL};
    if (instance.instance == NULL) {
        instance.instance = &instance;
    }
    return instance.instance;
}

int main() {
    srand(time(NULL));
    Singleton* singleton = getInstance();
    int* ptr = (int*)malloc(sizeof(int));
    *ptr = singleton->value;
    printf("Singleton value: %d\n", *ptr);
    free(ptr);
    return 0;
}