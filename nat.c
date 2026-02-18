#include<stdio.h>
#include<string.h>
#include<stdlib.h>
struct nat{
    char srcip[15];
    int srcpn;
    int srcp;
    struct nat * next;
}*head=NULL,*tmp=NULL;
 
unsigned int p[2048] = {0};
 
int is_port_free(int port) {
    int idx = port / 32;
    int bit = port % 32;
    return (p[idx] & (1U << bit)) == 0;
}
 
void set_port(int port) {
    int idx = port / 32;
    int bit = port % 32;
    p[idx] |= (1U << bit);
}
 
char *rip="10.3.75.168";
 
void outbound(char *src,char *sp,char *des,char *dp){
    int nsp=0;
    printf("Before Nat :%s %s %s %s\n",src,sp,des,dp);
    //checking port availability
    int a=atoi(sp);
    printf("Prt no:-%d\n",a);
    if(is_port_free(a)){
        nsp=a;
        set_port(a);
    }
    else{
        printf("Src port not available choosing random port\n");
        int n=1;
        int r=1025;
        while(n){
            if(is_port_free(r)){
                printf("rand port:-%d\n",tmp);
                nsp=r;
                n=0;
                set_port(r);
            }
            r=r+1;
        }

    }
    printf("After Nat :%s %d %s %s\n",rip,nsp,des,dp);
    //linked list creation
    struct nat *new=(struct nat *)malloc(sizeof(struct nat));
    strcpy(new->srcip,src);
    new->srcpn=nsp;
    new->srcp=a;
    if(head==NULL){
        head=new;
        new->next=NULL;
        tmp=new;
    }
    else{
        tmp->next=new;
        tmp=new;
    }
}
void inbound(char *src,char *sp,char *des,char *dp){
    struct nat *t=head;
    if(!strcmp(rip,des)){
        printf("router ip ans dest ip are same so doing nat\n");
        while(t!=NULL){
            if(t->srcpn == atoi(dp)){
                printf("Inbound nat :- %s %s %s %d\n",src,sp,t->srcip,t->srcp);
                t=NULL;
                continue;
            }
            t=t->next;
        }
    }
}
void dl(){
    struct nat *t=head;
    while(t!=NULL){
        printf("%s %d %d\n",t->srcip,t->srcp,t->srcpn);
        t=t->next;
    }
}
int main(){
    outbound("192.168.1.53","2064","9.9.9.9","2053");
    outbound("192.168.1.64","2064","9.8.9.9","2042");
    dl();
    inbound("9.8.9.9","2042","10.3.75.168","2064");
    inbound("9.8.9.9","2042","10.3.75.168","1025");
}
