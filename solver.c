#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "solver.h"

/* مخزن داخلي للكلمات (المعطاة من load_dictionary) */
static char solver_words[MAX_WORDS][WORD_LENGTH + 1];
static int solver_total = 0;

/* قائمة المؤشرات للمرشحين الحاليين */
static int candidates[MAX_WORDS];
static int cand_count = 0;

/* مساعدة: هل كلمة معينة تطابق feedback المعطى؟ */
static int matches_feedback(const char* word, const char* guess, const char* feedback) {
    /* نطبق نفس منطق Wordle: اولا نعالج الـ Greens ثم الـ Yellows مع العد */
    int i;
    int used_target[WORD_LENGTH];
    for (i = 0; i < WORD_LENGTH; ++i) used_target[i] = 0;

    /* أولاً: mark greens */
    for (i = 0; i < WORD_LENGTH; ++i) {
        if (guess[i] == word[i]) {
            if (feedback[i] != 'G') return 0; /* توقعنا G لكن feedback ليس G */
            used_target[i] = 1;
        } else {
            if (feedback[i] == 'G') return 0; /* feedback يقول G لكن الأحرف مختلفة */
        }
    }

    /* ثانياً: handle yellows and grays using counts */
    /* لحساب حروف متبقية في الهدف (غير التي علامت بـ used_target) */
    int counts[26] = {0};
    for (i = 0; i < WORD_LENGTH; ++i) {
        if (!used_target[i]) {
            counts[word[i] - 'a']++;
        }
    }

    for (i = 0; i < WORD_LENGTH; ++i) {
        if (feedback[i] == 'Y') {
            /* يجب أن يكون الحرف موجودًا في بقية أحرف الكلمة */
            if (guess[i] < 'a' || guess[i] > 'z') return 0;
            if (counts[guess[i] - 'a'] <= 0) return 0;
            counts[guess[i] - 'a']--;
        } else if (feedback[i] == 'B') {
            /* gray: الحرف غير موجود في أي موضع غير green (بقي بعد إزالة الgreens) */
            if (counts[guess[i] - 'a'] > 0) return 0;
            /* ملاحظة: هذه معالجة بسيطة ومطابقة لاستراتيجية التي نعتمدها */
        }
        /* إذا G تم التحقق سابقاً */
    }

    return 1;
}

/* اعد تهيئة المرشحين من القاموس كله */
void init_solver(char words[][WORD_LENGTH + 1], int total) {
    int i;
    solver_total = total > MAX_WORDS ? MAX_WORDS : total;
    for (i = 0; i < solver_total; ++i) {
        strncpy(solver_words[i], words[i], WORD_LENGTH + 1);
    }
    /* في البداية كل الكلمات مرشحة */
    cand_count = 0;
    for (i = 0; i < solver_total; ++i) {
        candidates[cand_count++] = i;
    }
}

/* دالة مساعدة لاختيار أفضل كلمة — نهج مبسط: أكبر عدد حروف مميزة */
static int unique_score(const char* w) {
    int seen[26] = {0}, score = 0;
    for (int i = 0; i < WORD_LENGTH; ++i) {
        int idx = w[i] - 'a';
        if (!seen[idx]) { seen[idx] = 1; score++; }
    }
    return score;
}

/* نختار أفضل مرشح حسب unique_score (أبسط heuristic) */
int solver_suggest(char* out_guess) {
    if (cand_count == 0) return 0;
    int best_idx = 0;
    int best_score = -1;
    for (int i = 0; i < cand_count; ++i) {
        int widx = candidates[i];
        int s = unique_score(solver_words[widx]);
        if (s > best_score) {
            best_score = s;
            best_idx = widx;
        }
    }
    strcpy(out_guess, solver_words[best_idx]);
    return 1;
}

/* بعد الحصول على feedback نقوم بتصفية المرشحين */
void solver_feedback_and_update(const char* guess, const char* feedback) {
    int new_cands[MAX_WORDS];
    int new_count = 0;
    for (int i = 0; i < cand_count; ++i) {
        int idx = candidates[i];
        if (matches_feedback(solver_words[idx], guess, feedback)) {
            new_cands[new_count++] = idx;
        }
    }
    /* انسخ الى المرشحين */
    cand_count = new_count;
    for (int i = 0; i < cand_count; ++i) candidates[i] = new_cands[i];
}

/* إعادة التهيئة البسيطة إن دعت الحاجة */
void solver_reset(void) {
    cand_count = 0;
    solver_total = 0;
}