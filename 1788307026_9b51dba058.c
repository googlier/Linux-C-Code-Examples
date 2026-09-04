#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
struct Database {
    static struct Database* instance;
    int data;

    Database() : data(rand() % 100) {}

    static struct Database* getInstance() {
        if (instance == NULL) {
            instance = new Database();
        }
        return instance;
    }

    int getData() {
        return data;
    }
};

struct Database* Database::instance = NULL;

int main() {
    srand(time(0));
    struct Database* db = Database::getInstance();
    printf("Random Data: %d\n", db->getData());
    return 0;
}