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
    cout << "Enter frame count: ";
    cin >> frames;

    int n = frames;

    int windowSize; 
    cout << "Enter window size: ";
    cin  >> windowSize;

    vector<int> recived(n, false);
    vector<int> ack(n, false);

    int sent = 0;

    while(sent<windowSize){
        int windowEnd = min(sent+ windowSize, frames);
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
                sleep(1);

                if(frameLost()){
                    cout << "Frame " << i << " lost during transmission" << endl;
                    sleep(1);
                }else{
                    cout << "Frame " << i << " recieved" << endl;
                    sleep(1);
                    recived[i] = true;
                    if(ackLost()){
                        cout << "Ack for frame " << i << " lost" << endl;
                        sleep(1);
                    }else{
                        cout << "Ack for frame " << i << " recived" << endl;
                        sleep(1);
                        ack[i] = true;
                    }
                }
            }
        }

        int slideto = sent;
        cout << "Recived buffer is: ";
        bool flag = false;
        while(slideto<frames && recived[slideto]){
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
                sleep(1);

                if(frameLost()){
                    cout << "Frame " << i << " lost during transmission again" << endl;
                    sleep(1);
                }else{
                    cout << "Frame " << i << " recieved" << endl;
                    recived[i] = true;
                    sleep(1);
                    if(ackLost()){
                        cout << "Ack for frame " << i << " lost" << endl;
                        sleep(1);
                    }else{
                        cout << "Ack for frame " << i << " recived" << endl;
                        sleep(1);
                        ack[i] = true;
                    }
                }
            }
        }

        if(slideto>sent){
            cout << "slding window to: "<< slideto << endl;
            sent = slideto;
        }

    }

}