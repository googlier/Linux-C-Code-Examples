#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern
#define MAX_CONNECTIONS 10

typedef struct {
    int connections[MAX_CONNECTIONS];
    int count;
} ConnectionManager;

ConnectionManager* getInstance() {
    static ConnectionManager instance;
    if (instance.count == 0) {
        srand(time(NULL));
        for (int i = 0; i < MAX_CONNECTIONS; i++) {
            instance.connections[i] = rand() % 100;
        }
        instance.count = MAX_CONNECTIONS;
    }
    return &instance;
}

void getConnection(int* connection) {
    ConnectionManager* manager = getInstance();
    *connection = manager->connections[rand() % manager->count];
}

int main() {
    int connection;
    getConnection(&connection);
    printf("Random connection: %d\n", connection);
    return 0;
}