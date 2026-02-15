#include <stdio.h>
#include <time.h>

// Функция возвращает время в микросекундах
long long get_usec() {
    struct timespec ts;
    // Используем CLOCK_MONOTONIC_RAW для максимальной точности
    clock_gettime(CLOCK_MONOTONIC_RAW, &ts);
    return (long long)ts.tv_sec * 1000000LL + (ts.tv_nsec / 1000LL);
}

int main() {
    long long start, end;

    start = get_usec();

    // Код, время выполнения которого измеряем
    for (volatile int i = 0; i < 10000000; i++); 

    end = get_usec();

    printf("Затрачено времени: %lld мкс\n", end - start);
    
    return 0;
}

