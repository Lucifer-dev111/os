#include<iostream>
#include<queue>
#include<algorithm>
#include<vector>
#include<string>
using namespace std;
struct semaphore{
    int value;
    queue<int> sl ;
};
void wait(int id , semaphore &s){
    if(s.value==1){
        s.value =0;
        cout<<"process"<<id<<"is running"<<endl;
    }
    else{
        s.sl.push(id);
        cout<<"process"<<id<<"is suspended"<<endl;
    }
}
void up(semaphore &s){
    if(!s.sl.empty()){
        int resumed = s.sl.front();
        s.sl.pop();
       // s.value = 0;   // lock semaphore for resumed process
        cout<<"process"<<resumed<<"is resumed"<<endl;
    }
    else{
        s.value =1 ;
        cout<<"no process waiting - semaphore incremented"<<endl;
    }
}
int main(){
    int n ;
    cout<<"enter the number of processes";
    cin>>n ;
    semaphore s;
    s.value =1 ;
    vector<int> ids(n);
    for(int i =0 ; i< n ; i++){
        ids[i] = i+1;
    }
    for(int id:ids){
        wait(id , s);
    }
    for(int id:ids){
        up(s);
    }
}