import random
import time
import array
import tracemalloc

# PARTE 1: QUICKSELECT (32 BITS Y 64 BITS)

def quickselect(arr, k):
    low, high = 0, len(arr) - 1
    while low <= high:
        pivot_idx = random.randint(low, high)
        arr[pivot_idx], arr[high] = arr[high], arr[pivot_idx]
        pivot = arr[high]
        i = low
        for j in range(low, high):
            if arr[j] <= pivot:
                arr[i], arr[j] = arr[j], arr[i]
                i += 1
        arr[i], arr[high] = arr[high], arr[i]
        if i == k:
            return arr[i]
        elif i > k:
            high = i - 1
        else:
            low = i + 1
    return -1

# PARTE 2: STRASSEN VS TRADICIONAL (2D VS 1D)

def mult_tradicional_2d(A, B, n):
    C = [[0] * n for _ in range(n)]
    for i in range(n):
        for j in range(n):
            s = 0
            for k in range(n):
                s += A[i][k] * B[k][j]
            C[i][j] = s
    return C

def add_2d(A, B, k):
    return [[A[i][j] + B[i][j] for j in range(k)] for i in range(k)]

def sub_2d(A, B, k):
    return [[A[i][j] - B[i][j] for j in range(k)] for i in range(k)]

def strassen_2d(A, B, n):
    if n <= 32:
        return mult_tradicional_2d(A, B, n)
    k = n // 2
    A11 = [row[:k] for row in A[:k]]
    A12 = [row[k:] for row in A[:k]]
    A21 = [row[:k] for row in A[k:]]
    A22 = [row[k:] for row in A[k:]]
    B11 = [row[:k] for row in B[:k]]
    B12 = [row[k:] for row in B[:k]]
    B21 = [row[:k] for row in B[k:]]
    B22 = [row[k:] for row in B[k:]]

    M1 = strassen_2d(add_2d(A11, A22, k), add_2d(B11, B22, k), k)
    M2 = strassen_2d(add_2d(A21, A22, k), B11, k)
    M3 = strassen_2d(A11, sub_2d(B12, B22, k), k)
    M4 = strassen_2d(A22, sub_2d(B21, B11, k), k)
    M5 = strassen_2d(add_2d(A11, A12, k), B22, k)
    M6 = strassen_2d(sub_2d(A21, A11, k), add_2d(B11, B12, k), k)
    M7 = strassen_2d(sub_2d(A12, A22, k), add_2d(B21, B22, k), k)

    C = [[0] * n for _ in range(n)]
    for i in range(k):
        for j in range(k):
            C[i][j] = M1[i][j] + M4[i][j] - M5[i][j] + M7[i][j]
            C[i][j + k] = M3[i][j] + M5[i][j]
            C[i + k][j] = M2[i][j] + M4[i][j]
            C[i + k][j + k] = M1[i][j] - M2[i][j] + M3[i][j] + M6[i][j]
    return C

def mult_tradicional_1d(A, B, n):
    C = [0] * (n * n)
    for i in range(n):
        for j in range(n):
            s = 0
            for k in range(n):
                s += A[i * n + k] * B[k * n + j]
            C[i * n + j] = s
    return C

def add_1d(A, B, k):
    return [A[i] + B[i] for i in range(k * k)]

def sub_1d(A, B, k):
    return [A[i] - B[i] for i in range(k * k)]

def strassen_1d(A, B, n):
    if n <= 32:
        return mult_tradicional_1d(A, B, n)
    k = n // 2
    A11 = [A[i * n + j] for i in range(k) for j in range(k)]
    A12 = [A[i * n + j + k] for i in range(k) for j in range(k)]
    A21 = [A[(i + k) * n + j] for i in range(k) for j in range(k)]
    A22 = [A[(i + k) * n + j + k] for i in range(k) for j in range(k)]
    B11 = [B[i * n + j] for i in range(k) for j in range(k)]
    B12 = [B[i * n + j + k] for i in range(k) for j in range(k)]
    B21 = [B[(i + k) * n + j] for i in range(k) for j in range(k)]
    B22 = [B[(i + k) * n + j + k] for i in range(k) for j in range(k)]

    M1 = strassen_1d(add_1d(A11, A22, k), add_1d(B11, B22, k), k)
    M2 = strassen_1d(add_1d(A21, A22, k), B11, k)
    M3 = strassen_1d(A11, sub_1d(B12, B22, k), k)
    M4 = strassen_1d(A22, sub_1d(B21, B11, k), k)
    M5 = strassen_1d(add_1d(A11, A12, k), B22, k)
    M6 = strassen_1d(sub_1d(A21, A11, k), add_1d(B11, B12, k), k)
    M7 = strassen_1d(sub_1d(A12, A22, k), add_1d(B21, B22, k), k)

    C = [0] * (n * n)
    for i in range(k):
        for j in range(k):
            C[i * n + j] = M1[i * k + j] + M4[i * k + j] - M5[i * k + j] + M7[i * k + j]
            C[i * n + j + k] = M3[i * k + j] + M5[i * k + j]
            C[(i + k) * n + j] = M2[i * k + j] + M4[i * k + j]
            C[(i + k) * n + j + k] = M1[i * k + j] - M2[i * k + j] + M3[i * k + j] + M6[i * k + j]
    return C

if __name__ == "__main__":
    random.seed(42)
    print("=== PARTE 1: QUICKSELECT EN PYTHON (array 'i'=32bit, 'q'=64bit) ===")
    for n in [1000, 5000, 10000, 50000, 100000, 500000, 1000000, 5000000, 10000000]:
        datos = [random.randint(1, 10**7) for _ in range(n)]
        a32 = array.array('i', datos)
        a64 = array.array('q', datos)
        t0 = time.perf_counter(); quickselect(a32, n // 2); t32 = time.perf_counter() - t0
        t0 = time.perf_counter(); quickselect(a64, n // 2); t64 = time.perf_counter() - t0
        print(f"n={n:8d} | 32-bit: {t32:.5f} s ({a32.buffer_info()[1]*4/(1024*1024):.2f} MB) | 64-bit: {t64:.5f} s ({a64.buffer_info()[1]*8/(1024*1024):.2f} MB)")

    print("\n=== PARTE 2: MATRICES EN PYTHON (2D VS 1D) ===")
    for n in [16, 32, 64, 128, 256, 512]:
        A2 = [[random.randint(0, 9) for _ in range(n)] for _ in range(n)]
        B2 = [[random.randint(0, 9) for _ in range(n)] for _ in range(n)]
        A1 = [A2[i][j] for i in range(n) for j in range(n)]
        B1 = [B2[i][j] for i in range(n) for j in range(n)]

        t0 = time.perf_counter(); mult_tradicional_2d(A2, B2, n); t_tr2 = time.perf_counter() - t0
        t0 = time.perf_counter(); strassen_2d(A2, B2, n); t_st2 = time.perf_counter() - t0
        t0 = time.perf_counter(); mult_tradicional_1d(A1, B1, n); t_tr1 = time.perf_counter() - t0
        t0 = time.perf_counter(); strassen_1d(A1, B1, n); t_st1 = time.perf_counter() - t0
        print(f"n={n:3d} | Trad2D: {t_tr2:.5f}s | Str2D: {t_st2:.5f}s | Trad1D: {t_tr1:.5f}s | Str1D: {t_st1:.5f}s")
