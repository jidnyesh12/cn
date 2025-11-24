#include<bits/stdc++.h>
#include<unistd.h>

using namespace std;

int frameLost(){
    return rand()%6==0;
}
int ackLost(){
    return rand()%6==0;
}

int main(){

    int frames; 
    cout << "Enter No of frames: ";
    cin >> frames;

    int windowSize;
    cout << "Enter Size of window: ";
    cin >> windowSize;

    int sent = 0;

    while(sent<frames){

        int windowEnd = min(frames, sent+windowSize);
        cout << "Current window: ";
        for(int i=sent+1;i<=windowEnd;i++){
            cout << i << " ";
        }
        cout << endl;
        sleep(1);

        int lostframe = -1;

        for(int i=sent+1;i<=windowEnd;i++){
            cout << "Sending frame " << i << endl;
            sleep(1);
            if(frameLost()){
                lostframe = i;
                cout << "Frame " << i << " lost" << endl;
                sleep(1);
                break;
            }else{
                cout << "Frame " << i << " recieved" << endl;
                sleep(1);

                if(ackLost()){
                    lostframe = i;
                    cout << "Ack lost for frame " << i << endl;
                    sleep(1);
                    break;
                }else{
                    cout << "Ack recieved successfully" << endl;
                    sleep(1);
                }
            }
        }
        if(lostframe==-1){
            cout << "All frame transmissted in current window" << endl;
            sent = windowEnd;
            sleep(1);
        }else{
            cout << "Retramissting from frame " << lostframe << endl;
            sleep(1);
            sent = lostframe - 1;
        }
    }
}