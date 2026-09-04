#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_LENGTH 20

typedef struct {
    char words[MAX_WORD_LENGTH];
} WordList;

typedef struct {
    WordList list;
    int count;
} RandomWordGenerator;

void initRandomWordGenerator(RandomWordGenerator *rwg) {
    rwg->count = 0;
}

void addWord(RandomWordGenerator *rwg, const char *word) {
    if (rwg->count < MAX_WORD_LENGTH) {
        strcpy(rwg->list.words + (rwg->count * MAX_WORD_LENGTH), word);
        rwg->count++;
    }
}

char* getRandomWord(RandomWordGenerator *rwg) {
    if (rwg->count == 0) {
        return NULL;
    }
    int index = rand() % rwg->count;
    return rwg->list.words + (index * MAX_WORD_LENGTH);
}

int main() {
    srand(time(NULL));

    RandomWordGenerator rwg;
    initRandomWordGenerator(&rwg);

    addWord(&rwg, "apple");
    addWord(&rwg, "banana");
    addWord(&rwg, "cherry");
    addWord(&rwg, "date");

    for (int i = 0; i < 5; i++) {
        char* word = getRandomWord(&rwg);
        if (word != NULL) {
            printf("%s\n", word);
        } else {
            printf("No more words\n");
        }
    }

    return 0;
}