#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_USERS 100

typedef struct {
    int id;
    char name[50];
} User;

typedef struct {
    User users[MAX_USERS];
    int count;
} UserManager;

UserManager *getUserManager() {
    static UserManager instance;
    return &instance;
}

void addUser(int id, const char *name) {
    UserManager *manager = getUserManager();
    if (manager->count < MAX_USERS) {
        manager->users[manager->count].id = id;
        strcpy(manager->users[manager->count].name, name);
        manager->count++;
    }
}

User* getUser(int id) {
    UserManager *manager = getUserManager();
    for (int i = 0; i < manager->count; i++) {
        if (manager->users[i].id == id) {
            return &manager->users[i];
        }
    }
    return NULL;
}

int main() {
    srand(time(NULL));
    addUser(1, "Alice");
    addUser(2, "Bob");
    addUser(3, "Charlie");

    int randomId = rand() % 4;
    User *user = getUser(randomId);
    if (user) {
        printf("User ID: %d, Name: %s\n", user->id, user->name);
    } else {
        printf("User not found\n");
    }

    return 0;
}