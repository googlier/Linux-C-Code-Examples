```c
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 5
typedef struct {
    int connections[MAX_CONNECTIONS];
    int count;
} ConnectionManager;

ConnectionManager* ConnectionManagerGetInstance() {
    static ConnectionManager instance;
    if (instance.count < MAX_CONNECTIONS) {
        instance.connections[instance.count++] = 1;
        return &instance;
    }
    return NULL;
}

// Factory Method Design Pattern
typedef struct {
    void (*connect)(void);
} ConnectionStrategy;

typedef struct {
    ConnectionStrategy* strategy;
} ConnectionFactory;

void NetworkConnectionConnect(void) {
    printf("Connecting using Network\n");
}

void MobileConnectionConnect(void) {
    printf("Connecting using Mobile\n");
}

ConnectionStrategy* NetworkConnectionStrategy(void) {
    static ConnectionStrategy strategy = {NetworkConnectionConnect};
    return &strategy;
}

ConnectionStrategy* MobileConnectionStrategy(void) {
    static ConnectionStrategy strategy = {MobileConnectionConnect};
    return &strategy;
}

ConnectionFactory* CreateConnectionFactory(char* type) {
    if (strcmp(type, "Network") == 0) {
        return (ConnectionFactory*)malloc(sizeof(ConnectionFactory));
    } else if (strcmp(type, "Mobile") == 0) {
        ConnectionFactory* factory = (ConnectionFactory*)malloc(sizeof(ConnectionFactory));
        factory->strategy = MobileConnectionStrategy();
        return factory;
    }
    return NULL;
}

int main() {
    srand(time(NULL));
    char* connectionType = (rand() % 2 == 0) ? "Network" : "Mobile";
    ConnectionFactory* factory = CreateConnectionFactory(connectionType);
    if (factory) {
        ConnectionManager* manager = ConnectionManagerGetInstance();
        if (manager) {
            printf("Connecting...\n");
            factory->strategy->connect();
            printf("Connections: %d\n", manager->count);
        } else {
            printf("Max connections reached\n");
        }
        free(factory);
    } else {
        printf("Invalid connection type\n");
    }
    return 0;
}
```