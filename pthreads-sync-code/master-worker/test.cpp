#include <stdio.h>
#include <pthread.h>
#include <stdlib.h>
#include <unistd.h>
int v=0;
pthread_mutex_t lock;
pthread_cond_t con;
void *th(void *c){
    // printf("%d",*((int*)c));
    // for (int i=0;i<1000;i++){
    //     v++;
    // }
    // return NULL;
    while(1){
        pthread_mutex_lock(&lock);
    int i = *(int*)c;
    int r=rand()%4;
    sleep(r);
    while (i!=v){
        pthread_cond_wait(&con, &lock);
    }

    printf("%d\n",*(int*)c);
    v=(v+1)%10;
    pthread_cond_signal(&con);
    pthread_mutex_unlock(&lock);
    }
    return NULL;
}
int main(){
    pthread_t p1[10];
    int a[10];
    // int a=0;
    for (int i=0;i<10;i++){
    a[i]=i;
    pthread_create(&p1[i],NULL,th,a+i);}
    for (int i=0;i<10;i++){
    pthread_join(p1[i],NULL);}
    printf("I am main");
}