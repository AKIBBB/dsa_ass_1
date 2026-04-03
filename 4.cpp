#include <iostream>
using namespace std;

int merge(int arr[], int low, int mid, int high) {
    int count = 0;
    int j = mid + 1;
    for (int i = low; i <= mid; i++) {
        while (j <= high && (long long)arr[i] > 2LL * arr[j]) {
            j++;
        }
        count += (j - (mid + 1));
    }
    int temp[1000]; 
    int i = low, k = low;
    j = mid + 1;
    while (i <= mid && j <= high) {
        if (arr[i] <= arr[j]) {
            temp[k++] = arr[i++];
        } else {
            temp[k++] = arr[j++];
        }
    }
    while (i <= mid) temp[k++] = arr[i++];
    while (j <= high) temp[k++] = arr[j++];

    for (int x = low; x <= high; x++) {
        arr[x] = temp[x];
    }

    return count;
}

int mergeSort(int arr[], int low, int high) {
    int count = 0;
    if (low < high) {
        int mid = (low + high) / 2;

        count += mergeSort(arr, low, mid);
        count += mergeSort(arr, mid + 1, high);
        count += merge(arr, low, mid, high);
    }
    return count;
}

int main() {
    //int arr[] = {1, 3, 2, 3, 1};
    int arr[]={2,4,3,5,1};
    int n = sizeof(arr) / sizeof(arr[0]);
    int result = mergeSort(arr, 0, n - 1);
    cout << "Reverse Pairs = " << result << endl;
}