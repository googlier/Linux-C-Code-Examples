#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 5

typedef struct {
    int connections[MAX_CONNECTIONS];
    int count;
} ConnectionPool;

ConnectionPool* getInstance() {
    static ConnectionPool instance;
    if (instance.count < MAX_CONNECTIONS) {
        instance.connections[instance.count++] = rand() % 100;
    }
    return &instance;
}

// Factory Design Pattern
typedef struct {
    void (*connect)(int);
} ConnectionFactory;

ConnectionFactory* getConnectionFactory() {
    static ConnectionFactory factory;
    factory.connect = (void (*)(int))&getInstance->connections[0];
    return &factory;
}

int main() {
    srand(time(NULL));
    ConnectionFactory* factory = getConnectionFactory();
    factory->connect(getInstance()->connections[0]);
    return 0;
}