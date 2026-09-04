#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* create_object(int type) {
    if (type == 0) {
        // Singleton pattern
        static void* instance = NULL;
        if (instance == NULL) {
            instance = malloc(sizeof(void*));
        }
        return instance;
    } else if (type == 1) {
        // Factory pattern
        static void* factory = NULL;
        if (factory == NULL) {
            factory = malloc(sizeof(void*));
        }
        return factory;
    } else {
        // Builder pattern
        static void* builder = NULL;
        if (builder == NULL) {
            builder = malloc(sizeof(void*));
        }
        return builder;
    }
}

int main() {
    srand(time(NULL));
    int type = rand() % 3;
    void* obj = create_object(type);
    printf("Object type: %d\n", type);
    return 0;
}