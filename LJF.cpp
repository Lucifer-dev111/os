#include<iostream>
#include<vector>
#include<algorithm>
#include<string>

using namespace std;

struct process{
    string name;
    int at ;
    int bt;
    int ct , tat , wt;
    bool completed =false;
};

int main(){
    int n ;
    cout<<"enter the number of process "<<endl;
    cin>>n;
    vector<process> p(n); 
    for (int i =0 ; i<n ;i++){
        p[i].name = "p"+ to_string(i+1);
        cout<<"enter the at of process"<<p[i].name<<":";
        cin>>p[i].at;
        cout<<"enter the bt of process"<<p[i].name<<":";
        cin>>p[i].bt;
    }

    stable_sort(p.begin() , p.end() ,[](const process &a , const process &b){
        if(a.at == b.at){
            return a.bt>b.bt;
        }
        return a.at<b.at;
    });
    int currenttime =0 ;
    int completed = 0;
    while(completed< n){
        int idx = -1;
        int minbt = 1e9;
        for(int i =0 ; i< n ; i++){
            if(!p[i].completed && p[i].at <= currenttime){
                if(idx==-1 || p[i].bt > p[idx].bt){
                    idx = i;
                }
            }
        }
        if(idx ==-1){
            currenttime++;
            continue;
        }
        currenttime +=p[idx].bt;
        p[idx].ct = currenttime;
        p[idx].tat = p[idx].ct - p[idx].at;
        p[idx].wt = p[idx].tat - p[idx].bt;
        p[idx].completed = true;
        completed++;

    }
    cout << "\nProcess\tAT\tBT\tCT\tTAT\tWT\n";
    for (int i = 0; i < n; i++) {
        cout << p[i].name << "\t"
             << p[i].at << "\t"
             << p[i].bt << "\t"
             << p[i].ct << "\t"
             << p[i].tat << "\t"
             << p[i].wt << "\n";
    }


}
