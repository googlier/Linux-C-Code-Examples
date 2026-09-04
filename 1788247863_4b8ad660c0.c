#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_CONNECTIONS 5

typedef struct Connection {
    int id;
    int in_use;
} Connection;

typedef struct ConnectionManager {
    Connection connections[MAX_CONNECTIONS];
    int next_id;
} ConnectionManager;

ConnectionManager* get_connection_manager() {
    static ConnectionManager manager;
    if (manager.next_id == 0) {
        for (int i = 0; i < MAX_CONNECTIONS; i++) {
            manager.connections[i].id = i;
            manager.connections[i].in_use = 0;
        }
        manager.next_id = 1;
    }
    return &manager;
}

Connection* get_connection() {
    ConnectionManager* manager = get_connection_manager();
    for (int i = 0; i < MAX_CONNECTIONS; i++) {
        if (!manager->connections[i].in_use) {
            manager->connections[i].in_use = 1;
            return &manager->connections[i];
        }
    }
    return NULL;
}

void release_connection(Connection* conn) {
    ConnectionManager* manager = get_connection_manager();
    for (int i = 0; i < MAX_CONNECTIONS; i++) {
        if (manager->connections[i].id == conn->id) {
            manager->connections[i].in_use = 0;
            break;
        }
    }
}

int main() {
    srand(time(NULL));
    Connection* conn = get_connection();
    if (conn) {
        printf("Connection ID: %d\n", conn->id);
        release_connection(conn);
    } else {
        printf("No available connections\n");
    }
    return 0;
}