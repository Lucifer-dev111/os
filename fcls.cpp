#include<iostream>
#include<vector>
#include<algorithm>
#include<string>

using namespace std;

struct process{
    string name;
    int at;
    int bt;
};

int main(){
    int n;
    cout<<"enter the number of processes";
    cin>>n;
    vector<process> p(n);
    for (int i =0 ; i<n ; i++){
        p[i].name = "p"+ to_string(i+1);
        cout<<"enter the at of process "<<p[i].name<<":";
        cin>>p[i].at;
        cout<<"enter the bt of process"<<p[i].name<<":";
        cin>>p[i].bt;
    }
     stable_sort(p.begin() , p.end() ,[](const process &a , const process &b){
        return a.at<b.at;
    });
    vector<int> ct(n) , tat(n) , wt(n);
    ct[0] = p[0].at + p[0].bt;
    for(int i =1 ; i<n ; i++){
        if(ct[i-1] < p[i].at){
            ct[i] = p[i].at + p[i].bt;
        }
        else{
            ct[i] = ct[i-1] + p[i].bt;
        }
    }
    for(int i =0 ; i< n ; i++){
        tat[i] = ct[i] - p[i].at;
        wt[i] = tat[i] - p[i].bt;
    }
    cout<<"\nprocess\tat\tbt\tct\ttat\twt\n";
    for(int i =0 ; i<n ; i++){
        cout<<p[i].name<<"\t"
            <<p[i].at<<"\t"
            <<p[i].bt<<"\t"
            <<ct[i]<<"\t"
            <<tat[i]<<"\t"
            <<wt[i]<<"\n";
    }
}



