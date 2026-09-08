#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_INSTANCES 1

typedef struct {
    int value;
} Singleton;

Singleton* SingletonGetInstance() {
    static Singleton instance;
    static int instance_count = 0;
    if (instance_count < MAX_INSTANCES) {
        instance.value = rand() % 100;
        instance_count++;
    }
    return &instance;
}

// Factory Pattern
typedef struct {
    void (*create)(int);
} Creator;

void CreatorCreate(Creator* creator, int data) {
    creator->create(data);
}

typedef struct {
    int data;
} ConcreteCreator;

void ConcreteCreatorCreate(int data) {
    printf("Creating with data: %d\n", data);
}

int main() {
    srand(time(NULL));
    Singleton* singleton = SingletonGetInstance();
    printf("Singleton Value: %d\n", singleton->value);

    Creator* creator = (Creator*)malloc(sizeof(Creator));
    CreatorCreate(creator, 42);
    free(creator);

    ConcreteCreator concrete_creator;
    concrete_creator.data = 78;
    Creator creator2 = {concrete_creator.data};
    CreatorCreate(&creator2, concrete_creator.data);

    return 0;
}