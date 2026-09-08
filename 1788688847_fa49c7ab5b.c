#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern
#define MAX_CONNECTIONS 10

typedef struct {
    int connections[MAX_CONNECTIONS];
    int count;
} ConnectionManager;

ConnectionManager* get_connection_manager() {
    static ConnectionManager instance = { {0}, 0 };
    return &instance;
}

int add_connection(int id) {
    ConnectionManager* manager = get_connection_manager();
    if (manager->count < MAX_CONNECTIONS) {
        manager->connections[manager->count++] = id;
        return 1;
    }
    return 0;
}

int remove_connection(int id) {
    ConnectionManager* manager = get_connection_manager();
    for (int i = 0; i < manager->count; i++) {
        if (manager->connections[i] == id) {
            for (int j = i; j < manager->count - 1; j++) {
                manager->connections[j] = manager->connections[j + 1];
            }
            manager->count--;
            return 1;
        }
    }
    return 0;
}

void list_connections() {
    ConnectionManager* manager = get_connection_manager();
    printf("Current connections: ");
    for (int i = 0; i < manager->count; i++) {
        printf("%d ", manager->connections[i]);
    }
    printf("\n");
}

int main() {
    srand(time(0));

    int ids[] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12};
    int n = sizeof(ids) / sizeof(ids[0]);

    for (int i = 0; i < n; i++) {
        if (add_connection(ids[i])) {
            printf("Connection %d added\n", ids[i]);
        } else {
            printf("Connection %d failed to add\n", ids[i]);
        }
    }

    list_connections();

    for (int i = 0; i < n; i++) {
        if (remove_connection(ids[i])) {
            printf("Connection %d removed\n", ids[i]);
        } else {
            printf("Connection %d failed to remove\n", ids[i]);
        }
    }

    list_connections();

    return 0;
}