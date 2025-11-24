#include<iostream>
#include<vector>
#include<algorithm>
#include<string>

using namespace std;

struct process{
    string name;
    int at ;
    int bt;
    int ct , tat , wt , remain;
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
        p[i].remain = p[i].bt;    // imp
    }
    sort(p.begin(), p.end(), [](const process &a, const process &b) {
        return a.at < b.at;
    });

    int currenttime=0 ;
    int completed =0 ;
    while(completed < n){
        int idx = -1;
        int minremain = 1e9;
        for(int i =0 ; i< n ; i++){
            if(!p[i].completed && p[i].at <= currenttime && p[i].remain< minremain){
                minremain = p[i].remain;
                idx = i;
            }
        }
        if(idx ==-1){
            currenttime++;
            continue;
        }
        p[idx].remain--;
        currenttime++;

        if(p[idx].remain==0){
            p[idx].completed = true;
            completed++;
            p[idx].ct = currenttime;
            p[idx].tat = p[idx].ct - p[idx].at;
            p[idx].wt = p[idx].tat - p[idx].bt;
        }
    }
    cout << "\nProcess\tAT\tBT\tCT\tTAT\tWT\n";
    for (auto &pr : p) {
        cout << pr.name << "\t" << pr.at << "\t" << pr.bt << "\t"
             << pr.ct << "\t" << pr.tat << "\t" << pr.wt << "\n";
    }
}
