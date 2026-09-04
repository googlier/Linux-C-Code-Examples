#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define GET_INSTANCE(type, ...) \
    ((type*)(((type**)(void*)0) = (type**)(type*)malloc(sizeof(type) + sizeof(void*) * 2), \
    !*(type**)0 && (*((type**)0 + 1) = (type*)1, *((type**)0 + 2) = (type*)calloc(1, sizeof(type))), \
    !*(type**)0 + !*(type**)0 && (*((type**)0 + 1) = (type*)1, *((type**)0 + 2) = (type*)realloc(*((type**)0 + 2), sizeof(type) + __VA_ARGS__)), \
    !*(type**)0 + !*(type**)0 + !*(type**)0 && (*((type**)0 + 1) = (type*)1, *((type**)0 + 2) = (type*)realloc(*((type**)0 + 2), sizeof(type) + __VA_ARGS__)), \
    *((type**)0 + 2)))

typedef struct {
    int *numbers;
    int count;
} DataStore;

DataStore* DataStoreGetInstance() {
    static DataStore *instance = GET_INSTANCE(DataStore);
    if (!instance->numbers) {
        instance->numbers = (int*)calloc(100, sizeof(int));
        instance->count = 0;
    }
    return instance;
}

void AddNumber(int number) {
    DataStore *store = DataStoreGetInstance();
    if (store->count < 100) {
        store->numbers[store->count++] = number;
    }
}

int GetRandomNumber() {
    DataStore *store = DataStoreGetInstance();
    if (store->count > 0) {
        int index = rand() % store->count;
        return store->numbers[index];
    }
    return -1;
}

int main() {
    srand(time(NULL));
    AddNumber(42);
    AddNumber(17);
    printf("Random number: %d\n", GetRandomNumber());
    return 0;
}