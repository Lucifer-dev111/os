#include<iostream>
#include<vector>
#include<algorithm>
#include<queue>
#include<string>
using namespace std;

struct process{
    string name;
    int at,bt,ct,tat,wt,remain;
    bool completed = false;
};
int main(){
    int n , tq;
    cout<<"enter the number of processes and time quantum ";
    cin>>n >> tq;
    vector<process> p(n);
    for(int i =0 ; i < n ; i++){
        p[i].name = "p "+ to_string(i+1);
        cout<<"enter the at of "<<p[i].name <<":";
        cin>>p[i].at;
        cout<<"enter the bt of "<<p[i].name <<":";
        cin>>p[i].bt;

        p[i].remain = p[i].bt;
    }
    stable_sort(p.begin(), p.end() , [](const process &a , const process &b){
        return a.at< b.at;
    });
    queue<int> q;
    int currenttime = 0;
    int completed =0 ;
    int i =0;
    while(i<n && p[i].at <=currenttime){
        q.push(i);
        i++;
    }

    while(completed < n ){
        if(q.empty()){
            if(i<n){
                currenttime = max(currenttime , p[i].at);
            }
            while(i< n && p[i].at <= currenttime){
                q.push(i);
                i++;
            }
            continue;
        }
        int idx = q.front();
        q.pop();

        int exec = min(tq,p[idx].remain);
        p[idx].remain-=exec;
        currenttime+=exec;
        while(i<n && p[i].at <= currenttime){
            q.push(i);
            i++;
        }
         if(p[idx].remain >0){
            q.push(idx);
        }else{
            p[idx].completed = true;
            completed++;
            p[idx].ct = currenttime;
            p[idx].tat = p[idx].ct - p[idx].at;
            p[idx].wt = p[idx].tat - p[idx].bt;
        }
    }
    cout << "\nProcess\tAT\tBT\tCT\tTAT\tWT\n";
    for (auto &pt : p) {
        cout << pt.name << "\t" << pt.at << "\t" << pt.bt << "\t"
             << pt.ct << "\t" << pt.tat << "\t" << pt.wt << "\n";
    }


}
