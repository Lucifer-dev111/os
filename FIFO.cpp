#include<iostream>
#include<deque>
#include<algorithm>
#include<vector>
using namespace std;
int main(){
    int n;
    cout << "Enter number of page references: ";
    cin >> n;
    vector<int> arr(n);
    cout << "Enter page reference string: ";
    for(int i = 0; i < n; i++) cin >> arr[i];
    int pframe;
    cout << "Enter number of page frames: ";
    cin >> pframe;

    deque<int> q;
    int fault = 0;

    for (int page : arr) {
        auto itr = find(q.begin(), q.end(), page);

        if (itr == q.end()) { // PAGE FAULT
            fault++;

            if (q.size() == pframe) {
                q.pop_front();   // FIFO -> remove oldest page
            }
            q.push_back(page);    // insert new page
        }
        // FIFO does NOTHING if page already exists (no reordering)
    }

    cout << "\nTotal FIFO Page Faults = " << fault << endl;
    return 0;
}
