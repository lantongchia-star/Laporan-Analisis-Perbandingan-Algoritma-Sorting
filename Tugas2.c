#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

/**
 * Program: tugas2
 * Deskripsi: Membandingkan algoritma Bubble, Selection, dan Insertion Sort
 * dengan alokasi memori dinamis dan input ukuran dari command line.
 */

// --- Implementasi Algoritma Pengurutan ---

// Membandingkan elemen yang berdekatan dan menukarnya jika urutannya salah[cite: 11].
void bubble_sort(float arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                float temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

// Mencari elemen terkecil dari bagian yang belum terurut dan menempatkannya di posisi awal[cite: 12].
void selection_sort(float arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        int min_idx = i;
        for (int j = i + 1; j < n; j++) {
            if (arr[j] < arr[min_idx]) {
                min_idx = j;
            }
        }
        float temp = arr[min_idx];
        arr[min_idx] = arr[i];
        arr[i] = temp;
    }
}

// Mengambil satu elemen dan menyisipkannya ke posisi yang tepat dalam bagian array yang sudah terurut[cite: 13].
void insertion_sort(float arr[], int n) {
    for (int i = 1; i < n; i++) {
        float key = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j = j - 1;
        }
        arr[j + 1] = key;
    }
}

// Fungsi pembantu untuk mencetak array (opsional untuk n kecil)[cite: 41, 46].
void print_array(float arr[], int n) {
    for (int i = 0; i < n; i++) {
        printf("%.2f ", arr[i]);
    }
    printf("\n");
}

int main(int argc, char *argv[]) {
    // 1. Menangani argumen baris perintah[cite: 7, 48].
    if (argc < 2) {
        printf("Penggunaan: %s <ukuran_problem>\n", argv[0]);
        return 1;
    }

    // Mengambil ukuran array n dari parameter input[cite: 15, 61].
    int n = atoi(argv[1]);
    if (n <= 0) {
        printf("Ukuran array harus lebih besar dari 0.\n");
        return 1;
    }

    // 2. Mengalokasikan memori secara dinamis untuk array float berukuran n[cite: 16, 50].
    float *original = (float*)malloc(n * sizeof(float));
    float *temp = (float*)malloc(n * sizeof(float));

    if (original == NULL || temp == NULL) {
        printf("Gagal mengalokasikan memori.\n");
        return 1;
    }

    // 3. Mengisi array dengan angka float acak menggunakan fungsi rand()[cite: 8, 17, 53].
    srand(time(NULL));
    for (int i = 0; i < n; i++) {
        original[i] = ((float)rand() / (float)(RAND_MAX)) * 100.0;
    }

    clock_t start, end;
    double time_used;

    printf("--- Hasil Pengujian Sorting (n = %d) ---\n", n);

    // 4. Menduplikasi array dan mengukur waktu eksekusi masing-masing algoritma[cite: 18, 21, 84].

    // --- Bubble Sort ---
    memcpy(temp, original, n * sizeof(float)); // Duplikasi data[cite: 18].
    start = clock();
    bubble_sort(temp, n);
    end = clock();
    time_used = ((double)(end - start)) / CLOCKS_PER_SEC;
    printf("1. Bubble Sort    : %f detik\n", time_used);

    // --- Selection Sort ---
    memcpy(temp, original, n * sizeof(float));
    start = clock();
    selection_sort(temp, n);
    end = clock();
    time_used = ((double)(end - start)) / CLOCKS_PER_SEC;
    printf("2. Selection Sort : %f detik\n", time_used);

    // --- Insertion Sort ---
    memcpy(temp, original, n * sizeof(float));
    start = clock();
    insertion_sort(temp, n);
    end = clock();
    time_used = ((double)(end - start)) / CLOCKS_PER_SEC;
    printf("3. Insertion Sort : %f detik\n", time_used);

    // 5. Membebaskan memori yang telah dialokasikan[cite: 77, 79].
    free(original);
    free(temp);

    return 0;
}