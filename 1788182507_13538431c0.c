#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
struct Database {
    int connection;
    struct Database *instance;
};

struct Database* getDatabaseInstance() {
    static struct Database instance;
    static int firstTime = 1;
    if (firstTime) {
        instance.connection = rand();
        firstTime = 0;
    }
    instance.instance = &instance;
    return instance.instance;
}

// Strategy Pattern
typedef struct Strategy {
    int (*execute)(int, int);
} Strategy;

int add(int a, int b) {
    return a + b;
}

int subtract(int a, int b) {
    return a - b;
}

Strategy strategies[] = { {add}, {subtract} };

// Factory Pattern
struct Context {
    Strategy strategy;
};

struct Context* createContext(int operation) {
    struct Context *context = malloc(sizeof(struct Context));
    context->strategy = strategies[operation];
    return context;
}

// Strategy Pattern
int executeStrategy(struct Context *context, int a, int b) {
    return context->strategy.execute(a, b);
}

int main() {
    srand(time(NULL));

    struct Database *db = getDatabaseInstance();
    printf("Database connection: %d\n", db->connection);

    struct Context *context = createContext(rand() % 2);
    int result = executeStrategy(context, 10, 5);
    printf("Result: %d\n", result);

    free(context);

    return 0;
}