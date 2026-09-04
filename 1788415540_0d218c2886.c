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

void SingletonDeleteInstance(void* instance) {
    free(instance);
}

void* FactoryCreateObject(char* type) {
    if (strcmp(type, "Circle") == 0) {
        return malloc(sizeof(void*));
    } else if (strcmp(type, "Square") == 0) {
        return malloc(sizeof(void*));
    }
    return NULL;
}

void FactoryDeleteObject(void* object) {
    free(object);
}

int main() {
    srand(time(NULL));

    char* shape = NULL;
    if (rand() % 2 == 0) {
        shape = "Circle";
    } else {
        shape = "Square";
    }

    void* object = FactoryCreateObject(shape);

    printf("Created object: %s\n", shape);

    FactoryDeleteObject(object);

    return 0;
}