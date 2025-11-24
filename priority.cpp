#include<iostream>
#include<algorithm>
#include<vector>        
#include<string>

using namespace std;
struct process{
    string name;
    int at , bt , ct , tat , wt , remain , priority;
    bool completed = false;
};
int main(){
     int n;
    cout << "Enter number of processes: ";
    cin >> n;

    vector<process> p(n);
    for (int i = 0; i < n; i++) {
        p[i].name = "P" + to_string(i + 1);
        cout << "Enter AT of " << p[i].name << ": ";
        cin >> p[i].at;
        cout << "Enter BT of " << p[i].name << ": ";
        cin >> p[i].bt;
        cout << "Enter Priority of " << p[i].name << " (higher = higher priority): ";
        cin >> p[i].priority;
        p[i].remain = p[i].bt;
    }
     stable_sort(p.begin(), p.end(), [](const process &a, const process &b) {
        return a.at < b.at;
    });
    int completed =0 ;
    int currenttime =0 ;
    while(completed < n){
        int idx =-1 ;
        int highestprio = -1;
        for(int i =0 ; i< n ; i++){
            if(p[i].at <= currenttime && !p[i].completed && p[i].priority > highestprio){
                highestprio = p[i].priority;
                idx = i;
            }
        }
        if(idx !=-1){
            p[idx].remain --;
            currenttime ++;

            if(p[idx].remain ==0){
                p[idx].completed = true;
                completed ++;
                p[idx].ct = currenttime;
                p[idx].tat = p[idx].ct - p[idx].at;
                p[idx].wt = p[idx].tat - p[idx].bt;
            }
        }
        else{
            currenttime++;
        }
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

