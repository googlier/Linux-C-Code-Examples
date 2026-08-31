#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
struct Database {
    static struct Database* instance;
    int data;
    Database(int d) : data(d) {}
};

struct Database* Database::instance = nullptr;

struct Database* getDatabaseInstance(int data) {
    if (Database::instance == nullptr) {
        Database::instance = new Database(data);
    }
    return Database::instance;
}

// Strategy Design Pattern
typedef void (*Strategy)(int);

void strategyA(int data) {
    printf("Strategy A: %d\n", data * 2);
}

void strategyB(int data) {
    printf("Strategy B: %d\n", data + 10);
}

// Factory Design Pattern
struct StrategyFactory {
    static Strategy getStrategy(char type) {
        if (type == 'A') {
            return strategyA;
        } else if (type == 'B') {
            return strategyB;
        }
        return nullptr;
    }
};

int main() {
    srand(time(0));
    int data = rand() % 100;
    Strategy strategy = StrategyFactory::getStrategy('A');
    if (strategy != nullptr) {
        strategy(data);
    }
    Database* db = getDatabaseInstance(data);
    printf("Database Data: %d\n", db->data);
    return 0;
}