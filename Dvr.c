#include<stdio.h>
struct node{
   unsigned dist[50];
   unsigned from[60];
} rt[10];

int main(){
   int costmat[50][50],i,j,k,count=0,node;
   printf("\n[+]Enter the number of nodes");
   scanf("%d",&node);
   for(i=0;i<node;i++){
    for(j=0;j<node;j++){
     printf("[+]enter cost of %d to %d -> ",i,j);
     scanf("%d",&costmat[i][j]);

     costmat[i][i] = 0;
     rt[i].dist[j]=costmat[i][j];
     rt[i].from[j] = j;
    }
}

    do {
        count = 0;
        for( i=0;i<node;i++){
            for(j=0;j<node;j++){
                for(k=0;k<node;k++){
                    if(rt[i].dist[j] > costmat[i][k] + rt[k].dist[j]){
                        rt[i].dist[j] = costmat[i][k] + rt[k].dist[j];
                        rt[i].from[j] = k;
                        count++;

                    }
                }
            }
        }
    } while(count!=0);
     for (i = 0; i < node; i++){
        printf("\n[+]For Router %d\n", i + 1);
        for (j = 0; j < node; j++){
            printf("\t[+]Node %d via %d Distance %d \n", j + 1, rt[i].from[j] + 1, rt[i].dist[j]);
        }
    }
    printf("\n");

   
}