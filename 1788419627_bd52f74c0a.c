#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_CONNECTIONS 10

typedef struct {
    int connections[MAX_CONNECTIONS];
    int count;
    int (*get_connection)(int);
} ConnectionManager;

int get_connection(int index) {
    if (index >= 0 && index < MAX_CONNECTIONS) {
        return index;
    }
    return -1;
}

ConnectionManager* get_connection_manager() {
    static ConnectionManager manager = {0};
    if (manager.count == 0) {
        manager.get_connection = get_connection;
        for (int i = 0; i < MAX_CONNECTIONS; i++) {
            manager.connections[i] = i;
        }
        manager.count = MAX_CONNECTIONS;
    }
    return &manager;
}

// Problem: Implement a function that returns a random connection from the ConnectionManager
int random_connection() {
    ConnectionManager* manager = get_connection_manager();
    return manager->get_connection(rand() % manager->count);
}

int main() {
    srand(time(NULL));
    for (int i = 0; i < 5; i++) {
        int conn = random_connection();
        printf("Random connection: %d\n", conn);
    }
    return 0;
}