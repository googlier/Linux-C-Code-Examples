#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 5

typedef struct {
    int id;
    char data[100];
} Connection;

Connection* ConnectionPool[MAX_CONNECTIONS];
int poolSize = 0;

Connection* getConnection() {
    if (poolSize > 0) {
        return ConnectionPool[--poolSize];
    }
    return NULL;
}

void returnConnection(Connection* conn) {
    if (poolSize < MAX_CONNECTIONS) {
        ConnectionPool[poolSize++] = conn;
    }
}

// Factory Method Design Pattern
typedef struct {
    int id;
    char type[50];
} Product;

typedef struct {
    Product (*createProduct)(int, char*);
} Factory;

Product createCar(int id, char* type) {
    Product car;
    car.id = id;
    snprintf(car.type, sizeof(car.type), "Car: %s", type);
    return car;
}

Product createBike(int id, char* type) {
    Product bike;
    bike.id = id;
    snprintf(bike.type, sizeof(bike.type), "Bike: %s", type);
    return bike;
}

Factory carFactory = {createCar};
Factory bikeFactory = {createBike};

int main() {
    srand(time(NULL));

    int choice = rand() % 2;
    Factory* factory;

    if (choice == 0) {
        factory = &carFactory;
    } else {
        factory = &bikeFactory;
    }

    Product product = factory->createProduct(rand() % 100, "Model");
    printf("Product: %s\n", product.type);

    Connection* conn = getConnection();
    if (conn == NULL) {
        printf("No available connections\n");
    } else {
        printf("Connection ID: %d\n", conn->id);
        returnConnection(conn);
    }

    return 0;
}