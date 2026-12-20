#include "gauss.h"
#include <math.h>

/**
 * Zwraca 0 - elimnacja zakonczona sukcesem
 * Zwraca 1 - macierz osobliwa - dzielenie przez 0
 */
int eliminate(Matrix* mat, Matrix* b) {
	int rozmiar = mat->r;
	int krok;
	int wiersz;
	int kolumna;
	int maks;
	double* tmp;

	for (krok = 0; krok < rozmiar; krok++) {
		maks = krok;
		for (wiersz = krok + 1; wiersz < rozmiar; wiersz++) {
			if (fabs(mat->data[wiersz][krok]) > fabs(mat->data[maks][krok]))
				maks = wiersz;
		}

		if (maks != krok) {
			tmp= mat->data[krok];
			mat->data[krok] = mat->data[maks];
			mat->data[maks] = tmp;
			tmp = b->data[krok];
			b->data[krok] = b->data[maks];
			b->data[maks] =tmp;
		}

		if (mat->data[krok][krok] == 0.0)
			return 1;

		for (wiersz = krok + 1; wiersz < rozmiar; wiersz++) {
			double mnoznik = mat->data[wiersz][krok] / mat->data[krok][krok];
			mat->data[wiersz][krok] = 0.0;
			for (kolumna = krok + 1; kolumna < mat->c; kolumna++) {
				mat->data[wiersz][kolumna] -= mnoznik * mat->data[krok][kolumna];
			}
			for (kolumna = 0; kolumna < b->c; kolumna++) {
				b->data[wiersz][kolumna] -= mnoznik * b->data[krok][kolumna];
			}
		}

	}
	return 0;
}