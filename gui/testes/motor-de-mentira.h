// motor-de-mentira.h: um motor que não sabe damas. Responde o que o teste mandar.
#ifndef MOTOR_DE_MENTIRA_H
#define MOTOR_DE_MENTIRA_H

#include "motor.h"
#include <vector>

// Globais de propósito: é por aqui que o teste diz o que o motor vai responder.
extern std::vector<Lance> legais_de_mentira;
extern Situacao situacao_de_mentira;
extern int vantagem_das_pretas;

#endif
