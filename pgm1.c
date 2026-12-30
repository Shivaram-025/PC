#include <stdio.h>
#include <stdlib.h>
#include <omp.h>

#define N 1000000
#define THRESHOLD 1000

// Merge two sorted subarrays
void merge(int arr[], int l, int m, int r){
	int n = r - l + 1;
	int temp[n];
	int i = l;
	int j = m + 1;
	int k = 0;
	while (i <= m && j <= r){
		if (arr[i] <= arr[j])
			temp[k++] = arr[i++];
		else
			temp[k++] = arr[j++];
	}
	while (i <= m)
		temp[k++] = arr[i++];
	while (j <= r)
		temp[k++] = arr[j++];
	for (i = l, k = 0; i <= r; i++, k++)
		arr[i] = temp[k];

}

// Sequential Merge Sort
void sequentialMergeSort(int arr[], int l, int r){
	if (l < r){
		int m = (l + r) / 2;
		sequentialMergeSort(arr, l, m);
		sequentialMergeSort(arr, m + 1, r);
		merge(arr, l, m, r);
	}
}

// Parallel Merge Sort using OpenMP Tasks
void parallelMergeSort(int arr[], int l, int r){
	if (l >= r)
		return;
		
	// For small arrays, use sequential sort
	if ((r - l) < THRESHOLD){
		sequentialMergeSort(arr, l, r);
		return;
	}
	int m = (l + r) / 2;
	#pragma omp task shared(arr)
	parallelMergeSort(arr, l, m);
	#pragma omp task shared(arr)
	parallelMergeSort(arr, m + 1, r);
	#pragma omp taskwait
	merge(arr, l, m, r);
}

int main(){
	int *arr1 = (int *)malloc(N * sizeof(int));
	int *arr2 = (int *)malloc(N * sizeof(int));
	if (arr1 == NULL || arr2 == NULL)
	{
		printf("Memory allocation failed!\n");
		return 1;
	}
	srand(0);
	for (int i = 0; i < N; i++)
	{
		arr1[i] = rand() % 100000;
		arr2[i] = arr1[i];
	}
	omp_set_num_threads(8); // Change according to your CPU
	printf("Threads Used: %d\n", omp_get_max_threads());
	double start, end;
	
	// Sequential Merge Sort
	start = omp_get_wtime();
	sequentialMergeSort(arr1, 0, N - 1);
	end = omp_get_wtime();
	printf("Sequential Merge Sort Time : %f seconds\n", end - start);
	
	// Parallel Merge Sort
	start = omp_get_wtime();
	#pragma omp parallel
	{
		#pragma omp single
		parallelMergeSort(arr2, 0, N - 1);
	}
	end = omp_get_wtime();
	printf("Parallel Merge Sort Time : %f seconds\n", end - start);
	free(arr1);
	free(arr2);
	return 0;
}

