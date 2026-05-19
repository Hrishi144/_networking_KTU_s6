#include<stdio.h>
int main(){
int n,bucket_size,store=0,out_rate;
printf("[+]Enter the number of packets\n[+]Bucket size\n[+]Outgoing rate");
printf("\n");
scanf("%d %d %d",&n,&bucket_size,&out_rate);
int incoming;
while(n > 0){
    printf("\n[+]Enter packet size of each packet.");
    scanf("%d",&incoming);
    if(incoming <= (bucket_size-store)){
        store+=incoming;
        printf("\n[+]Added %d packets to the bucket.\n[+]currently %d packets in bucket",incoming,store);
    }else{
        printf("\n[+]Dropped %d out %d packets due to insufficiant bucket size",(incoming - (bucket_size-store)),incoming);
        store = bucket_size;
        printf("\n[+]Bucket is full !");

    }
    if(store >= out_rate){
        store-=out_rate;
    } else {
        store = 0;
    }
    printf("\n[+]After sending packets: %d out %d capacity remaining in bucket",store,bucket_size);
    n--;
}
}