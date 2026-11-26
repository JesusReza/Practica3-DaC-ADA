#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <time.h>
#include <string.h>


// PARTE 1: QUICKSELECT (32 BITS Y 64 BITS)


void swap32(int32_t *a, int32_t *b) { int32_t t = *a; *a = *b; *b = t; }
void swap64(int64_t *a, int64_t *b) { int64_t t = *a; *a = *b; *b = t; }

long partition32(int32_t arr[], long low, long high) {
    long pivot_idx = low + rand() % (high - low + 1);
    swap32(&arr[pivot_idx], &arr[high]);
    int32_t pivot = arr[high];
    long i = low;
    for (long j = low; j < high; j++) {
        if (arr[j] <= pivot) {
            swap32(&arr[i], &arr[j]);
            i++;
        }
    }
    swap32(&arr[i], &arr[high]);
    return i;
}

int32_t quickselect32(int32_t arr[], long low, long high, long k) {
    while (low <= high) {
        long pi = partition32(arr, low, high);
        if (pi == k) return arr[pi];
        else if (pi > k) high = pi - 1;
        else low = pi + 1;
    }
    return -1;
}

long partition64(int64_t arr[], long low, long high) {
    long pivot_idx = low + rand() % (high - low + 1);
    swap64(&arr[pivot_idx], &arr[high]);
    int64_t pivot = arr[high];
    long i = low;
    for (long j = low; j < high; j++) {
        if (arr[j] <= pivot) {
            swap64(&arr[i], &arr[j]);
            i++;
        }
    }
    swap64(&arr[i], &arr[high]);
    return i;
}

int64_t quickselect64(int64_t arr[], long low, long high, long k) {
    while (low <= high) {
        long pi = partition64(arr, low, high);
        if (pi == k) return arr[pi];
        else if (pi > k) high = pi - 1;
        else low = pi + 1;
    }
    return -1;
}


// PARTE 2: STRASSEN VS TRADICIONAL (1D Y 2D)



int** alloc2D(int n) {
    int **m = (int**)malloc(n * sizeof(int*));
    for (int i = 0; i < n; i++) m[i] = (int*)calloc(n, sizeof(int));
    return m;
}

void free2D(int **m, int n) {
    for (int i = 0; i < n; i++) free(m[i]);
    free(m);
}

void multTradicional2D(int **A, int **B, int **C, int n) {
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++) {
            int sum = 0;
            for (int k = 0; k < n; k++) sum += A[i][k] * B[k][j];
            C[i][j] = sum;
        }
}

void add2D(int **A, int **B, int **C, int n) {
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++) C[i][j] = A[i][j] + B[i][j];
}

void sub2D(int **A, int **B, int **C, int n) {
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++) C[i][j] = A[i][j] - B[i][j];
}

