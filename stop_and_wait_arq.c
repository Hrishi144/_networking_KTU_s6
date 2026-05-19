#include <stdio.h>
#include <stdlib.h>

int seq = 1;
int ack;

void sender(int i);
int receiver(int i);

int main() {

    while(seq <= 4) {

        sender(seq);

        int t = 100000000;
        while(t--);

        ack = receiver(seq);

        if(ack == 1) {
            printf("Sender: ACK received for frame %d\n\n", seq);
            seq++;   // move to next frame
        }
        else {
            printf("Sender: ACK lost\n");
            printf("Sender: Timeout\n");
            printf("Sender: Resending frame %d\n\n", seq);
            // seq NOT incremented → resend same frame
        }
    }

    return 0;
}

void sender(int i) {
    printf("Sender: Sending frame %d\n", i);
}

int receiver(int i) {

    int errorframe = rand() % 2;
    int errorack = rand() % 2;

    if(errorframe == 1) {

        printf("Receiver: Received frame %d\n", i);

        if(errorack == 1) {
            printf("Receiver: ACK sent for frame %d\n", i);
            return 1;   // ACK success
        }
        else {
            printf("Receiver: ACK lost\n");
            return 0;   // ACK failure
        }

    } else {

        printf("Receiver: Frame %d lost\n", i);
        return 0;
    }
}