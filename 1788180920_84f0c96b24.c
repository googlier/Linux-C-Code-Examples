#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_INSTANCES 1

typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    static int instance_count = 0;

    if (instance_count < MAX_INSTANCES) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
        instance_count++;
    }

    return instance;
}

// Factory Method Pattern
typedef struct {
    int (*create)();
} Creator;

Creator* createCreator(int type) {
    Creator* creator = (Creator*)malloc(sizeof(Creator));

    switch (type) {
        case 0:
            creator->create = getInstance;
            break;
        default:
            creator->create = NULL;
            break;
    }

    return creator;
}

int main() {
    srand(time(NULL));

    Creator* creator = createCreator(0);
    Singleton* singleton = creator->create();

    printf("Singleton value: %d\n", singleton->value);

    free(creator);
    free(singleton);

    return 0;
}