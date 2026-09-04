#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_WORD_LEN 10
#define MAX_SENTENCE_LEN 50

typedef struct {
    char **words;
    int word_count;
} Vocabulary;

Vocabulary create_vocabulary(int word_count) {
    Vocabulary vocab;
    vocab.word_count = word_count;
    vocab.words = (char **)malloc(word_count * sizeof(char *));
    for (int i = 0; i < word_count; i++) {
        vocab.words[i] = (char *)malloc(MAX_WORD_LEN * sizeof(char));
        snprintf(vocab.words[i], MAX_WORD_LEN, "Word%d", i);
    }
    return vocab;
}

void free_vocabulary(Vocabulary vocab) {
    for (int i = 0; i < vocab.word_count; i++) {
        free(vocab.words[i]);
    }
    free(vocab.words);
}

char *generate_sentence(Vocabulary vocab) {
    srand(time(NULL));
    int sentence_length = rand() % MAX_SENTENCE_LEN + 1;
    char *sentence = (char *)malloc((sentence_length + 1) * sizeof(char));
    sentence[0] = '\0';
    for (int i = 0; i < sentence_length; i++) {
        int word_index = rand() % vocab.word_count;
        strncat(sentence, vocab.words[word_index], MAX_WORD_LEN);
        strncat(sentence, " ", 1);
    }
    sentence[sentence_length] = '\0';
    return sentence;
}

int main() {
    Vocabulary vocab = create_vocabulary(5);
    char *sentence = generate_sentence(vocab);
    printf("Generated sentence: %s\n", sentence);
    free_vocabulary(vocab);
    free(sentence);
    return 0;
}