#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_USERS 100

typedef struct {
    int userId;
    char username[50];
} User;

typedef struct {
    User users[MAX_USERS];
    int count;
} UserManager;

UserManager* userManager;

UserManager* getUserManager() {
    if (userManager == NULL) {
        userManager = (UserManager*)malloc(sizeof(UserManager));
        userManager->count = 0;
    }
    return userManager;
}

User* createUser(int userId, char* username) {
    UserManager* manager = getUserManager();
    if (manager->count >= MAX_USERS) {
        return NULL;
    }
    User* newUser = &(manager->users[manager->count]);
    newUser->userId = userId;
    strcpy(newUser->username, username);
    manager->count++;
    return newUser;
}

void printUsers() {
    UserManager* manager = getUserManager();
    for (int i = 0; i < manager->count; i++) {
        printf("User ID: %d, Username: %s\n", manager->users[i].userId, manager->users[i].username);
    }
}

int main() {
    srand(time(NULL));
    for (int i = 0; i < 5; i++) {
        createUser(rand() % 1000, "User");
    }
    printUsers();
    return 0;
}