#include "gauss.h"
#include <math.h>

/**
 * Zwraca 0 - elimnacja zakonczona sukcesem
 * Zwraca 1 - macierz osobliwa - dzielenie przez 0
 */

int eliminate(Matrix* mat, Matrix* b) {
	int rozmiar = mat->r;
	int krok, wiersz, kolumna;

	for (krok = 0; krok < rozmiar; krok++) {
		double maks_abs = mat->data[krok][krok];
		int indeks_wiersza_maks = krok;
		for (wiersz = krok + 1; wiersz < rozmiar; wiersz++) {
			if (fabs(maks_abs) < fabs(mat->data[wiersz][krok])){
					maks_abs = mat->data[wiersz][krok];
					indeks_wiersza_maks = wiersz;
			}
		}

		for (kolumna = krok; kolumna < mat->c; kolumna++) {
			double pom = mat->data[krok][kolumna];
			mat->data[krok][kolumna] = mat->data[indeks_wiersza_maks][kolumna];
			mat->data[indeks_wiersza_maks][kolumna] = pom;     
                }

		double pom_b = b->data[krok][0];
		b->data[krok][0] = b->data[indeks_wiersza_maks][0];
		b->data[indeks_wiersza_maks][0] = pom_b;

		if (fabs(mat->data[krok][krok]) < 1e-12){
			return 1;
		}
		
		for (wiersz = krok + 1; wiersz < rozmiar; wiersz++){
			double mnoznik = mat->data[wiersz][krok] / mat->data[krok][krok];
			for (kolumna = krok; kolumna < mat->c; kolumna++) {
				mat->data[wiersz][kolumna] -= mnoznik * mat->data[krok][kolumna];
			}
			b->data[wiersz][0] -= mnoznik * b->data[krok][0];
		}

	}
	return 0;
}
