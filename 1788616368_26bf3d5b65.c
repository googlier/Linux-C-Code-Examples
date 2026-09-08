#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_OBJECTS 10

typedef struct {
    int data;
    int used;
} Object;

Object objects[MAX_OBJECTS];

void* SingletonGetInstance() {
    static int count = 0;
    if (count < MAX_OBJECTS) {
        if (!objects[count].used) {
            objects[count].used = 1;
            objects[count].data = rand() % 100;
            count++;
        }
        return &objects[count - 1];
    }
    return NULL;
}

// Strategy Pattern
typedef struct {
    void (*execute)(void*);
} Strategy;

void StrategyExecute(Strategy* strategy, void* context) {
    if (strategy != NULL && strategy->execute != NULL) {
        strategy->execute(context);
    }
}

void Strategy1(void* context) {
    Object* obj = (Object*)context;
    printf("Strategy 1: Data = %d\n", obj->data);
}

void Strategy2(void* context) {
    Object* obj = (Object*)context;
    printf("Strategy 2: Data = %d\n", obj->data * 2);
}

int main() {
    srand(time(0));

    void* instance = SingletonGetInstance();
    if (instance != NULL) {
        Object* obj = (Object*)instance;
        Strategy strategies[] = { {Strategy1}, {Strategy2} };
        int strategyCount = sizeof(strategies) / sizeof(strategies[0]);

        for (int i = 0; i < strategyCount; i++) {
            StrategyExecute(&strategies[i], obj);
        }
    } else {
        printf("Singleton instance limit reached\n");
    }

    return 0;
}