#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define SingletonClass(name) \
    typedef struct _##name { \
        int value; \
    } name; \
    name* name##_getInstance() { \
        static name* instance = NULL; \
        if (instance == NULL) { \
            instance = (name*)malloc(sizeof(name)); \
            instance->value = 0; \
        } \
        return instance; \
    }

SingletonClass(MySingleton)

int main() {
    srand(time(NULL));
    MySingleton* instance = MySingletonGetInstance();
    instance->value = rand() % 100;
    printf("Random value: %d\n", instance->value);
    free(instance);
    return 0;
}