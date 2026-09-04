#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
struct Database {
    int data;
    struct Database *instance;
};

struct Database* getDatabaseInstance() {
    static struct Database *instance = NULL;
    if (instance == NULL) {
        instance = (struct Database*)malloc(sizeof(struct Database));
        instance->data = 0;
    }
    return instance;
}

// Function to simulate fetching data from a database
int fetchDataFromDatabase() {
    struct Database *db = getDatabaseInstance();
    return db->data;
}

// Function to update data in the database
void updateDatabase(int newData) {
    struct Database *db = getDatabaseInstance();
    db->data = newData;
}

int main() {
    srand(time(0));

    // Simulate database operations
    int initialData = fetchDataFromDatabase();
    printf("Initial data in database: %d\n", initialData);

    // Update data
    int newData = rand() % 100;
    updateDatabase(newData);

    // Fetch updated data
    int updatedData = fetchDataFromDatabase();
    printf("Updated data in database: %d\n", updatedData);

    return 0;
}