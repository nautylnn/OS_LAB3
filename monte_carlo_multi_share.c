#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include <sys/time.h>
#include <pthread.h>

#define N_POINTS 10000000LL 
#define MAX_THREADS 64 

long long total_points_in_circle = 0;
pthread_mutex_t count_mutex;

typedef struct {
    long long points_per_thread;
} thread_data_t;

void *monte_carlo_thread_shared(void *arg) {
    thread_data_t *data = (thread_data_t *)arg;
    long long i;
    double x, y;
    
    long long local_points_in_circle = 0; 
    
    unsigned int seed = (unsigned int)pthread_self() + (unsigned int)time(NULL); 

    for (i = 0; i < data->points_per_thread; i++) {
        x = ((double)rand_r(&seed) / (double)RAND_MAX) * 2.0 - 1.0;
        y = ((double)rand_r(&seed) / (double)RAND_MAX) * 2.0 - 1.0;

        if ((x * x + y * y) <= 1.0) {
            local_points_in_circle++; 
        }
    }
    
    pthread_mutex_lock(&count_mutex);
    total_points_in_circle += local_points_in_circle;
    pthread_mutex_unlock(&count_mutex);
    
    pthread_exit(NULL);
}

double run_multi_thread_shared(int num_threads) {
    long long points_per_thread = N_POINTS / num_threads;
    
    pthread_t threads[MAX_THREADS]; 
    thread_data_t thread_data[MAX_THREADS];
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
        
        rc = pthread_create(&threads[i], NULL, monte_carlo_thread_shared, (void *)&thread_data[i]);
        if (rc) {
            fprintf(stderr, "Lỗi: pthread_create trả về %d\n", rc);
            exit(EXIT_FAILURE);
        }
    }

    for (i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    clock_gettime(CLOCK_MONOTONIC, &end);

    execution_time_sec = (end.tv_sec - start.tv_sec) + 
                         (end.tv_nsec - start.tv_nsec) / 1000000000.0;
                         
    return execution_time_sec;
}

int main(int argc, char *argv[]) {
    double Tn_prime; 
    double pi_estimate;
    int num_threads;
    
    if (pthread_mutex_init(&count_mutex, NULL) != 0) {
        printf("Lỗi: Khởi tạo Mutex thất bại\n");
        return 1;
    }

    printf("--- APPROACH 3: MULTI-THREAD (SHARED MUTEX OPTIMIZED) ---\n");
    printf("Thử nghiệm với số điểm: %lld\n", N_POINTS);
    printf("| Số luồng (N) | Thời gian (T'_n) |\n");
    printf("|--------------|-----------------|\n");

    int thread_counts[] = {2, 4, 8, 16, 32, 64}; 
    int num_experiments = sizeof(thread_counts) / sizeof(thread_counts[0]);

    for (int j = 0; j < num_experiments; j++) {
        num_threads = thread_counts[j];
        
        Tn_prime = run_multi_thread_shared(num_threads); 
        
        pi_estimate = 4.0 * ((double)total_points_in_circle / (double)N_POINTS);

        printf("| %12d | %15.6f |\n", num_threads, Tn_prime);
    }
    
    printf("\nKết quả ước tính Pi cuối cùng: %f\n", pi_estimate);

    pthread_mutex_destroy(&count_mutex);
    
    return 0;
}
