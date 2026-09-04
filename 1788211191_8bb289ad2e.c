#include <stdio.h>
#include <stdlib.h>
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

UserManager* UserManagerGetInstance() {
    static UserManager instance;
    static int initialized = 0;
    if (!initialized) {
        instance.count = 0;
        initialized = 1;
    }
    return &instance;
}

void UserManagerAddUser(int id, char* name) {
    UserManager* userManager = UserManagerGetInstance();
    if (userManager->count < MAX_USERS) {
        userManager->users[userManager->count].id = id;
        strcpy(userManager->users[userManager->count].name, name);
        userManager->count++;
    }
}

void UserManagerPrintUsers() {
    UserManager* userManager = UserManagerGetInstance();
    for (int i = 0; i < userManager->count; i++) {
        printf("User ID: %d, Name: %s\n", userManager->users[i].id, userManager->users[i].name);
    }
}

int main() {
    srand(time(NULL));
    for (int i = 0; i < 10; i++) {
        UserManagerAddUser(rand() % 100, "User");
    }
    UserManagerPrintUsers();
    return 0;
}