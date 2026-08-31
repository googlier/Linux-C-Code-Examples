#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define Singleton static

Singleton struct Database {
    int* data;
    int size;

    Database(int size) : size(size) {
        data = (int*)malloc(size * sizeof(int));
        for (int i = 0; i < size; i++) {
            data[i] = rand() % 100;
        }
    }

    ~Database() {
        free(data);
    }

    int get(int index) {
        return data[index];
    }

    void set(int index, int value) {
        data[index] = value;
    }
};

// Factory Design Pattern
Singleton struct DatabaseFactory {
    static Database* createDatabase(int size) {
        return new Database(size);
    }
};

int main() {
    srand(time(0));

    Database* db = DatabaseFactory::createDatabase(10);

    for (int i = 0; i < 10; i++) {
        printf("Data at index %d: %d\n", i, db->get(i));
    }

    db->set(5, 99);

    printf("Data at index 5 after set: %d\n", db->get(5));

    delete db;

    return 0;
}