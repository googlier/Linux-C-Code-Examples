#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 5
static int connections[MAX_CONNECTIONS];
static int connection_count = 0;

int connect_to_server(int id) {
    if (connection_count >= MAX_CONNECTIONS) {
        return -1; // Connection limit reached
    }
    connections[connection_count++] = id;
    return 0; // Connection successful
}

int disconnect_from_server(int id) {
    for (int i = 0; i < connection_count; i++) {
        if (connections[i] == id) {
            for (int j = i; j < connection_count - 1; j++) {
                connections[j] = connections[j + 1];
            }
            connection_count--;
            return 0; // Disconnection successful
        }
    }
    return -1; // ID not found
}

// Factory Design Pattern
typedef struct {
    void (*create)(void);
} Factory;

void create_user(void) {
    printf("Creating user\n");
}

void create_product(void) {
    printf("Creating product\n");
}

Factory factory_table[] = {
    {create_user},
    {create_product}
};

#define NUM_FACTORIES sizeof(factory_table) / sizeof(factory_table[0])

// Strategy Design Pattern
typedef struct {
    void (*execute)(void);
} Strategy;

void strategy_a(void) {
    printf("Executing strategy A\n");
}

void strategy_b(void) {
    printf("Executing strategy B\n");
}

Strategy strategy_table[] = {
    {strategy_a},
    {strategy_b}
};

#define NUM_STRATEGIES sizeof(strategy_table) / sizeof(strategy_table[0])

int main() {
    srand(time(NULL));
    int factory_index = rand() % NUM_FACTORIES;
    int strategy_index = rand() % NUM_STRATEGIES;

    factory_table[factory_index].create();
    strategy_table[strategy_index].execute();

    int connection_id = rand() % 100;
    if (connect_to_server(connection_id) == 0) {
        printf("Connected to server with ID: %d\n", connection_id);
    } else {
        printf("Failed to connect to server with ID: %d\n", connection_id);
    }

    connection_id = rand() % 100;
    if (disconnect_from_server(connection_id) == 0) {
        printf("Disconnected from server with ID: %d\n", connection_id);
    } else {
        printf("Failed to disconnect from server with ID: %d\n", connection_id);
    }

    return 0;
}