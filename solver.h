#ifndef SOLVER_H
#define SOLVER_H

#include "queue.h"

#define MAX_WORDS 5000

/* واجهة الـ solver */
void init_solver(char words[][WORD_LENGTH + 1], int total);
int solver_suggest(char* out_guess); /* يضع تخمين في out_guess ويرجع 1 إن يوجد، 0 إن انتهت الاحتمالات */
void solver_feedback_and_update(const char* guess, const char* feedback);
void solver_reset(void);

#endif /* SOLVER_H */