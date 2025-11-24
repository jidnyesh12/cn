#include<bits/stdc++.h>
using namespace std;

string xo(string a, string b){
    string res;
    for(int i=1;i<a.size();i++){
        if(a[i]==b[i]) res.push_back('0');
        else res.push_back('1');
    }

    return res;
}

string div(string divident, string divisor){

    int n = divident.size();
    int pick = divisor.size();
    string tmp = divident.substr(0, pick);

    while(pick<n){
        if(tmp[0]=='1'){
            tmp = xo(divisor, tmp) + divident[pick];
        }else{
            tmp = xo(string(divisor.size(),'0'), tmp) + divident[pick];
        }
        pick++;
    }

    if(tmp[0]=='1'){
        tmp = xo(divisor, tmp);
    }else{
        tmp = xo(string(divisor.size(), '0'), tmp);
    }

    return tmp;
}

string encoded(string data, string key){

    int n = data.size(), k = key.size();
    string padded = data + string(k-1, '0');
    string encode = data + div(padded, key);
    cout << encode << endl;
    return encode;
}

bool check(string data, string key){
    string rem = div(data, key);
    return (rem.find('1') == string::npos)?true:false;
}


int main(){

    string data = "10010101";
    string key = "1011";

    string encode = encoded(data, key);
    // cout << encode;
    if(check(encode, key)){
        cout << "No error" << endl;
    }else{
        cout << "Error";
    }

}