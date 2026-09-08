#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

void* SingletonGetInstance() {
    static void* instance = NULL;
    if (instance == NULL) {
        instance = malloc(sizeof(void*));
    }
    return instance;
}

void* FactoryCreate(int type) {
    if (type == 1) {
        return malloc(sizeof(int));
    } else if (type == 2) {
        return malloc(sizeof(float));
    }
    return NULL;
}

void VisitorVisit(void* obj, void* visitor) {
    // Placeholder for visitor pattern implementation
}

int main() {
    srand(time(NULL));
    int type = rand() % 3 + 1;

    void* obj = FactoryCreate(type);
    if (obj != NULL) {
        printf("Object created of type %d\n", type);
        void* visitor = SingletonGetInstance();
        VisitorVisit(obj, visitor);
        free(obj);
    } else {
        printf("Failed to create object\n");
    }

    return 0;
}