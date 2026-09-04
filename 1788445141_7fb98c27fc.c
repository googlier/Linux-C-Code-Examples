#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern
#define MAX_CONNECTIONS 10

typedef struct {
    int id;
    int connection_count;
    int* connections;
} ConnectionManager;

ConnectionManager* instance = NULL;

ConnectionManager* get_connection_manager() {
    if (instance == NULL) {
        instance = (ConnectionManager*)malloc(sizeof(ConnectionManager));
        instance->id = 0;
        instance->connection_count = 0;
        instance->connections = (int*)malloc(sizeof(int) * MAX_CONNECTIONS);
    }
    return instance;
}

void add_connection(int id) {
    if (instance->connection_count < MAX_CONNECTIONS) {
        instance->connections[instance->connection_count++] = id;
    } else {
        printf("Max connections reached\n");
    }
}

int get_connection_count() {
    return instance->connection_count;
}

void print_connections() {
    for (int i = 0; i < instance->connection_count; i++) {
        printf("%d ", instance->connections[i]);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));

    ConnectionManager* manager = get_connection_manager();

    for (int i = 0; i < 15; i++) {
        add_connection(rand() % 100);
    }

    printf("Connection count: %d\n", get_connection_count());
    print_connections();

    free(instance->connections);
    free(instance);

    return 0;
}