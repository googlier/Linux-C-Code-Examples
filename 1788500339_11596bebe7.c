#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* SingletonCreate(void (*createFunc)()) {
    static void* instance = NULL;
    if (instance == NULL) {
        instance = createFunc();
    }
    return instance;
}

void SingletonDestroy(void* instance) {
    free(instance);
}

void* CreateDatabase() {
    return malloc(sizeof(int));
}

void DestroyDatabase(void* instance) {
    SingletonDestroy(instance);
}

int main() {
    srand(time(NULL));

    int* db1 = (int*)SingletonCreate(CreateDatabase);
    int* db2 = (int*)SingletonCreate(CreateDatabase);

    if (db1 == db2) {
        printf("Database instances are the same\n");
    } else {
        printf("Database instances are different\n");
    }

    DestroyDatabase(db1);

    return 0;
}