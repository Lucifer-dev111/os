#include <iostream>
#include <vector>
using namespace std;

int main() {
    int n, m;
    cout << "Enter number of processes and resources: ";
    cin >> n >> m;

    vector<vector<int>> alloc(n, vector<int>(m));
    vector<vector<int>> maxm(n, vector<int>(m));
    vector<int> avail(m);

    cout << "Enter allocation matrix:\n";
    for(int i = 0; i < n; i++)
        for(int j = 0; j < m; j++)
            cin >> alloc[i][j];

    cout << "Enter max matrix:\n";
    for(int i = 0; i < n; i++)
        for(int j = 0; j < m; j++)
            cin >> maxm[i][j];

    cout << "Enter available resources:\n";
    for(int i = 0; i < m; i++)
        cin >> avail[i];

    vector<vector<int>> need(n, vector<int>(m));
    for(int i = 0; i < n; i++)
        for(int j = 0; j < m; j++)
            need[i][j] = maxm[i][j] - alloc[i][j];

    vector<bool> finish(n, false);
    vector<int> safeSeq(n);
    int done = 0, idx = 0;

    while(done < n) {
        bool found = false;
        for(int i = 0; i < n; i++) {
            if(!finish[i]) {
                bool ok = true;
                for(int j = 0; j < m; j++)
                    if(need[i][j] > avail[j]) { ok = false; break; }

                if(ok) {
                    for(int j = 0; j < m; j++)
                        avail[j] += alloc[i][j];
                    safeSeq[idx++] = i;
                    finish[i] = true;
                    done++;
                    found = true;
                }
            }
        }

        if(!found) {
            cout << "System is NOT in safe state (Deadlock possible).\n";
            return 0;
        }
    }

    cout << "\nSystem is in SAFE state.\nSafe Sequence: ";
    for(int i = 0; i < n; i++)
        cout << "P" << safeSeq[i] + 1 << " ";
    cout << endl;
    return 0;
}
