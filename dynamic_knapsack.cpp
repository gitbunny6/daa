#include <iostream>
#include <algorithm>
using namespace std;

struct item {
    int w;  // weight
    int v;  // value
};

int knapsack_01(item arr[], int n, int W) {
    int dp[n+1][W+1];

    // Build DP table
    for (int i = 0; i <= n; i++) {
        for (int w = 0; w <= W; w++) {
            if (i == 0 || w == 0)
                dp[i][w] = 0;
            else if (arr[i-1].w <= w)
                dp[i][w] = max(arr[i-1].v + dp[i-1][w - arr[i-1].w],
                               dp[i-1][w]);
            else
                dp[i][w] = dp[i-1][w];
        }
    }

    // Optional: print the selected items
    cout << "\nSelected items:\n";
    int res = dp[n][W];
    int w = W;
    for (int i = n; i > 0 && res > 0; i--) {
        if (res == dp[i-1][w])
            continue; // item not included
        else {
            cout << "Item " << i << " (W=" << arr[i-1].w << ", V=" << arr[i-1].v << ")\n";
            res -= arr[i-1].v;
            w -= arr[i-1].w;
        }
    }

    return dp[n][W];
}

int main() {
    int n, W;
    cout << "Enter number of items: ";
    cin >> n;
    item arr[n];
    cout << "Enter weight and value of each item:\n";
    for (int i = 0; i < n; i++) {
        cin >> arr[i].w >> arr[i].v;
    }
    cout << "Enter capacity of knapsack: ";
    cin >> W;

    int maxVal = knapsack_01(arr, n, W);
    cout << "\nMaximum value that can be obtained = " << maxVal << endl;

    return 0;
}
