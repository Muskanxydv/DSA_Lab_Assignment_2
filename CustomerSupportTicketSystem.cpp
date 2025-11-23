#include <bits/stdc++.h>
using namespace std;

struct Ticket{
    int id,priority;
    string name,issue;
    Ticket *next;
    Ticket(int a,string b,string c,int p){id=a;name=b;issue=c;priority=p;next=NULL;}
};

struct Poly{
    int coef,exp;
    Poly *next;
    Poly(int c,int e){coef=c;exp=e;next=NULL;}
};

class SystemA{
public:
    Ticket *head;
    stack<Ticket*> undoStack;
    priority_queue<pair<int,int>> pq;
    vector<int> cq;
    int f,r,n;
    Poly *p1,*p2;

    SystemA(){
        head=NULL;
        n=10;
        cq.resize(n);
        f=r=-1;
        p1=p2=NULL;
    }

    void addTicket(int id,string nm,string is,int pr){
        Ticket *t=new Ticket(id,nm,is,pr);
        if(!head) head=t;
        else{
            Ticket *c=head;
            while(c->next) c=c->next;
            c->next=t;
        }
        undoStack.push(t);
        cout<<"Added Ticket ID "<<id<<"\n";
    }

    void undo(){
        if(undoStack.empty()) return;
        Ticket *t=undoStack.top(); undoStack.pop();
        int id=t->id;
        Ticket *c=head,*p=NULL;
        while(c && c->id!=id){p=c;c=c->next;}
        if(!p) head=head->next;
        else p->next=c->next;
        cout<<"Undo Removed Ticket ID "<<id<<"\n";
    }

    void priorityProcess(){
        Ticket *c=head;
        while(c){
            pq.push({c->priority,c->id});
            c=c->next;
        }
        cout<<"Priority Order: ";
        while(!pq.empty()){
            cout<<pq.top().second<<" ";
            pq.pop();
        }
        cout<<"\n";
    }

    void enq(int x){
        if((r+1)%n==f) return;
        if(f==-1) f=0;
        r=(r+1)%n;
        cq[r]=x;
    }

    void deq(){
        if(f==-1) return;
        if(f==r){f=r=-1;return;}
        f=(f+1)%n;
    }

    void roundRobin(){
        Ticket *c=head;
        while(c){
            enq(c->id);
            c=c->next;
        }
        cout<<"Round Robin: ";
        while(f!=-1){
            cout<<cq[f]<<" ";
            deq();
        }
        cout<<"\n";
    }

    Poly* addP(Poly *h,int c,int e){
        Poly *x=new Poly(c,e);
        if(!h) return x;
        Poly *t=h;
        while(t->next) t=t->next;
        t->next=x;
        return h;
    }

    void compare(){
        Poly *a=p1,*b=p2;
        while(a&&b){
            if(a->coef!=b->coef||a->exp!=b->exp){
                cout<<"Billing Mismatch\n";
                return;
            }
            a=a->next;b=b->next;
        }
        if(a||b) cout<<"Billing Mismatch\n";
        else cout<<"Billing Match\n";
    }
};

int main(){
    cout<<"2401840002 Muskan\n";
    SystemA s;
    s.addTicket(1,"A","Issue1",3);
    s.addTicket(2,"B","Issue2",1);
    s.undo();
    s.priorityProcess();
    s.roundRobin();
    s.p1=s.addP(s.p1,3,2);
    s.p1=s.addP(s.p1,4,1);
    s.p2=s.addP(s.p2,3,2);
    s.p2=s.addP(s.p2,4,1);
    s.compare();
