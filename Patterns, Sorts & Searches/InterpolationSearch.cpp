#include <iostream>
using namespace std;

int interpolationSearch(int arr[], int size, int target) {
    int left = 0;
    int right = size - 1;

    while (left <= right && target >= arr[left] && target <= arr[right]) {
        // Prevent division by zero when all remaining elements are equal
        if (arr[left] == arr[right]) {
            if (arr[left] == target) {
                return left;
            }
            return -1;
        }

        // Estimate position based on value distribution
        int pos = left + (((double)(right - left) / (arr[right] - arr[left])) * (target - arr[left]));

        if (arr[pos] == target) {
            return pos; // Target found at index pos
        }
        if (arr[pos] < target) {
            left = pos + 1; // Target lies in the right sub-array
        } else {
            right = pos - 1; // Target lies in the left sub-array
        }
    }

    return -1; // Target not found
}

int main() {
    int arr[] = {2, 5, 8, 12, 16, 23, 38, 56, 72, 91};
    int size = sizeof(arr) / sizeof(arr[0]);
    int target = 23;

    int result = interpolationSearch(arr, size, target);

    if (result != -1) {
        cout << "Element found at index " << result << endl;
    } else {
        cout << "Element not found in the array" << endl;
    }

    return 0;
}
