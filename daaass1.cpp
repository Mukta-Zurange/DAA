#include <iostream>
using namespace std;

struct Item {
    int index;
    float profit, weight, ratio;
};

// Merge function for merge sort
void merge(Item arr[], int left, int mid, int right) {
    int n1 = mid - left + 1;
    int n2 = right - mid;

    Item L[n1], R[n2];
    for (int i = 0; i < n1; i++)
        L[i] = arr[left + i];
    for (int i = 0; i < n2; i++)
        R[i] = arr[mid + 1 + i];

    int i = 0, j = 0, k = left;

    // Sort in descending order of ratio
    while (i < n1 && j < n2) {
        if (L[i].ratio >= R[j].ratio)
            arr[k++] = L[i++];
        else
            arr[k++] = R[j++];
    }

    while (i < n1)
        arr[k++] = L[i++];
    while (j < n2)
        arr[k++] = R[j++];
}

// Merge Sort
void mergeSort(Item arr[], int left, int right) {
    if (left < right) {
        int mid = (left + right) / 2;
        mergeSort(arr, left, mid);
        mergeSort(arr, mid + 1, right);
        merge(arr, left, mid, right);
    }
}

int main() {
    int n;
    float m;

    cout << "Enter number of items: ";
    cin >> n;

    Item items[n];
    cout << "Enter profits and weights:\n";
    for (int i = 0; i < n; i++) {
        cout << "Profit of item " << i + 1 << ": ";
        cin >> items[i].profit;
        cout << "Weight of item " << i + 1 << ": ";
        cin >> items[i].weight;
        items[i].ratio = items[i].profit / items[i].weight;
        items[i].index = i;
    }

    cout << "Enter knapsack capacity: ";
    cin >> m;

    // Sort items by profit/weight ratio using merge sort
    mergeSort(items, 0, n - 1);

    float x[n] = {0.0};
    float totalProfit = 0.0;
    float capacity = m;

    for (int i = 0; i < n; i++) {
        if (items[i].weight <= capacity) {
            x[items[i].index] = 1;
            totalProfit += items[i].profit;
            capacity -= items[i].weight;
        } else {
            x[items[i].index] = capacity / items[i].weight;
            totalProfit += x[items[i].index] * items[i].profit;
            break;
        }
    }

    cout << "\nItem Fractions taken (original order):\n";
    for (int i = 0; i < n; i++) {
        cout << "Item " << i + 1 << ": " << x[i] << endl;
    }

    cout << "\nMaximum Profit: " << totalProfit << endl;

    return 0;
}

