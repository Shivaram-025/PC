#include <stdio.h>
#include <math.h>
#include <omp.h>
int is_prime(int num)
{
if (num < 2)
return 0;
int limit = (int)sqrt(num);
for (int i = 2; i <= limit; i++)
{
if (num % i == 0)
return 0;
}
return 1;
}
int main()
{
int n;
printf("Enter the value of n: ");
scanf("%d", &n);
// Print prime numbers
printf("\nPrime numbers from 1 to %d are:\n", n);
for (int i = 1; i <= n; i++)
{
if (is_prime(i))
printf("%d ", i);
}
printf("\n");
double start_time, end_time;
int serial_count = 0;
int parallel_count = 0;
// Serial timing
start_time = omp_get_wtime();
for (int i = 1; i <= n; i++)
{
if (is_prime(i))
serial_count++;
}
end_time = omp_get_wtime();
printf("\nSerial Prime Count : %d", serial_count);
printf("\nSerial Time : %f seconds\n", end_time - start_time);
// Parallel timing
start_time = omp_get_wtime();
#pragma omp parallel for reduction(+:parallel_count)
for (int i = 1; i <= n; i++)
{
if (is_prime(i))
parallel_count++;
}
end_time = omp_get_wtime();
printf("Parallel Prime Count : %d", parallel_count);
printf("\nParallel Time : %f seconds\n", end_time - start_time);
return 0;
}
