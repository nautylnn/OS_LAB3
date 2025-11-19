#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include <sys/time.h>
#include <pthread.h>

#define N_POINTS 10000000
#define MAX_THREADS 100 

long long total_points_in_circle = 0;

typedef struct {
    long long points_per_thread; 
    long long points_in_circle;  
} thread_data_t;

double random_double(double min, double max) {
    return ((double)rand() / (double)RAND_MAX) * (max - min) + min;
}

void *monte_carlo_thread(void *arg) {
    thread_data_t *data = (thread_data_t *)arg;
    long long i;
    double x, y;
    
 
    unsigned int seed = (unsigned int)pthread_self() + (unsigned int)time(NULL); 

    data->points_in_circle = 0; 

    for (i = 0; i < data->points_per_thread; i++) {
        x = ((double)rand_r(&seed) / (double)RAND_MAX) * 2.0 - 1.0;
        y = ((double)rand_r(&seed) / (double)RAND_MAX) * 2.0 - 1.0;

        if ((x * x + y * y) <= 1.0) {
            data->points_in_circle++;
        }
    }
    
    pthread_exit(NULL);
}

double run_multi_thread(int num_threads) {
    if (num_threads > MAX_THREADS) num_threads = MAX_THREADS;
    
    long long points_per_thread = N_POINTS / num_threads;
    
    pthread_t threads[num_threads];
    thread_data_t thread_data[num_threads];
    int rc;
    long long i;
    
    struct timespec start, end;
    double execution_time_sec;

    total_points_in_circle = 0;

    clock_gettime(CLOCK_MONOTONIC, &start);

    for (i = 0; i < num_threads; i++) {
        thread_data[i].points_per_thread = points_per_thread;
        if (i == num_threads - 1) {
            thread_data[i].points_per_thread += (N_POINTS % num_threads);
        }
        
        rc = pthread_create(&threads[i], NULL, monte_carlo_thread, (void *)&thread_data[i]);
        if (rc) {
            fprintf(stderr, "Lỗi: pthread_create trả về %d\n", rc);
            exit(EXIT_FAILURE);
        }
    }

    for (i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
        total_points_in_circle += thread_data[i].points_in_circle; 
    }

    clock_gettime(CLOCK_MONOTONIC, &end);

    execution_time_sec = (end.tv_sec - start.tv_sec) + 
                         (end.tv_nsec - start.tv_nsec) / 1000000000.0;
                         
    return execution_time_sec;
}

int main(int argc, char *argv[]) {
    double T1; 
    double Tn; 
    double speedup;
    int num_threads;
    double pi_estimate;

 
    T1 = 0.500000; 
    
    printf("--- APPROACH 2: MULTI-THREAD (LOCAL COUNT) ---\n");
    printf("Nhập thời gian T1 (từ Approach 1): ");
    
    printf("Thử nghiệm với các số luồng (2, 4, 8, 16, 32, 64, 100):\n");

    int thread_counts[] = {2, 4, 8, 16, 32, 64, 100};
    int num_experiments = sizeof(thread_counts) / sizeof(thread_counts[0]);

    printf("\n| Số luồng (N) | Thời gian (Tn) | Speedup (T1/Tn) |\n");
    printf("|--------------|----------------|-----------------|\n");

    for (int j = 0; j < num_experiments; j++) {
        num_threads = thread_counts[j];
        Tn = run_multi_thread(num_threads);
        speedup = T1 / Tn;
        
        pi_estimate = 4.0 * ((double)total_points_in_circle / (double)N_POINTS);

        printf("| %12d | %14.6f | %15.3f |\n", num_threads, Tn, speedup);
    }
    
    printf("\nKết quả ước tính Pi cuối cùng: %f\n", pi_estimate);

    return 0;
}
