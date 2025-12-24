#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <limits.h>

typedef struct {
    int *array;
    int start;
    int end;
    int *min_array;
    int *max_array;
    int index;
} ThreadData;

void *find_min_max(void *arg) {
    ThreadData *data = (ThreadData *)arg;
    int local_min = data->array[data->start];
    int local_max = data->array[data->start];

    for (int i = data->start; i < data->end; i++) {
        if (data->array[i] < local_min) {
            local_min = data->array[i];
        }
        if (data->array[i] > local_max) {
            local_max = data->array[i];
        }
    }
    printf("\nPOtok %d \n", data->index);

    data->min_array[data->index] = local_min;
    data->max_array[data->index] = local_max;

    return NULL;
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Использование: %s <количество потоков> <размер массива>\n", argv[0]);
        return EXIT_FAILURE;
    }

    int thread_count = atoi(argv[1]);
    int array_size = atoi(argv[2]);

    if (thread_count <= 0 || array_size <= 0) {
        fprintf(stderr, "Ошибка: некорректные параметры.\n");
        return EXIT_FAILURE;
    }

    int *array = (int *)malloc(array_size * sizeof(int));
    if (array == NULL) {
        fprintf(stderr, "Ошибка: не удалось выделить память.\n");
        return EXIT_FAILURE;
    }

    for (int i = 0; i < array_size; i++) {
        array[i] = rand() % 100000000;
    }

    pthread_t threads[thread_count];
    ThreadData thread_data[thread_count];
    int min_array[thread_count];
    int max_array[thread_count];
    int chunk_size = array_size / thread_count;

    for (int i = 0; i < thread_count; i++) {
        thread_data[i].array = array;
        thread_data[i].start = i * chunk_size;
        thread_data[i].end = (i == thread_count - 1) ? array_size : (i + 1) * chunk_size;
        thread_data[i].min_array = min_array;
        thread_data[i].max_array = max_array;
        thread_data[i].index = i;
        pthread_create(&threads[i], NULL, find_min_max, (void *)&thread_data[i]);
    }

    for (int i = 0; i < thread_count; i++) {
        pthread_join(threads[i], NULL);
    }

    int global_min = INT_MAX;
    int global_max = INT_MIN;

    for (int i = 0; i < thread_count; i++) {
        if (min_array[i] < global_min) {
            global_min = min_array[i];
        }
        if (max_array[i] > global_max) {
            global_max = max_array[i];
        }
    }

    printf("Минимальное значение: %d\n", global_min);
    printf("Максимальное значение: %d\n", global_max);
    printf("\n");
	//for(int i = 0;i<array_size;i++){printf("%d ",array[i]);}
    free(array);
    return EXIT_SUCCESS;
}
