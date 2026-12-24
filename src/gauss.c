#include "gauss.h"
#include <math.h>

/**
 * Zwraca 0 - elimnacja zakonczona sukcesem
 * Zwraca 1 - macierz osobliwa - dzielenie przez 0
 */
static void zamiana_wierszy(Matrix *mat, Matrix *b, int zjakiego, int najaki);

static void zmniejszenie_macierzy(Matrix *mat, Matrix *b, Matrix **tablica_A_b);

int eliminate(Matrix *mat, Matrix *b){
	
	double maksymalna_wartosc = fabs(mat->data[0][0]);
	int indeks = 0;

	for (int i = 1; i < mat->r; i++) {
        	if (fabs(mat->data[i][0]) > maksymalna_wartosc) {
            		maksymalna_wartosc = fabs(mat->data[i][0]);
			indeks = i;
        	}
	}

	if ( maksymalna_wartosc < 1e-12 ) return 1;
	if ( mat->r < 2 ) return 0;	
	if ( indeks != 0 )  zamiana_wierszy(mat, b, indeks, 0);

	for (int ir=1;ir<mat->r;ir++) {
		double l = mat->data[ir][0]/mat->data[0][0];
		
		mat->data[ir][0] = 0.0;
		for (int ic=0;ic<mat->c;ic++) {
			mat->data[ir][ic] = mat->data[ir][ic] - (mat->data[0][ic] * l);
		}
		b->data[ir][0] = b->data[ir][0]  - (b->data[0][0] * l);
	}
		

	Matrix pomniejszona_macierzA;
	Matrix pomniejszona_macierzb;

	double* wierszeA[mat->r - 1];
	double* wierszeb[b->r - 1];

	pomniejszona_macierzA.data = wierszeA;
	pomniejszona_macierzb.data = wierszeb;

	Matrix* tablica_A_b[] = {&pomniejszona_macierzA, &pomniejszona_macierzb};
	zmniejszenie_macierzy(mat, b, tablica_A_b);
	
	return eliminate(&pomniejszona_macierzA, &pomniejszona_macierzb);
}


static void zamiana_wierszy(Matrix *mat, Matrix *b, int zjakiego, int najaki) {

    for (int i = 0; i < mat->c; i++) {
        double tmp = mat->data[zjakiego][i];

        mat->data[zjakiego][i] = mat->data[najaki][i];
        mat->data[najaki][i] = tmp;
    }

    for (int i = 0; i < b->c; i++) {
        double tmp = b->data[zjakiego][i];

        b->data[zjakiego][i] = b->data[najaki][i];
        b->data[najaki][i] = tmp;
    }
}

static void zmniejszenie_macierzy(Matrix *mat, Matrix *b, Matrix **tablica_A_b) {
	
	tablica_A_b[0]->r = mat->r - 1;
	tablica_A_b[1]->r = b->r - 1;

	tablica_A_b[0]->c = mat->c - 1;
	tablica_A_b[1]->c = b->c;

	for (int ir = 1; ir < mat->r; ir++) {
        	tablica_A_b[0]->data[ir - 1] = mat->data[ir] + 1;
        	tablica_A_b[1]->data[ir - 1] = b->data[ir];
    	}	
}
