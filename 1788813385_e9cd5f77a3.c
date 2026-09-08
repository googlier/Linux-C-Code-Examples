#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
struct Database {
    int data;
    struct Database *instance;
};

struct Database* getInstance() {
    static struct Database *instance = NULL;
    if (instance == NULL) {
        instance = (struct Database*)malloc(sizeof(struct Database));
        instance->data = rand() % 100;
        instance->instance = instance;
    }
    return instance;
}

// Strategy Design Pattern
typedef struct {
    void (*execute)(int);
} Strategy;

void strategy1(int data) {
    printf("Strategy 1: Data is %d\n", data);
}

void strategy2(int data) {
    printf("Strategy 2: Data is %d\n", data);
}

Strategy strategies[] = {strategy1, strategy2};

// Factory Design Pattern
struct Factory {
    Strategy (*createStrategy)();
};

struct Factory factory = {strategies[rand() % 2]};

int main() {
    srand(time(NULL));
    struct Database *db = getInstance();
    int data = db->data;
    factory.createStrategy(data);
    return 0;
}