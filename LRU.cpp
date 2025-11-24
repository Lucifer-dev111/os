#include<iostream>
#include<deque>
#include<algorithm>

using namespace std;

int main(){
    int n;
    cout << "Enter number of page references: ";
    cin >> n;
    vector<int> arr(n);
    for(int i = 0; i < n; i++) cin >> arr[i];

    int pframe;
    cout<<"enter the number of page frames ";
    cin>>pframe;
    deque<int> q(pframe);
    int fault =0;

    for (int i :arr){
        auto itr = find(q.begin() , q.end() , i);
        if(itr ==q.end()){
            fault++;
            if(q.size() == pframe){
                q.pop_front();
            }
            q.push_back(i);   
        }
        else{
            q.erase(itr);
            q.push_back(i);
        }
    }
    cout << "\nTotal LRU Page Faults = " << fault << endl;
    return 0;
}