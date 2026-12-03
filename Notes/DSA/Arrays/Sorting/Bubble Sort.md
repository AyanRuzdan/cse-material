# Bubble Sort
**Time Complexity: $O(n^2)$**
Bubble sort is the simplest sorting algorithm that works by repeatedly swapping the adjacent elements if they are in the wrong order. This algorithm is not suitable for large data sets as its average and worst case time complexity is quite high.
## Approach
```cpp
//let the array be
{5,1,4,2,8}
//after FIRST PASS we shift 5 to its position by repeated swapping
{1,5,4,2,8} //swapped 1 & 5
{1,4,5,2,8} //swapped 4 & 5
{1,4,2,5,8} //swapped 2 & 5
{1,4,2,5,8} //no swap required
//SECOND PASS
{1,4,2,5,8} //1 & 4 are okay
{1,2,4,5,8} //swapped 2 & 4
{1,2,4,5,8} //4 & 5 are okay
{1,2,4,5,8} //5 & 8 are fine
//THIRD PASS
{1,2,4,5,8} //1 & 2 are fine
{1,2,4,5,8} //2 & 4 are fine
{1,2,4,5,8} //4 & 5 are fine
{1,2,4,5,8} //5 & 8 are fine
```
---
## Code
```cpp
#include <bits/stdc++.h>
using namespace std;

// function to bubble sort the array
void bubbleSort(int arr[], int size)
{
    int i, j;
    // outer loop
    for (i = 0; i < size; i++)
    {
        // inner loop
        for (j = 0; j < size - i - 1; j++)
        {
            // if elemet is smaller that the next one
            if (arr[j] > arr[j + 1])
            {
                // then swap the elements
                swap(arr[j], arr[j + 1]);
            }
        }
    }
}

// function to print the array
void printArray(int arr[], int size)
{
    for (int i = 0; i < size; i++)
    {
        cout << arr[i] << " ";
    }
}

// driver function
int main()
{
    // initialise array
    int arr[] = {7, 8, 3, 9, 1, 3};
    int n = sizeof(arr) / sizeof(arr[0]);
    bubbleSort(arr, n); // call bubble sort
    cout << "Sorted array is : ";
    printArray(arr, n);
}
```
## Approach 2 (Optimized Bubble Sort)
In the standard Bubble Sort, the outer loop always completes all passes even if the array becomes sorted early.

We can optimize it by introducing a `swapped` boolean flag:
- Before each pass, set `swapped = false`.
- If any adjacent elements are swapped during the inner loop, set `swapped = true`.
- If `swapped` is still `false` at the end of a pass, the array is already sorted, so we `break` out of the loop early.

- **Best Case Time Complexity:** $O(n)$ (when the array is already sorted)
- **Average / Worst Case Time Complexity:** $O(n^2)$
- **Space Complexity:** $O(1)$

### Code
```cpp
#include <bits/stdc++.h>
using namespace std;

void bubbleSortOptimized(int arr[], int size)
{
    for (int i = 0; i < size - 1; i++)
    {
        bool swapped = false;
        for (int j = 0; j < size - i - 1; j++)
        {
            if (arr[j] > arr[j + 1])
            {
                swap(arr[j], arr[j + 1]);
                swapped = true;
            }
        }
        // If no two elements were swapped, the array is already sorted
        if (!swapped)
            break;
    }
}

void printArray(int arr[], int size)
{
    for (int i = 0; i < size; i++)
    {
        cout << arr[i] << " ";
    }
}

int main()
{
    int arr[] = {7, 8, 3, 9, 1, 3};
    int n = sizeof(arr) / sizeof(arr[0]);
    bubbleSortOptimized(arr, n);
    cout << "Sorted array is : ";
    printArray(arr, n);
    return 0;
}
```
