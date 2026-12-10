#include <stdio.h>
#include <math.h>

#define MAX_N 10
#define EPS 1e-9

int main(void) {
    int n;
    double A[MAX_N][MAX_N];
    double x;

    printf("Vvedit rozmir kvadratnoi matrytsi n (rekomendovano 7..10, dlia testiv 2..10): ");
    if (scanf("%d", &n) != 1 || n < 2 || n > MAX_N) {
        printf("Pomylka: rozmir n maye buty vid 2 do %d.\n", MAX_N);
        return 1;
    }

    printf("Vvedit elementy matrytsi A[%d][%d] (diysni chysla):\n", n, n);
    printf("(Pobichna diagonal vid nyzhnoho livoho kuta maye buty vporyadkovana za nezbil'shennyam)\n");
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (scanf("%lf", &A[i][j]) != 1) {
                printf("Pomylka vvedennia elementa matrytsi.\n");
                return 1;
            }
        }
    }

    printf("Vvedit shukane diysne chyslo X: ");
    if (scanf("%lf", &x) != 1) {
        printf("Pomylka vvedennia chysla X.\n");
        return 1;
    }

    /* Vyvedennia matrytsi u naochnomu dvovymirnomu vyhliadi */
    printf("\nVvedena matrytsia A[%d][%d]:\n", n, n);
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            printf("%8.2f ", A[i][j]);
        }
        printf("\n");
    }

    /* Vyvedennia elementiv pobichnoi diagonali dlia naochnosti (vid A[n-1][0] do A[0][n-1]) */
    printf("\nElementy pobichnoi diagonali (vid nyzhnoho livoho kuta):\n");
    for (int k = 0; k < n; k++) {
        printf("%.2f (A[%d][%d])  ", A[n - 1 - k][k], n - 1 - k, k);
    }
    printf("\n");

    /* Dviykovyi poshuk (Algorytm №1) na mistsi u pobichniy diagonali */
    int left = 0;
    int right = n - 1;
    int found_index = -1;
    int steps = 0;

    while (left <= right && found_index == -1) {
        steps++;
        int mid = left + (right - left) / 2;
        int row = n - 1 - mid;
        int col = mid;
        double current = A[row][col];

        if (fabs(current - x) < EPS) {
            found_index = mid;
        } else if (current > x) {
            /* Vporyadkovano za nezbil'shennyam: menshi chysla pravoruch */
            left = mid + 1;
        } else {
            /* Bil'shi chysla livoruch */
            right = mid - 1;
        }
    }

    if (found_index != -1) {
        int res_row = n - 1 - found_index;
        int res_col = found_index;
        printf("\nRezultat: chyslo %.2f ZNAYDENO u pobichniy diagonali!\n", x);
        printf("Koordynaty elementa (0-indeksatsiya): A[%d][%d] (pozitsiya na diagonali k = %d)\n",
               res_row, res_col, found_index);
        printf("Koordynaty elementa (1-indeksatsiya): ryadok %d, stovpchyk %d\n",
               res_row + 1, res_col + 1);
        printf("Kilkist krokiv (iteratsiy tsyklu): %d\n", steps);
    } else {
        printf("\nRezultat: chyslo %.2f NE ZNAYDENO u pobichniy diagonali.\n", x);
        printf("Kilkist krokiv (iteratsiy tsyklu): %d\n", steps);
    }

    return 0;
}