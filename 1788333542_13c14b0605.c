#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
struct Database {
    int* data;
    int size;
    static struct Database* instance;

    static struct Database* getInstance() {
        if (instance == NULL) {
            instance = (struct Database*)malloc(sizeof(struct Database));
            instance->data = (int*)malloc(10 * sizeof(int));
            instance->size = 0;
            srand(time(NULL));
        }
        return instance;
    }

    void addData(int value) {
        if (size < 10) {
            data[size++] = value;
        }
    }

    void displayData() {
        for (int i = 0; i < size; i++) {
            printf("%d ", data[i]);
        }
        printf("\n");
    }
};

struct Database* Database::instance = NULL;

// Factory Design Pattern
struct DataProcessor {
    static DataProcessor* getInstance() {
        static DataProcessor instance;
        return &instance;
    }

    void process(struct Database* db) {
        db->addData(rand() % 100);
    }
};

int main() {
    struct Database* db = Database::getInstance();
    struct DataProcessor* dp = DataProcessor::getInstance();

    for (int i = 0; i < 5; i++) {
        dp->process(db);
    }

    db->displayData();

    return 0;
}