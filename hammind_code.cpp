#include<bits/stdc++.h>
using namespace std;


int count(int n){
    int r = 0;
    while((1<<r) < n+r+1) r++;
    return r;
}

int find(vector<int>& dataword){
    int r = 0, n = dataword.size();
    while((1<<r) < n+1) r++;

    int ans = 0;

    for(int i=0;i<r;i++){
        int pos = (1<<i);
        int ones = 0;
        for(int j=1;j<n;j++){
            if(j & pos) ones += dataword[j];
        }
        if(ones%2==1) ans += pos;
    }

    if(ans==0) return -1;
    return ans;
}

int main(){
    int n; cin >> n;
    vector<int> data(n+1);
    for(int i=1;i<=n;i++) cin >> data[i];
    
    int count_r_bits = count(n);
    // cout << count_r_bits << endl;
    int sz = n+count_r_bits+1;
    vector<int> dataword(sz, -1);

    // prepare data word
    int idx = 1;
    for(int i=1;i<sz; i++){
        if((i&(i-1))!=0){
            dataword[i] = data[idx++];
        }
    }

    
    for(int i=0;i<count_r_bits;i++){
        int pos = (1<<i);
        int ones = 0;
        for(int j=1;j<sz;j++){
            if(j==pos) continue;
            if(j & pos) ones += dataword[j];
        }
        dataword[pos] = (ones%2==0)?0:1;
    }
    // for(auto it: dataword) cout << it << " ";
    
    // dataword[2] = 1-dataword[2];

    int finderror = find(dataword);
    if(finderror==-1){
        cout << "No error " << endl;
    }else{
        cout << "Error in " << finderror;
    }

}