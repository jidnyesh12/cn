#include<bits/stdc++.h>

using namespace std;

vector<int> stringToip(string ip){
    ip.push_back('.');

    vector<int> ans;
    string tmp;
    for(int i=0;i<ip.size();i++){
        if(ip[i]=='.'){
            ans.push_back(stoi(tmp));
            tmp="";
        }else{
            tmp.push_back(ip[i]);
        }
    }

    return ans;
}

vector<int> makeMask(int cidr){

    vector<int> mask(4);
    int i=0;
    while(cidr>0){
        if(cidr>8){
            mask[i++] = 255;
            cidr-=8;
        }else{
            break;
        }
    }

    int p = 0, q = 7;
    while(cidr>0){
        p+=(1<<q);
        cidr--; q--;
    }
    mask[i] = p; i++;
    while(i<4) {
        mask[i] = 0;
        i++;
    }
    return mask;
}

vector<int> calculate(vector<int> ip, vector<int> mask, bool flag = true){

    vector<int> ans(4);

    for(int i=0;i<4;i++){
        if(flag){
            ans[i] = ip[i] & mask[i];
        }else{
            ans[i] = ip[i] | (~mask[i] & 0xFF);
        }
    }

    return ans;
}


void printIP(vector<int>& ip){
    cout << ip[0] << "." << ip[1] << "."  << ip[2] << "." << ip[3] << endl;
}

int main(){

    string ip;
    cout << "Enter IP: ";
    cin >> ip;

    int cidr;
    cout << "Enter cidr: ";
    cin >> cidr;

    vector<int> my_ip = stringToip(ip);
    printIP(my_ip);

    vector<int> mask = makeMask(cidr);
    printIP(mask);

    vector<int> networkIp = calculate(my_ip, mask, true);
    printIP(networkIp);
    vector<int> broadcastIp = calculate(my_ip, mask, false);
    printIP(broadcastIp);

    

}
