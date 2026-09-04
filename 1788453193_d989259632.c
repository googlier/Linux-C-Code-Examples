#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Design Pattern: Singleton
#define MAX_VALUES 100

typedef struct {
    int values[MAX_VALUES];
    int count;
    int (*getRandomValue)(struct RandomValueStore*);
} RandomValueStore;

RandomValueStore* getInstance() {
    static RandomValueStore instance;
    if (instance.count == 0) {
        srand(time(NULL));
        for (int i = 0; i < MAX_VALUES; i++) {
            instance.values[i] = rand() % 1000;
        }
        instance.count = MAX_VALUES;
    }
    return &instance;
}

int getRandomValue(RandomValueStore* store) {
    if (store->count == 0) {
        return -1; // No values available
    }
    int index = rand() % store->count;
    int value = store->values[index];
    store->values[index] = store->values[store->count - 1];
    store->count--;
    return value;
}

int main() {
    RandomValueStore* store = getInstance();
    int randomValue = getRandomValue(store);
    printf("Random Value: %d\n", randomValue);
    return 0;
}