void strassen2D(int **A, int **B, int **C, int n) {
    if (n <= 32) { 
        multTradicional2D(A, B, C, n);
        return;
    }
    int k = n / 2;
    int **A11 = alloc2D(k), **A12 = alloc2D(k), **A21 = alloc2D(k), **A22 = alloc2D(k);
    int **B11 = alloc2D(k), **B12 = alloc2D(k), **B21 = alloc2D(k), **B22 = alloc2D(k);
    int **M1 = alloc2D(k), **M2 = alloc2D(k), **M3 = alloc2D(k), **M4 = alloc2D(k);
    int **M5 = alloc2D(k), **M6 = alloc2D(k), **M7 = alloc2D(k);
    int **T1 = alloc2D(k), **T2 = alloc2D(k);

    for (int i = 0; i < k; i++) {
        for (int j = 0; j < k; j++) {
            A11[i][j] = A[i][j]; A12[i][j] = A[i][j + k];
            A21[i][j] = A[i + k][j]; A22[i][j] = A[i + k][j + k];
            B11[i][j] = B[i][j]; B12[i][j] = B[i][j + k];
            B21[i][j] = B[i + k][j]; B22[i][j] = B[i + k][j + k];
        }
    }

    add2D(A11, A22, T1, k); add2D(B11, B22, T2, k); strassen2D(T1, T2, M1, k);
    add2D(A21, A22, T1, k); strassen2D(T1, B11, M2, k);
    sub2D(B12, B22, T2, k); strassen2D(A11, T2, M3, k);
    sub2D(B21, B11, T2, k); strassen2D(A22, T2, M4, k);
    add2D(A11, A12, T1, k); strassen2D(T1, B22, M5, k);
    sub2D(A21, A11, T1, k); add2D(B11, B12, T2, k); strassen2D(T1, T2, M6, k);
    sub2D(A12, A22, T1, k); add2D(B21, B22, T2, k); strassen2D(T1, T2, M7, k);

    for (int i = 0; i < k; i++) {
        for (int j = 0; j < k; j++) {
            C[i][j] = M1[i][j] + M4[i][j] - M5[i][j] + M7[i][j];
            C[i][j + k] = M3[i][j] + M5[i][j];
            C[i + k][j] = M2[i][j] + M4[i][j];
            C[i + k][j + k] = M1[i][j] - M2[i][j] + M3[i][j] + M6[i][j];
        }
    }

    free2D(A11, k); free2D(A12, k); free2D(A21, k); free2D(A22, k);
    free2D(B11, k); free2D(B12, k); free2D(B21, k); free2D(B22, k);
    free2D(M1, k); free2D(M2, k); free2D(M3, k); free2D(M4, k);
    free2D(M5, k); free2D(M6, k); free2D(M7, k);
    free2D(T1, k); free2D(T2, k);
}

// --- Representacion 1D Contigua (int* indexado como i*n + j) ---
void multTradicional1D(int *A, int *B, int *C, int n) {
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++) {
            int sum = 0;
            for (int k = 0; k < n; k++) sum += A[i * n + k] * B[k * n + j];
            C[i * n + j] = sum;
        }
}

void add1D(int *A, int *B, int *C, int n) {
    for (int i = 0; i < n * n; i++) C[i] = A[i] + B[i];
}

void sub1D(int *A, int *B, int *C, int n) {
    for (int i = 0; i < n * n; i++) C[i] = A[i] - B[i];
}

void strassen1D(int *A, int *B, int *C, int n) {
    if (n <= 32) {
        multTradicional1D(A, B, C, n);
        return;
    }
    int k = n / 2;
    size_t sz = k * k * sizeof(int);
    int *A11 = malloc(sz), *A12 = malloc(sz), *A21 = malloc(sz), *A22 = malloc(sz);
    int *B11 = malloc(sz), *B12 = malloc(sz), *B21 = malloc(sz), *B22 = malloc(sz);
    int *M1 = malloc(sz), *M2 = malloc(sz), *M3 = malloc(sz), *M4 = malloc(sz);
    int *M5 = malloc(sz), *M6 = malloc(sz), *M7 = malloc(sz);
    int *T1 = malloc(sz), *T2 = malloc(sz);

    for (int i = 0; i < k; i++) {
        for (int j = 0; j < k; j++) {
            A11[i * k + j] = A[i * n + j];
            A12[i * k + j] = A[i * n + (j + k)];
            A21[i * k + j] = A[(i + k) * n + j];
            A22[i * k + j] = A[(i + k) * n + (j + k)];
            B11[i * k + j] = B[i * n + j];
            B12[i * k + j] = B[i * n + (j + k)];
            B21[i * k + j] = B[(i + k) * n + j];
            B22[i * k + j] = B[(i + k) * n + (j + k)];
        }
    }

    add1D(A11, A22, T1, k); add1D(B11, B22, T2, k); strassen1D(T1, T2, M1, k);
    add1D(A21, A22, T1, k); strassen1D(T1, B11, M2, k);
    sub1D(B12, B22, T2, k); strassen1D(A11, T2, M3, k);
    sub1D(B21, B11, T2, k); strassen1D(A22, T2, M4, k);
    add1D(A11, A12, T1, k); strassen1D(T1, B22, M5, k);
    sub1D(A21, A11, T1, k); add1D(B11, B12, T2, k); strassen1D(T1, T2, M6, k);
    sub1D(A12, A22, T1, k); add1D(B21, B22, T2, k); strassen1D(T1, T2, M7, k);

    for (int i = 0; i < k; i++) {
        for (int j = 0; j < k; j++) {
            C[i * n + j] = M1[i * k + j] + M4[i * k + j] - M5[i * k + j] + M7[i * k + j];
            C[i * n + (j + k)] = M3[i * k + j] + M5[i * k + j];
            C[(i + k) * n + j] = M2[i * k + j] + M4[i * k + j];
            C[(i + k) * n + (j + k)] = M1[i * k + j] - M2[i * k + j] + M3[i * k + j] + M6[i * k + j];
        }
    }

    free(A11); free(A12); free(A21); free(A22);
    free(B11); free(B12); free(B21); free(B22);
    free(M1); free(M2); free(M3); free(M4); free(M5); free(M6); free(M7);
    free(T1); free(T2);
}

