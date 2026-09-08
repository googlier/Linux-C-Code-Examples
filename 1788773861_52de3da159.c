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

UserManager* userManagerInstance = NULL;

UserManager* getUserManager() {
    if (userManagerInstance == NULL) {
        userManagerInstance = (UserManager*)malloc(sizeof(UserManager));
        userManagerInstance->count = 0;
    }
    return userManagerInstance;
}

void addUser(User user) {
    UserManager* userManager = getUserManager();
    if (userManager->count < MAX_USERS) {
        userManager->users[userManager->count] = user;
        userManager->count++;
    }
}

User getUser(int id) {
    UserManager* userManager = getUserManager();
    for (int i = 0; i < userManager->count; i++) {
        if (userManager->users[i].id == id) {
            return userManager->users[i];
        }
    }
    User user = {0};
    return user;
}

int main() {
    srand(time(NULL));
    for (int i = 0; i < 5; i++) {
        User user = {i, "User"};
        addUser(user);
    }
    User user = getUser(3);
    printf("User ID: %d, Name: %s\n", user.id, user.name);
    return 0;
}