#include <iostream>
#include <vector>
using namespace std;

int knapsack(int W, const vector<int>& wt, const vector<int>& val, int n, vector<int>& selected) {
    vector<vector<int>> dp(n + 1, vector<int>(W + 1, 0));

    for (int i = 1; i <= n; i++) {
        for (int w = 1; w <= W; w++) {
            if (wt[i - 1] <= w)
                dp[i][w] = max(val[i - 1] + dp[i - 1][w - wt[i - 1]], dp[i - 1][w]);
            else
                dp[i][w] = dp[i - 1][w];
        }
    }

    int w = W;
    for (int i = n; i > 0; i--) {
        if (dp[i][w] != dp[i - 1][w]) {
            selected[i - 1] = 1;
            w -= wt[i - 1];
        } else {
            selected[i - 1] = 0;
        }
    }

    return dp[n][W];
}

int main() {
    int n, W;
    cout << "Enter number of items: ";
    cin >> n;

    vector<int> wt(n), val(n);
    cout << endl;

    for (int i = 0; i < n; i++) {
        cout << "Enter weight and value for Item " << i + 1 << ": ";
        cin >> wt[i] >> val[i];
    }

    cout << "\nEnter capacity of knapsack: ";
    cin >> W;

    vector<int> selected(n, 0); // 0 or 1 for each item

    int maxValue = knapsack(W, wt, val, n, selected);

    cout << "\nMaximum value that can be put in knapsack = " << maxValue << endl;

    cout << "Items selected: ";
    for (int i = 0; i < n; i++)
        cout << selected[i] << " ";
    cout << endl;

    return 0;
}
