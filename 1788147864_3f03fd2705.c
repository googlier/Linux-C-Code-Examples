#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 10

typedef struct {
    int connection_id;
    int is_active;
} Connection;

typedef struct {
    Connection connections[MAX_CONNECTIONS];
    int count;
} ConnectionManager;

ConnectionManager* get_connection_manager() {
    static ConnectionManager* instance = NULL;
    if (instance == NULL) {
        instance = (ConnectionManager*)malloc(sizeof(ConnectionManager));
        instance->count = 0;
    }
    return instance;
}

int get_next_connection_id() {
    return rand() % 1000;
}

void connect(ConnectionManager* manager) {
    if (manager->count < MAX_CONNECTIONS) {
        manager->connections[manager->count].connection_id = get_next_connection_id();
        manager->connections[manager->count].is_active = 1;
        manager->count++;
    } else {
        printf("Max connections reached\n");
    }
}

void disconnect(ConnectionManager* manager, int connection_id) {
    for (int i = 0; i < manager->count; i++) {
        if (manager->connections[i].connection_id == connection_id) {
            manager->connections[i].is_active = 0;
            break;
        }
    }
}

int check_connection(ConnectionManager* manager, int connection_id) {
    for (int i = 0; i < manager->count; i++) {
        if (manager->connections[i].connection_id == connection_id && manager->connections[i].is_active) {
            return 1;
        }
    }
    return 0;
}

int main() {
    srand(time(NULL));
    ConnectionManager* manager = get_connection_manager();
    connect(manager);
    connect(manager);
    printf("Connection 1 is active: %d\n", check_connection(manager, manager->connections[0].connection_id));
    disconnect(manager, manager->connections[0].connection_id);
    printf("Connection 1 is active after disconnect: %d\n", check_connection(manager, manager->connections[0].connection_id));
    return 0;
}