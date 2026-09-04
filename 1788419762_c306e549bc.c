#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 10

typedef struct {
    int connections[MAX_CONNECTIONS];
    int count;
} ConnectionPool;

ConnectionPool* getConnectionPool() {
    static ConnectionPool pool = {0};
    return &pool;
}

int getConnection() {
    ConnectionPool* pool = getConnectionPool();
    if (pool->count < MAX_CONNECTIONS) {
        int connection = rand() % 100;
        pool->connections[pool->count++] = connection;
        return connection;
    }
    return -1;
}

// Strategy Design Pattern
typedef struct {
    int (*execute)(int);
} Strategy;

int executeAdd(int a) {
    return a + 1;
}

int executeSubtract(int a) {
    return a - 1;
}

Strategy* createAddStrategy() {
    Strategy* strategy = (Strategy*)malloc(sizeof(Strategy));
    strategy->execute = executeAdd;
    return strategy;
}

Strategy* createSubtractStrategy() {
    Strategy* strategy = (Strategy*)malloc(sizeof(Strategy));
    strategy->execute = executeSubtract;
    return strategy;
}

// Context Design Pattern
typedef struct {
    Strategy* strategy;
    int value;
} Context;

void setStrategy(Context* context, Strategy* strategy) {
    context->strategy = strategy;
}

void setValue(Context* context, int value) {
    context->value = value;
}

int executeStrategy(Context* context) {
    if (context->strategy) {
        return context->strategy->execute(context->value);
    }
    return -1;
}

int main() {
    srand(time(NULL));

    ConnectionPool* pool = getConnectionPool();
    printf("Available connections: %d\n", MAX_CONNECTIONS - pool->count);

    Strategy* strategy = createAddStrategy();
    Context context;
    setValue(&context, 5);
    setStrategy(&context, strategy);
    printf("Strategy result: %d\n", executeStrategy(&context));

    free(strategy);

    return 0;
}