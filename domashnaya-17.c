#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <locale.h>
#include <stdlib.h>
#include <time.h>

void experiment(int n);
int* full_array(int* arr, int n);
void sort_bubble(int* ptrarr, int n);
void sort_kokteil(int* ptrarr, int n);
void sort_select(int* ptrarr, int n);
void sort_insert(int* ptrarr, int n);

int main() {
	setlocale(LC_CTYPE, ".UTF-8");

	srand(time(NULL));

	experiment(100);
	experiment(1000);
	experiment(10000);

	return 0;
}

void experiment(int n) {
	int* original;
	int* arr;
	int i;

	clock_t start, finish;
	double t;

	original = malloc(n * sizeof(int));
	arr = malloc(n * sizeof(int));

	if (original == NULL || arr == NULL) {
		printf("Ошибка выделения памяти\n");
		free(original);
		free(arr);
		return;
	}
	full_array(original, n);

	printf("\nРазмер массива: %d\n", n);

	for (i = 0; i < n; i++) {
		arr[i] = original[i];
	}

	start = clock();
	sort_bubble(arr, n);
	finish = clock();
	t = (double)(finish - start) / CLOCKS_PER_SEC;
	printf("Пузырьковая: %.6lf сек\n", t);

	for (i = 0; i < n; i++) {
		arr[i] = original[i];
	}

	start = clock();
	sort_kokteil(arr, n);
	finish = clock();
	t = (double)(finish - start) / CLOCKS_PER_SEC;
	printf("Шейкерная: %.6lf сек\n", t);

	for (i = 0; i < n; i++) {
		arr[i] = original[i];
	}

	start = clock();
	sort_select(arr, n);
	finish = clock();
	t = (double)(finish - start) / CLOCKS_PER_SEC;
	printf("Выбором: %.6lf сек\n", t);

	for (i = 0; i < n; i++) {
		arr[i] = original[i];
	}

	start = clock();
	sort_insert(arr, n);
	finish = clock();
	t = (double)(finish - start) / CLOCKS_PER_SEC;
	printf("Вставками: %.6lf сек\n", t);

	free(original);
	free(arr);
}

int* full_array(int* arr, int n) {
	int i;

	for (i = 0; i < n; i++) {
		arr[i] = rand() % 1000;
	}
	return arr;
}

void sort_bubble(int* ptrarr, int n) {
	int i, j, temp;

	for (i = 0; i < n - 1; i++) {
		int changed = 0;

		for (j = 0; j < n - 1; j++) {
			if (ptrarr[j] > ptrarr[j + 1]) {
				temp = ptrarr[j];
				ptrarr[j] = ptrarr[j + 1];
				ptrarr[j + 1] = temp;
				changed = 1;
			}
		}
		if (changed == 0)
			break;
	}
}

void sort_kokteil(int* ptrarr, int n) {
	int left = 0;
	int right = n - 1;
	int i, temp;

	while (left < right) {
		for (i = left; i < right; i++) {
			if (ptrarr[i] > ptrarr[i + 1]) {
				temp = ptrarr[i];
				ptrarr[i] = ptrarr[i + 1];
				ptrarr[i + 1] = temp;
			}
		}
		right--;

		for (i = right; i > left; i--) {
			if (ptrarr[i] < ptrarr[i - 1]) {
				temp = ptrarr[i];
				ptrarr[i] = ptrarr[i - 1];
				ptrarr[i - 1] = temp;
			}
		}
		left++;
	}
}

void sort_select(int* ptrarr, int n) {
	int i, j, minIndex, temp;

	for (i = 0; i < n - 1; i++) {
		minIndex = i;

		for (j = i + 1; j < n; j++) {
			if (ptrarr[j] < ptrarr[minIndex])
				minIndex = j;
		}
		temp = ptrarr[i];
		ptrarr[i] = ptrarr[minIndex];
		ptrarr[minIndex] = temp;
	}
}

void sort_insert(int* ptrarr, int n) {
	int i, j, key;

	for (i = 1; i < n; i++) {
		key = ptrarr[i];
		j = i - 1;

		while (j >= 0 && ptrarr[i] > key) {
			ptrarr[j + 1] = ptrarr[j];
			j--;
		}
		ptrarr[j + 1] = key;
	}
}