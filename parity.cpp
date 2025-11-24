#include<bits/stdc++.h>
using namespace std;

char find(string data, char ch){
    int ones = 0;
    for(auto it: data){
        if(it=='1') ones++;
    }
    if(ch=='e'){
        return (ones%2==0)?'0':'1';
    }else{
        return (ones%2==0)?'1':'0';
    }
}

int cal(string data){
    int ones = 0;
    for(auto it: data){
        ones += (it=='1');
    }
    return ones;
}

int main(){

    string data; cin >> data;
    char ch; cin >> ch;

    char append = find(data, ch);
    data += append;

    data[2] = (data[2]=='1')?'1':'0';

    int ones = cal(data);
    
    if((ones%2==0 && ch=='e') || (ones%2==1 && ch=='o')){
        cout << "No error" << endl;
    }else{
        cout << "Error Found" << endl;
    }
}