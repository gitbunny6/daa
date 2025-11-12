#include<iostream>
#include<algorithm>
#include<vector>
using namespace std;

struct item {
    int w, v; // weight , value
    double r; // ratio of value / weight
};

bool compare(item a, item b){
    return a.r > b.r;// comparator for sorting items in descending order
}

double knapsack_greedy(item arr[], int n, int c){
    double profit = 0.0; // initialize total profit to 0
    for(int i = 0; i<n; i++){ // loop thru all sorted items
        if(arr[i].w <= c){ // if the whole item can fit in the remaining capacity
            c -= arr[i].w; // reduce available capacity
            profit += arr[i].v; //add full value of the item
        } else{
            profit += arr[i].r * c; // take value as per remaining cap
            break; // stop
        }
    }
    return profit;
}

int main() {
    int c;
    int n;
    cout<< "enter the capcity of knapsack:";
    cin>> c;
    cout<< "enter the number of items:";
    cin>> n;
    item arr[n];
    cout<< "enter the weight and value of items:"<< endl;
    for(int i=0; i<n; i++){
        cin>> arr[i].w >> arr[i].v;
        arr[i].r = (double)arr[i].v / arr[i].w;
    }

    sort(arr, arr+ n, compare);
    cout<<"maximum profit is:"<< knapsack_greedy(arr, n, c)<< endl;
    return 0;
}
