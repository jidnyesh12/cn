#include<bits/stdc++.h>
#include<unistd.h>
using namespace std;

bool frameLost(){
    return (rand()%6==0);
}

bool ackLost(){
    return (rand()%6==0);
}

int main(){
    srand(time(0));
    int frames; 
    cout << "Enter number of frames: ";
    cin >> frames;

    for(int i=1;i<=frames; i++){
        cout << "Sending frame: " << i << endl;
        sleep(1);
        if(frameLost()){
            cout << "Frame " << i << " lost....." << endl;
            cout << "Retransmitting frame " << i << endl;
            sleep(1);
            i--;
            continue;
        }
        cout << "Frame " << i << " recieved " << endl;
        if(ackLost()){
            cout << "ACK " << i << " lost....." << endl;
            cout << "Retransmitting frame " << i << endl;
            sleep(1);
            i--;
        }
    }
    cout << "All frames trasmissted" << endl;
}