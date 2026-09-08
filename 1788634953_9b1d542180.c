#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
struct Database {
    int data;
    static Database* instance;
    Database() : data(0) {}
    static Database* getInstance() {
        if (instance == NULL) {
            instance = new Database();
        }
        return instance;
    }
    void setData(int value) {
        data = value;
    }
    int getData() {
        return data;
    }
};
Database* Database::instance = NULL;

void updateData(int value) {
    Database* db = Database::getInstance();
    db->setData(value);
}

int getData() {
    Database* db = Database::getInstance();
    return db->getData();
}

int main() {
    srand(time(NULL));
    int randomValue = rand() % 100;
    updateData(randomValue);
    printf("Random value: %d\n", getData());
    return 0;
}