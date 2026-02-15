#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <sys/time.h>
#include <math.h>
#include <stdint.h>
#define VAL 10000000
#define NUM 50000000
#define ELEM 1000

int line_search(int *, int, int);
int bin_search(int  *a, int n, int key);
int exp_search(int *a, int n, int key);
void merge_sort(int *a, int l, int r);
void merge(int *arr, int l, int m, int r);
void print_a(int *arr, int n);
void one_table(int *, int n);
void two_table(int *, int n, int x);

double get_t(struct timespec start, struct timespec end) {
    long long seconds = end.tv_sec - start.tv_sec;
    long long nanoseconds = end.tv_nsec - start.tv_nsec;
    
    long long total_ns = seconds * 1000000000LL + nanoseconds;
    
    // Возвращаем микросекунды 
    return (double)total_ns / 1000.0;
}
int getrand(int min, int max)
{
    return (double)rand() / (RAND_MAX + 1.0) * (max - min) + min;
}

int main(){
    int i;
    int n = NUM;
    int x = ELEM;
    srand(time(NULL));
    
    int *arr = (int*)malloc(sizeof(int)*n);
    for(i=0; i<n; i++){
        arr[i]=getrand(0, VAL);
    }
    one_table(arr, n);
//    two_table(arr, n, x);
    free(arr);
}

void one_table(int *arr, int n){

    printf("\n-----TABLE 1-----");
    int key = getrand(0, VAL);
    printf("\nkey%dkey\n", key);

    struct timespec start, end;
    clock_gettime(CLOCK_MONOTONIC_RAW, &start);
    int place1 = line_search(arr, n, key);
    clock_gettime(CLOCK_MONOTONIC_RAW, &end);
    printf("\nВремя линейного поиска при количистве %d элементов: time: %.3f; place: %d\n", n, get_t(start, end), place1);
    
    printf("!Сортировка слиянием началось!\n");
    merge_sort(arr, 0, n-1);
    printf("!Сортировка слиянием закончилось!\n");
    
//    print_a(arr, n);

    clock_gettime(CLOCK_MONOTONIC_RAW, &start);
    int place2 = bin_search(arr, n, key);
    clock_gettime(CLOCK_MONOTONIC_RAW, &end);
    printf("\nВремя бинарного поиска при количистве %d элементов: time: %.3f; place: %d\n", n, get_t(start, end), place2);

    clock_gettime(CLOCK_MONOTONIC_RAW, &start);
    int place3 = exp_search(arr, n, key);
    clock_gettime(CLOCK_MONOTONIC_RAW, &end);
    printf("\nВремя экспоненциального поиска при количистве %d элементов: time: %.3f; place: %d\n", n, get_t(start, end), place3);

}

void two_table(int *arr, int n, int x){
    printf("\n-----TABLE 2-----");
    int i,j;
    struct timespec start, end;
    int *keys = (int*)malloc(sizeof(int)*x);
    for(i=0; i<x; i++){
        keys[i] = getrand(0, VAL);
    }
        //printf("\nkey%dkey\n", key);
      
    clock_gettime(CLOCK_MONOTONIC_RAW, &start);
    for(i=0; i<x; i++){
        line_search(arr, n, keys[i]);
    } clock_gettime(CLOCK_MONOTONIC_RAW, &end);
        printf("\nВремя линейного поиска при количистве %d элементов и ключей %d: time: %.3f\n", n, x, get_t(start,end));
   

     
    clock_gettime(CLOCK_MONOTONIC_RAW, &start);
    merge_sort(arr, 0, n-1);
    clock_gettime(CLOCK_MONOTONIC_RAW, &end);
    printf("\nВремя сортировки: %.3f\n", get_t(start,end));
    
//    print_a(arr, n);

    clock_gettime(CLOCK_MONOTONIC_RAW, &start);
    for(i=0; i<x; i++){
        bin_search(arr, n, keys[i]);
    }clock_gettime(CLOCK_MONOTONIC_RAW, &end);

    printf("\nВремя бинарного поиска при количистве %d элементов и ключей %d: time: %.3f\n", n,x,get_t(start,end));


    clock_gettime(CLOCK_MONOTONIC_RAW, &start);
    for(i=0; i<x; i++){
        exp_search(arr, n, keys[i]);
    }clock_gettime(CLOCK_MONOTONIC_RAW, &end);

    printf("\nВремя экспоненциального поиска при количистве %d элементов и ключей %d: time: %.3f\n", n, x,get_t(start,end));
 
        
}

int line_search(int *a, int n, int x)
{
    for (int i = 0; i < n; i++) {
        if (a[i] == x)
            return i;
        }
    return -1;
}
int bin_search(int *a, int n, int key){
    int low = 0;
    int high = n;
    int mid;
    while(low <= high){
        mid = (low+high)/2;
        if (a[mid] == key)
            return mid;
        else if (key > a[mid])
            low=mid+1;
        else high=mid-1;

    }
    return -1;
}
int bin_search_exp(int *a, int key, int low, int high){
    while(low <= high){
        int mid = low+(high-low)/2;
        if (a[mid] == key)
            return mid;
        else if (key > a[mid])
            low=mid+1;
        else high=mid-1;

    }
    return -1;
}
int exp_search(int *arr, int n, int key) {
    if (n == 0) return -1;
    if (arr[0] == key) return 0;
    int i = 1;
    while (i<n && arr[i]<=key) { //экспоненциальное увеличение
        i <<= 2;//побитовый сдвиг вместо умножения
    }
    int low = i>>2;//i/2
    int high = (i<n)?i : n-1;
    if(high - low < 32){
        for(int j = low; j<=high; j++){
            if(arr[j]==key) return j;
        }
        return -1;
    }

    //бинарный поиск в найденом интервале
    return bin_search_exp(arr, key, low, high);
}
void merge_sort(int *arr, int l, int r){
    if(l<r){
        int m = l+(r-l)/2; //середину массива ищем
        merge_sort(arr, l, m);//сортировка левой
        merge_sort(arr, m+1, r);//сортировка правой 
        merge(arr, l, m, r);//слияние
    }

}
void merge(int *arr, int l, int m, int r) {
    int i, j, k;
    int n1 = m-l+1;
    int n2 = r-m;
    int *L = (int*)malloc(n1*sizeof(int));
    int *R = (int*)malloc(n2*sizeof(int));

    // Копирование данных во временные массивы
    for (i=0; i<n1; i++) L[i]=arr[l+i];
    for (j=0; j<n2; j++) R[j]=arr[m+1+j];

    // Слияние временных массивов
    i=0; j=0; k=l;
    while (i<n1 && j<n2) {
        if (L[i]<=R[j]) {
            arr[k]=L[i];
            i++;
        } else {
            arr[k]=R[j];
            j++;
        }
        k++;
    }
    // Копирование оставшихся элементов
    while (i<n1) {
        arr[k]=L[i];
        i++;k++;
    }
    while (j < n2) {
        arr[k]=R[j];
        j++; k++;
    }
    free(L); 
    free(R);
}
void print_a(int *arr, int n){
    for(int i = 0; i<n; i++){
        printf("%d\n", arr[i]);
    }
}