int main() {
    srand(42);
    long ns_qs[] = {1000, 5000, 10000, 50000, 100000, 500000, 1000000, 5000000, 10000000};
    printf("=== PARTE 1: QUICKSELECT EN C ===\n");
    for (int idx = 0; idx < 9; idx++) {
        long n = ns_qs[idx];
        long k = n / 2; 
        int32_t *a32 = malloc(n * sizeof(int32_t));
        int64_t *a64 = malloc(n * sizeof(int64_t));
        for (long i = 0; i < n; i++) {
            int32_t val = (rand() % 10000000) + 1;
            a32[i] = val;
            a64[i] = (int64_t)val;
        }
        clock_t t0 = clock();
        quickselect32(a32, 0, n - 1, k - 1);
        double time32 = (double)(clock() - t0) / CLOCKS_PER_SEC;

        t0 = clock();
        quickselect64(a64, 0, n - 1, k - 1);
        double time64 = (double)(clock() - t0) / CLOCKS_PER_SEC;

        printf("n=%8ld | 32-bit: %.5f s (%.2f MB) | 64-bit: %.5f s (%.2f MB)\n",
               n, time32, (n * 4.0) / (1024 * 1024), time64, (n * 8.0) / (1024 * 1024));
        free(a32); free(a64);
    }

    int ns_mat[] = {16, 32, 64, 128, 256, 512};
    printf("\n=== PARTE 2: MATRICES EN C (2D VS 1D) ===\n");
    for (int idx = 0; idx < 6; idx++) {
        int n = ns_mat[idx];
        int **A2 = alloc2D(n), **B2 = alloc2D(n), **C2 = alloc2D(n);
        int *A1 = malloc(n * n * sizeof(int)), *B1 = malloc(n * n * sizeof(int)), *C1 = malloc(n * n * sizeof(int));
        for (int i = 0; i < n; i++)
            for (int j = 0; j < n; j++) {
                int v = rand() % 10;
                A2[i][j] = B2[i][j] = A1[i * n + j] = B1[i * n + j] = v;
            }

        clock_t t0 = clock(); multTradicional2D(A2, B2, C2, n);
        double t_trad2d = (double)(clock() - t0) / CLOCKS_PER_SEC;

        t0 = clock(); strassen2D(A2, B2, C2, n);
        double t_str2d = (double)(clock() - t0) / CLOCKS_PER_SEC;

        t0 = clock(); multTradicional1D(A1, B1, C1, n);
        double t_trad1d = (double)(clock() - t0) / CLOCKS_PER_SEC;

        t0 = clock(); strassen1D(A1, B1, C1, n);
        double t_str1d = (double)(clock() - t0) / CLOCKS_PER_SEC;

        printf("n=%3d | Trad2D: %.5fs | Str2D: %.5fs | Trad1D: %.5fs | Str1D: %.5fs\n",
               n, t_trad2d, t_str2d, t_trad1d, t_str1d);

        free2D(A2, n); free2D(B2, n); free2D(C2, n);
        free(A1); free(B1); free(C1);
    }
    return 0;
}
