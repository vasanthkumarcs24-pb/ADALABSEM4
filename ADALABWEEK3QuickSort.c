#include<stdio.h>
#include<unistd.h>
#include<stdlib.h>
#include<time.h>




void swap(int *a,int *b)
{
    int temp = *a;
    *a = *b;
    *b = temp;
}

int main()
{

    int n;
    printf("-----QUICK SORT-----");
    printf("Enter the number of elements in the array to sort");
    scanf("%d",&n);


    int a[n];

    Srand(time(NULL));


    for(int i = 0;i<n;i++){
        a[i] = rand()%10000;
    }
    clock_t start = clock();
    quicksort(a,0,n-1);
    clock_t end = clock();

    double time_taken = (double)(end - start)/(CLOCKS_PER_SEC);

    printf("Time taken : %f seconds\n",time_taken);


}

void quicksort(int a[],int low,int high)
{
        int j;
    if(low < high){

          j = partition( a,low,high);
    }

    sleep(0.2);
    quicksort(a,low,j-1);
    quicksort(a,j+1,high);

}

int partition(int a[],int low,int high)
{

    int i = low;
    int j = high + 1;

    int pivot = a[low];
   while(i<j){

     do{i++};while( i < = high && pivot > = a[i]);

     do{j--};while(pivot < a[j]);

        if(i < j){
            swap(&a[i],&a[j]);
        }}
        swap(&a[j],&a[low]);
   return j;
   }










