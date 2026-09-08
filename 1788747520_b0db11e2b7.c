#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 5

typedef struct Connection {
    int id;
    struct Connection* next;
} Connection;

Connection* getConnection() {
    static Connection pool[MAX_CONNECTIONS];
    static int index = 0;

    if (index >= MAX_CONNECTIONS) {
        return NULL; // Pool is full
    }

    Connection* conn = &pool[index];
    conn->id = index + 1;
    conn->next = NULL;
    index++;
    return conn;
}

// Singleton Pattern End

void generateRandomNumber() {
    srand(time(NULL));
    int randomNumber = rand() % 100;
    printf("Random Number: %d\n", randomNumber);
}

int main() {
    Connection* conn = getConnection();
    if (conn != NULL) {
        printf("Connection ID: %d\n", conn->id);
    } else {
        printf("No available connections\n");
    }

    generateRandomNumber();

    return 0;
}