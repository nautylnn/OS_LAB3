#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include <sys/time.h>

#define N_POINTS 10000000

double random_double(double min, double max) {
    return ((double)rand() / (double)RAND_MAX) * (max - min) + min;
}

int main() {
    long long i;
    long long points_in_circle = 0;
    double x, y;
    double pi_estimate;
    
    struct timespec start, end;
    double execution_time_sec;

    srand(time(NULL));

    clock_gettime(CLOCK_MONOTONIC, &start);

    for (i = 0; i < N_POINTS; i++) {
        x = random_double(-1.0, 1.0);
        y = random_double(-1.0, 1.0);

        if ((x * x + y * y) <= 1.0) {
            points_in_circle++;
        }
    }

    clock_gettime(CLOCK_MONOTONIC, &end);

    execution_time_sec = (end.tv_sec - start.tv_sec) + 
                         (end.tv_nsec - start.tv_nsec) / 1000000000.0;

    pi_estimate = 4.0 * ((double)points_in_circle / (double)N_POINTS);

    printf("--- APPROACH 1: SINGLE-THREAD ---\n");
    printf("Tổng số điểm: %lld\n", N_POINTS);
    printf("Số điểm trong hình tròn: %lld\n", points_in_circle);
    printf("Ước tính Pi: %f\n", pi_estimate);
    printf("**Thời gian thực thi (T_1): %f giây**\n", execution_time_sec);

    return 0;
}
