#include <string.h>
#include "queue.h"

/* تهيئة الطابور */
void initQueue(Queue* q) {
    q->front = 0;
    q->rear = 0;
    q->count = 0;
}

/* هل الطابور ممتلئ؟ */
int isFull(Queue* q) {
    return q->count == MAX_GUESSES;
}

/* هل الطابور فارغ؟ */
int isEmpty(Queue* q) {
    return q->count == 0;
}

/* أضف كلمة إلى الطابور (إن لم يكن ممتلئًا) */
void enqueue(Queue* q, const char* word) {
    if (isFull(q)) return;
    strncpy(q->data[q->rear].guess, word, WORD_LENGTH);
    q->data[q->rear].guess[WORD_LENGTH] = '\0';
    q->rear = (q->rear + 1) % MAX_GUESSES;
    q->count++;
}

/* أزل كلمة من الطابور وأرجعها (إن كان الطابور فارغًا تعاد كلمة مبدئية) */
Guess dequeue(Queue* q) {
    Guess empty = { "-----" };
    if (isEmpty(q)) return empty;
    Guess g = q->data[q->front];
    q->front = (q->front + 1) % MAX_GUESSES;
    q->count--;
    return g;
}