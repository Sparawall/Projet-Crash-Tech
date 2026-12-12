#ifndef MAIN_H
#define MAIN_H






#include "crash_data.h"
#include "age_data.h"
#include "year_data.h"
#include "mode_help.h"
#include "affichage.h"



enum Mode{
	MODE_AGE_DATA,
	MODE_CRASH_DATA,
	MODE_HELP,
	MODE_YEAR_DATA,
};






void apelleMode0P(int mode);

void apelleMode1P(int mode, char* p1);

int numeroMode(char* nom_mode);

void printConseilLC();

void printNR();







#endif