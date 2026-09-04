#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
struct Database {
    int data;
    struct Database *instance;
};

struct Database* getDatabaseInstance(int data) {
    static struct Database *db = NULL;
    if (db == NULL) {
        db = (struct Database*)malloc(sizeof(struct Database));
        db->data = data;
        db->instance = db;
    }
    return db;
}

// Strategy Pattern
typedef struct {
    void (*operation)(int);
} Strategy;

void strategyA(int data) {
    printf("Operation A: %d\n", data);
}

void strategyB(int data) {
    printf("Operation B: %d\n", data);
}

void executeStrategy(Strategy *strategy, int data) {
    strategy->operation(data);
}

int main() {
    srand(time(NULL));
    int data = rand() % 100;

    // Using Singleton Pattern
    struct Database *db = getDatabaseInstance(data);
    printf("Database Data: %d\n", db->data);

    // Using Strategy Pattern
    Strategy strategies[] = { { strategyA }, { strategyB } };
    int strategyIndex = rand() % 2;
    executeStrategy(&strategies[strategyIndex], data);

    return 0;
}