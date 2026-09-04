#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_USERS 10

typedef struct {
    char username[MAX_USERS][50];
    int user_count;
} UserManager;

UserManager* UserManagerGetInstance() {
    static UserManager instance;
    static int initialized = 0;

    if (!initialized) {
        instance.user_count = 0;
        initialized = 1;
    }

    return &instance;
}

void AddUser(const char* username) {
    UserManager* userManager = UserManagerGetInstance();
    if (userManager->user_count < MAX_USERS) {
        strcpy(userManager->username[userManager->user_count], username);
        userManager->user_count++;
    } else {
        printf("UserManager is full!\n");
    }
}

void PrintUsers() {
    UserManager* userManager = UserManagerGetInstance();
    printf("Users in the system:\n");
    for (int i = 0; i < userManager->user_count; i++) {
        printf("%s\n", userManager->username[i]);
    }
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < 15; i++) {
        char username[50];
        snprintf(username, sizeof(username), "User%d", rand() % 100);
        AddUser(username);
    }

    PrintUsers();

    return 0;
}