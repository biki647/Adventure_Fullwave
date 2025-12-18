/********************************************************************
 Copyright (C) 2000-2019 Shinobu Yoshimura, University of Tokyo,
 the Japan Society for the Promotion of Science (JSPS)
 All Rights Reserved
*********************************************************************/

#include "sort.h"

void sort_i(int n, int *vi) {
    /*+ Function: sort int +*/
#if __ADVFW_SORT__ == __ADVFW_SORT_BUBBLE_SORT__
    sort_i_bubble_sort(n, vi);
#else
    sort_i_bubble_sort(n, vi);
#endif
}

/***********************************************************************/

void sort_id(int n, int *vi, double *vd, int row) {
    /*+ Function: sort int & double +*/
#if __ADVFW_SORT__ == __ADVFW_SORT_BUBBLE_SORT__
    sort_id_quick_sort(n, vi, vd, row);
#else
    sort_id_quick_sort(n, vi, vd, row);
#endif
}

/***********************************************************************/

void sort_ic(int n, int *vi, Complex *vc, int row) {
    /*+ Function: sort int & double +*/
#if __ADVFW_SORT__ == __ADVFW_SORT_BUBBLE_SORT__
    sort_ic_quick_sort(n, vi, vc, row);
#else
    sort_ic_quick_sort(n, vi, vc, row);
#endif
}

/***********************************************************************/

void sort_i_bubble_sort(int n, int *vi) {
    /*+ Function: sort int by bubble sort +*/
    int i, j;

    for (i = 1; i < n; i++) {
        for (j = n - 1; j >= i; j--) {
            if (vi[j - 1] > vi[j]) {
                int ii;
                ii = vi[j - 1];
                vi[j - 1] = vi[j];
                vi[j] = ii;
            }
        }
    }
}

/***********************************************************************/

void sort_id_bubble_sort(int n, int *vi, double *vd, int row) {
    /*+ Function: sort int & double by bubble sort +*/
    int i, j, k;

    for (i = 1; i < n; i++) {
        for (j = n - 1; j >= i; j--) {
            if (vi[j - 1] > vi[j]) {
                int ii;
                int jj = (j - 1) * row;
                int kk = j * row;
                ii = vi[j - 1];
                vi[j - 1] = vi[j];
                vi[j] = ii;
                for (k = 0; k < row; k++) {
                    double dd;
                    dd = vd[jj + k];
                    vd[jj + k] = vd[kk + k];
                    vd[kk + k] = dd;
                }
            }
        }
    }
}

/***********************************************************************/

void sort_ic_bubble_sort(int n, int *vi, Complex *vc, int row) {
    /*+ Function: sort int & double by bubble sort +*/
    int i, j, k;

    for (i = 1; i < n; i++) {
        for (j = n - 1; j >= i; j--) {
            if (vi[j - 1] > vi[j]) {
                int ii;
                int jj = (j - 1) * row;
                int kk = j * row;
                ii = vi[j - 1];
                vi[j - 1] = vi[j];
                vi[j] = ii;
                for (k = 0; k < row; k++) {
                    Complex cc;
                    cc = vc[jj + k];
                    vc[jj + k] = vc[kk + k];
                    vc[kk + k] = cc;
                }
            }
        }
    }
}

/***********************************************************************/

int median(int a, int b, int c) {
    if ((a > b) != (a > c)) {
        return a;
    } else if ((b > a) != (b > c)) {
        return b;
    } else {
        return c;
    }
}

/***********************************************************************/

void sort_id_quick_sort(int n, int *vi, double *vd, int row) {
    quick_sort_d(vi, vd, 0, n - 1, row);
}

void quick_sort_d(int *vi, double *vd, int left, int right, int row) {
    /*+ Function: sort int & double by quick sort +*/

    if (left >= right) return;

    int i, j, k, mid, pivot, temp;
    double temp_d;

    mid = (left + right) / 2;
    pivot = median(vi[left], vi[mid], vi[right]);
    i = left;
    j = right;

    while (i <= j) {
        while (vi[i] < pivot) i++;
        while (vi[j] > pivot) j--;

        if (i <= j) {
            temp = vi[i];
            vi[i] = vi[j];
            vi[j] = temp;

            for (k = 0; k < row; k++) {
                temp_d = vd[i * row + k];
                vd[i * row + k] = vd[j * row + k];
                vd[j * row + k] = temp_d;
            }

            i++;
            j--;
        }
    }

    quick_sort_d(vi, vd, left, j, row);
    quick_sort_d(vi, vd, i, right, row);
}

/***********************************************************************/

void sort_ic_quick_sort(int n, int *vi, Complex *vc, int row) {
    quick_sort_c(vi, vc, 0, n - 1, row);
}

void quick_sort_c(int *vi, Complex *vc, int left, int right, int row) {
    /*+ Function: sort int & double by quick sort +*/

    if (left >= right) return;

    int i, j, k, mid, pivot, temp;
    Complex temp_c;

    mid = (left + right) / 2;
    pivot = median(vi[left], vi[mid], vi[right]);

    i = left;
    j = right;

    while (i <= j) {
        while (vi[i] < pivot) i++;
        while (vi[j] > pivot) j--;

        if (i <= j) {
            temp = vi[i];
            vi[i] = vi[j];
            vi[j] = temp;

            for (k = 0; k < row; k++) {
                temp_c = vc[i * row + k];
                vc[i * row + k] = vc[j * row + k];
                vc[j * row + k] = temp_c;
            }

            i++;
            j--;
        }
    }

    quick_sort_c(vi, vc, left, j, row);
    quick_sort_c(vi, vc, i, right, row);
}
