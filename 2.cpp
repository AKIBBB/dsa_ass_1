#include <iostream>
using namespace std;

long long mergeAndCount(int arr[], int temp[], int left, int mid, int right) {
    int i = left;    
    int j = mid + 1; 
    int k = left;    
    long long violations = 0;
    while (i <= mid && j <= right) {
        if (arr[i] <= arr[j]) {
            temp[k++] = arr[i++];
        } else {
            temp[k++] = arr[j++];
            violations += (mid - i + 1);
        }
    }
    while (i <= mid) {
        temp[k++] = arr[i++];
    }
    while (j <= right) {
        temp[k++] = arr[j++];
    }
    for (i = left; i <= right; i++) {
        arr[i] = temp[i];
    }
    return violations;
}

long long countViolations(int arr[], int temp[], int left, int right) {
    long long violations = 0;
    if (left < right) {
        int mid = left + (right - left) / 2;
        violations += countViolations(arr, temp, left, mid);
        violations += countViolations(arr, temp, mid + 1, right);
        violations += mergeAndCount(arr, temp, left, mid, right);
    }
    return violations;
}

int main() {
    int n;
    if (!(cin >> n)) return 0;
    int* arr = new int[n];
    int* temp = new int[n];
    for (int i = 0; i < n; i++) {
        cin >> arr[i];
    }
    cout << countViolations(arr, temp, 0, n - 1) << endl;
}