#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern implementation
#define SINGLETON_INSTANCE(type) ((type*)get_instance(type))

typedef struct _Singleton {
    void (*method)();
    struct _Singleton* instance;
} Singleton;

Singleton* get_instance(Singleton* type) {
    static Singleton instance = {NULL, NULL};
    if (instance.instance == NULL) {
        instance.instance = type;
        type->method = &instance_method;
    }
    return instance.instance;
}

void instance_method() {
    printf("Singleton method called\n");
}

int main() {
    srand(time(NULL));
    if (rand() % 2 == 0) {
        SINGLETON_INSTANCE(Singleton)->method();
    } else {
        printf("No method call\n");
    }
    return 0;
}