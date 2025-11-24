#include<iostream>
#include<algorithm>
#include<deque>
#include<vector>

using namespace std;

int main(){
    int arr[] = { 5, 0, 1, 3, 2, 4, 1, 0, 5 };
    int pframe;
    cout<<"enter the number of page frames";
    cin>>pframe;

    deque<int> q;
    vector<int> freq (1000,0);
    int faults =0;

    for(int i : arr){
        auto itr = find(q.begin() , q.end() , i);
        if(itr == q.end()){
            faults++;
            if(q.size() == pframe){
                int remove = q.front();
                for(int x: q){
                    if(freq[x] < freq[remove]){
                        remove = x;
                    }
                }
                q.erase(find(q.begin() , q.end() , remove));
            }
            q.push_back(i);
            freq[i] = 1;
        }
        else{
            // page hit → just update frequency
            freq[i]++;
        }
    }
    cout << "\nTotal LFU Page Faults = " << faults << endl;
    return 0;
}