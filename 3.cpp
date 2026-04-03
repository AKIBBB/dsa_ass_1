#include <iostream>
using namespace std;

void merge(int arr[], int temp[], int left, int mid, int right) {
    int i = left;   
    int j = mid + 1; 
    int k = left;    

    while (i <= mid && j <= right) {
        if (arr[i] >= arr[j]) {
            temp[k++] = arr[i++];
        } else {
            temp[k++] = arr[j++];
        }
    }
    while (i <= mid) temp[k++] = arr[i++];
    while (j <= right) temp[k++] = arr[j++];
    for (i = left; i <= right; i++) {
        arr[i] = temp[i];
    }
}

void mergeSort(int arr[], int temp[], int left, int right) {
    if (left < right) {
        int mid = left + (right - left) / 2;
        mergeSort(arr, temp, left, mid);
        mergeSort(arr, temp, mid + 1, right);
        merge(arr, temp, left, mid, right);
    }
}

int main() {
    int nums[] = {3, 2, 1, 5, 6, 4};
    int n = sizeof(nums) / sizeof(nums[0]);
    int k ;
    cin>> k;
    int* temp = new int[n];
    mergeSort(nums, temp, 0, n - 1);
    cout << "The " << k << "th largest element is: " << nums[k - 1] << endl;
}