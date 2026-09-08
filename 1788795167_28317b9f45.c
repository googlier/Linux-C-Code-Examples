#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 10
typedef struct {
    int connections[MAX_CONNECTIONS];
    int count;
} ConnectionManager;

ConnectionManager* getConnectionManager() {
    static ConnectionManager instance;
    if (instance.count == MAX_CONNECTIONS) {
        printf("Max connections reached\n");
        exit(1);
    }
    instance.connections[instance.count++] = rand() % 1000;
    return &instance;
}

// Factory Method Design Pattern
typedef struct {
    void (*connect)(int);
} ConnectionType;

void connectTCP(int port) {
    printf("Connecting via TCP on port %d\n", port);
}

void connectUDP(int port) {
    printf("Connecting via UDP on port %d\n", port);
}

ConnectionType getConnectionType(char* type) {
    if (strcmp(type, "TCP") == 0) {
        return (ConnectionType){connectTCP};
    } else if (strcmp(type, "UDP") == 0) {
        return (ConnectionType){connectUDP};
    }
    printf("Unknown connection type\n");
    exit(1);
}

int main() {
    srand(time(0));
    ConnectionManager* manager = getConnectionManager();
    printf("Current connection count: %d\n", manager->count);

    char* type = "TCP";
    ConnectionType connType = getConnectionType(type);
    connType.connect(8080);

    type = "UDP";
    connType = getConnectionType(type);
    connType.connect(9090);

    return 0;
}