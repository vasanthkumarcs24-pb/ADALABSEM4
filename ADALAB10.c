#include <stdio.h>
#include <stdlib.h>
#include <time.h>

/* Swap Function */
void swap(int *a, int *b)
{
    int temp = *a;
    *a = *b;
    *b = temp;
}

/* =========================
   TOP-DOWN HEAP
   ========================= */

void heapifyUp(int arr[], int index)
{
    int parent;

    while (index > 0)
    {
        parent = (index - 1) / 2;

        if (arr[parent] < arr[index])
        {
            swap(&arr[parent], &arr[index]);
            index = parent;
        }
        else
        {
            break;
        }
    }
}

void buildHeapTopDown(int arr[], int n)
{
    int i;

    for (i = 1; i < n; i++)
    {
        heapifyUp(arr, i);
    }
}

/* =========================
   BOTTOM-UP HEAP
   ========================= */

void heapifyDown(int arr[], int n, int index)
{
    int largest = index;
    int left = 2 * index + 1;
    int right = 2 * index + 2;

    if (left < n && arr[left] > arr[largest])
        largest = left;

    if (right < n && arr[right] > arr[largest])
        largest = right;

    if (largest != index)
    {
        swap(&arr[index], &arr[largest]);
        heapifyDown(arr, n, largest);
    }
}

void buildHeapBottomUp(int arr[], int n)
{
    int i;

    for (i = (n / 2) - 1; i >= 0; i--)
    {
        heapifyDown(arr, n, i);
    }
}

/* =========================
   HEAP SORT
   ========================= */

void heapSort(int arr[], int n)
{
    int i;

    for (i = n - 1; i > 0; i--)
    {
        swap(&arr[0], &arr[i]);
        heapifyDown(arr, i, 0);
    }
}

/* =========================
   MAIN FUNCTION
   ========================= */

int main()
{
    int sizes[] = {1000, 5000, 10000, 20000, 50000};
    int numSizes = 5;

    int i, j;

    printf("Heap Sort Time Comparison\n");
    printf("-----------------------------------------------\n");
    printf("Size\t\tTop-Down\tBottom-Up\n");
    printf("-----------------------------------------------\n");

    for (i = 0; i < numSizes; i++)
    {
        int n = sizes[i];

        int *arr1 = (int *)malloc(n * sizeof(int));
        int *arr2 = (int *)malloc(n * sizeof(int));

        /* Generate Random Numbers */
        for (j = 0; j < n; j++)
        {
            arr1[j] = rand() % 100000;
            arr2[j] = arr1[j];
        }

        clock_t start, end;
        /* -------- TOP-DOWN -------- */
        start = clock();

        buildHeapTopDown(arr1, n);
        heapSort(arr1, n);

        end = clock();

        double topDownTime =
            ((double)(end - start)) / CLOCKS_PER_SEC;

        /* -------- BOTTOM-UP -------- */
        start = clock();

        buildHeapBottomUp(arr2, n);
        heapSort(arr2, n);

        end = clock();

        double bottomUpTime =
            ((double)(end - start)) / CLOCKS_PER_SEC;

        /* Print Results */
        printf("%d\t\t%f\t%f\n",
               n,
               topDownTime,
               bottomUpTime);

        free(arr1);
        free(arr2);
    }

    return 0;
}
