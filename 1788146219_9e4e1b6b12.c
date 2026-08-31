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

void SingletonDestroyInstance(void* instance) {
    free(instance);
}

void* FactoryCreateObject(int type) {
    switch (type) {
        case 1:
            return SingletonGetInstance();
        case 2:
            return malloc(sizeof(void*));
        default:
            return NULL;
    }
}

void FactoryDestroyObject(void* object, int type) {
    if (type == 1) {
        SingletonDestroyInstance(object);
    } else {
        free(object);
    }
}

int main() {
    srand(time(NULL));

    int type = rand() % 3 + 1;

    void* object = FactoryCreateObject(type);

    FactoryDestroyObject(object, type);

    return 0;
}