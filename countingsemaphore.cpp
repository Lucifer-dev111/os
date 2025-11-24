#include<iostream>
#include<vector>
#include<algorithm>
#include<queue>

using namespace std;

struct semaphore{
    int value;
    queue<int> sl;
};
void down(int id , semaphore &s){
    s.value--;
    if(s.value<0){
        s.sl.push(id);
        cout<<"process"<<id<<"is suspended"<<endl;
    }
    else{
        cout<<"process"<<id<<"running"<<endl;
    }
}
void up(semaphore &s){
    s.value++;
    if(s.value <=0 && !s.sl.empty()){
        int resumed = s.sl.front();
        s.sl.pop();
        cout<<"process"<<resumed<<"is resumed"<<endl;
    }
    else{
        cout<<"no process waiting - semaphore incremented"<<endl;
    }
}
int main(){
int n ;
cout<<"enter the number of procesess";
cin>>n;
semaphore s;
cout<<"enter the intial value of semaphore";
cin>>s.value;
vector<int> ids(n);
for(int i =0 ; i<n ; i++){
    ids[i] = i+1;
}
for(int id :ids){
        down(id, s);
    }
for(int i =0 ; i< n ;i++){
      up(s);
    }
}