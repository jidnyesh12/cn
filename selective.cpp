#include<bits/stdc++.h>
#include<unistd.h>
using namespace std;

int frameLost(){
    return rand()%4==0;
}

int ackLost(){
    return rand()%4==0;
}

int main(){
    srand(time(0));
    int frames;
    cout << "Enter frame count: ";
    cin >> frames;

    int n = frames;

    int windowSize; 
    cout << "Enter window size: ";
    cin  >> windowSize;

    vector<int> recived(n+1, false);
    vector<int> ack(n+1, false);

    int sent = 0;

    while(sent<frames){
        int windowEnd = min(sent + windowSize, frames);
        cout << "Next frames to be sent: ";
        for(int i=sent+1;i<=windowEnd; i++){
            cout << i << " ";
        }
        cout << endl;
        sleep(1);
    
        // sendFrames if not sent
        for(int i=sent+1;i<=windowEnd;i++){
            if(!ack[i]){
                cout << "Sending Frame " << i << endl;

                if(frameLost()){
                    cout << "Frame " << i << " lost during transmission" << endl;
                }else{
                    cout << "Frame " << i << " recieved" << endl;
                    recived[i] = true;
                    if(ackLost()){
                        cout << "Ack for frame " << i << " lost" << endl;
                    }else{
                        cout << "Ack for frame " << i << " recived" << endl;
                        ack[i] = true;
                    }
                }
            }
            sleep(1);
        }

        int slideto = sent+1;
        cout << "Recived buffer is: ";
        bool flag = false;
        while(slideto<=frames && recived[slideto]){
            cout << slideto << " ";
            flag = true;
            slideto++;
        }
        if(flag==false){
            cout << "None";
        }
        cout << endl;
        sleep(1);


        // retramsite
        for(int i=sent+1;i<=windowEnd;i++){
            if(!recived[i] || !ack[i]){
                cout << "Tramsitting frame " << i << " again" << endl;

                if(frameLost()){
                    cout << "Frame " << i << " lost during transmission again" << endl;
                }else{
                    cout << "Frame " << i << " recieved" << endl;
                    recived[i] = true;
                    if(ackLost()){
                        cout << "Ack for frame " << i << " lost" << endl;
                    }else{
                        cout << "Ack for frame " << i << " recived" << endl;
                        ack[i] = true;
                    }
                }
            }
            sleep(1);
        }

        if(slideto>sent){
            cout << "slding window to: "<< slideto << endl;
            sent = slideto;
        }
        sleep(1);
    }
}