#ifndef MODEL_H
#define MODEL_H

/* Module M2: data model - init and release of the whole QuizSystem. */

#include "common.h"

void model_init(QuizSystem *sys);
void model_free(QuizSystem *sys);

#endif /* MODEL_H */
