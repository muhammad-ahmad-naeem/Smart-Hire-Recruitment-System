#include "header.h"
long cmpCount=0;
static unsigned int seed=12345;
int rnd(int n){seed=seed*1103515245u+12345u;return (int)((seed>>8)%(unsigned int)n);}
int slen(const char*a){int n=0;while(a[n])n++;return n;}
void scopy(char*d,const char*s){int i=0;while(s[i]){d[i]=s[i];i++;}d[i]=0;}
bool seq(const char*a,const char*b){int i=0;while(a[i]&&b[i]){if(a[i]!=b[i])return false;i++;}return a[i]==b[i];}
void lowerStr(char*s){for(int i=0;s[i];i++)if(s[i]>='A'&&s[i]<='Z')s[i]+=32;}
void readWord(char*d,int mx){
    char ch;
    cin.get(ch);
    while(!cin.fail()&&(ch==' '||ch=='\n'||ch=='\t'||ch=='\r'))cin.get(ch);
    int i=0;
    while(!cin.fail()&&ch!=' '&&ch!='\n'&&ch!='\t'&&ch!='\r'){
        if(i<mx-1)d[i++]=ch;
        cin.get(ch);
    }
    d[i]=0;
}
int readInt(const char*p,int lo,int hi){
    int x;
    while(true){
        cout<<p;
        cin>>x;
        if(cin.eof())return lo;
        if(cin.fail()){cin.clear();cin.ignore(1000,'\n');cout<<"Invalid input"<<endl;continue;}
        if(x>=lo&&x<=hi)return x;
        cout<<"Enter a value between "<<lo<<" and "<<hi<<endl;
    }
}
CandArray::CandArray(){cap=4;size=0;data=new Candidate[cap];}
CandArray::~CandArray(){delete[]data;}
int CandArray::add(const Candidate&c){
    if(size==cap){
        Candidate*t=new Candidate[cap*2];
        for(int i=0;i<size;i++)t[i]=data[i];
        delete[]data;
        data=t;
        cap*=2;
    }
    data[size]=c;
    return size++;
}
IdTable::IdTable(){for(int i=0;i<1009;i++)b[i]=0;}
IdTable::~IdTable(){
    for(int i=0;i<1009;i++){
        IdNode*c=b[i];
        while(c){IdNode*n=c->next;delete c;c=n;}
    }
}
int IdTable::h(int id){return id%1009;}
void IdTable::put(int id,int idx){
    IdNode*n=new IdNode;
    n->id=id;n->idx=idx;n->next=b[h(id)];
    b[h(id)]=n;
}
int IdTable::find(int id){
    IdNode*c=b[h(id)];
    while(c){
        cmpCount++;
        if(c->id==id)return c->idx;
        c=c->next;
    }
    return -1;
}
bool IdTable::remove(int id){
    IdNode*c=b[h(id)];
    IdNode*p=0;
    while(c){
        if(c->id==id){
            if(p)p->next=c->next;else b[h(id)]=c->next;
            delete c;
            return true;
        }
        p=c;c=c->next;
    }
    return false;
}
SkillTable::SkillTable(){for(int i=0;i<53;i++)b[i]=0;}
int SkillTable::h(const char*s){
    unsigned int x=5381;
    for(int i=0;s[i];i++)x=x*33+(unsigned char)s[i];
    return (int)(x%53);
}
SkNode*SkillTable::get(const char*s){
    SkNode*c=b[h(s)];
    while(c){if(seq(c->skill,s))return c;c=c->next;}
    return 0;
}
void SkillTable::add(const char*s,int idx){
    SkNode*c=get(s);
    if(!c){
        c=new SkNode;
        scopy(c->skill,s);
        c->n=0;c->cap=4;c->idx=new int[4];
        c->next=b[h(s)];
        b[h(s)]=c;
    }
    if(c->n==c->cap){
        int*t=new int[c->cap*2];
        for(int i=0;i<c->n;i++)t[i]=c->idx[i];
        delete[]c->idx;
        c->idx=t;
        c->cap*=2;
    }
    c->idx[c->n++]=idx;
}
void SkillTable::del(const char*s,int idx){
    SkNode*c=get(s);
    if(!c)return;
    for(int i=0;i<c->n;i++){
        if(c->idx[i]==idx){c->idx[i]=c->idx[c->n-1];c->n--;return;}
    }
}
TNode*newNode(int k,int i){TNode*n=new TNode;n->key=k;n->idx=i;n->h=1;n->l=0;n->r=0;return n;}
bool lessThan(int k1,int i1,int k2,int i2){return k1<k2||(k1==k2&&i1<i2);}
TNode*minNode(TNode*t){while(t->l)t=t->l;return t;}
int calcH(TNode*t){if(!t)return 0;int a=calcH(t->l);int b=calcH(t->r);return a>b?a+1:b+1;}
void freeTree(TNode*t){if(!t)return;freeTree(t->l);freeTree(t->r);delete t;}
bool treeSearch(TNode*t,int k,int i){
    while(t){
        cmpCount++;
        if(k==t->key&&i==t->idx)return true;
        t=lessThan(k,i,t->key,t->idx)?t->l:t->r;
    }
    return false;
}
TNode*bstInsert(TNode*t,int k,int i){
    if(!t)return newNode(k,i);
    if(lessThan(k,i,t->key,t->idx))t->l=bstInsert(t->l,k,i);
    else t->r=bstInsert(t->r,k,i);
    return t;
}
TNode*bstDelete(TNode*t,int k,int i){
    if(!t)return 0;
    if(k==t->key&&i==t->idx){
        if(!t->l){TNode*r=t->r;delete t;return r;}
        if(!t->r){TNode*l=t->l;delete t;return l;}
        TNode*m=minNode(t->r);
        t->key=m->key;t->idx=m->idx;
        t->r=bstDelete(t->r,m->key,m->idx);
    }
    else if(lessThan(k,i,t->key,t->idx))t->l=bstDelete(t->l,k,i);
    else t->r=bstDelete(t->r,k,i);
    return t;
}
int ht(TNode*t){return t?t->h:0;}
void upd(TNode*t){int a=ht(t->l);int b=ht(t->r);t->h=(a>b?a:b)+1;}
TNode*rotR(TNode*y){TNode*x=y->l;y->l=x->r;x->r=y;upd(y);upd(x);return x;}
TNode*rotL(TNode*x){TNode*y=x->r;x->r=y->l;y->l=x;upd(x);upd(y);return y;}
TNode*bal(TNode*t){
    upd(t);
    int b=ht(t->l)-ht(t->r);
    if(b>1){
        if(ht(t->l->l)<ht(t->l->r))t->l=rotL(t->l);
        return rotR(t);
    }
    if(b<-1){
        if(ht(t->r->r)<ht(t->r->l))t->r=rotR(t->r);
        return rotL(t);
    }
    return t;
}
TNode*avlInsert(TNode*t,int k,int i){
    if(!t)return newNode(k,i);
    if(lessThan(k,i,t->key,t->idx))t->l=avlInsert(t->l,k,i);
    else t->r=avlInsert(t->r,k,i);
    return bal(t);
}
TNode*avlDelete(TNode*t,int k,int i){
    if(!t)return 0;
    if(k==t->key&&i==t->idx){
        if(!t->l){TNode*r=t->r;delete t;return r;}
        if(!t->r){TNode*l=t->l;delete t;return l;}
        TNode*m=minNode(t->r);
        t->key=m->key;t->idx=m->idx;
        t->r=avlDelete(t->r,m->key,m->idx);
    }
    else if(lessThan(k,i,t->key,t->idx))t->l=avlDelete(t->l,k,i);
    else t->r=avlDelete(t->r,k,i);
    return bal(t);
}
bool better(const HItem&a,const HItem&b){
    cmpCount++;
    if(a.s!=b.s)return a.s>b.s;
    if(a.exp!=b.exp)return a.exp>b.exp;
    return a.id<b.id;
}
Heap::Heap(HItem*a,int c){h=a;n=c;for(int i=n/2-1;i>=0;i--)down(i);}
void Heap::down(int i){
    while(true){
        int l=2*i+1;
        int r=l+1;
        int m=i;
        if(l<n&&better(h[l],h[m]))m=l;
        if(r<n&&better(h[r],h[m]))m=r;
        if(m==i)return;
        HItem t=h[i];h[i]=h[m];h[m]=t;
        i=m;
    }
}
HItem Heap::pop(){
    HItem top=h[0];
    h[0]=h[--n];
    down(0);
    return top;
}
void msort(HItem*a,HItem*t,int lo,int hi){
    if(hi-lo<2)return;
    int m=(lo+hi)/2;
    msort(a,t,lo,m);
    msort(a,t,m,hi);
    int i=lo,j=m,k=lo;
    while(i<m&&j<hi){
        if(better(a[j],a[i]))t[k++]=a[j++];
        else t[k++]=a[i++];
    }
    while(i<m)t[k++]=a[i++];
    while(j<hi)t[k++]=a[j++];
    for(k=lo;k<hi;k++)a[k]=t[k];
}
CandArray arr;
IdTable ids;
SkillTable sk;
int activeCnt=0;
TNode*bst=0;
TNode*avl=0;
Job jobs[20];
int jobCnt=0;
bool addCand(Candidate c){
    if(ids.find(c.id)!=-1)return false;
    c.active=true;
    int idx=arr.add(c);
    ids.put(c.id,idx);
    for(int i=0;i<c.sc;i++)sk.add(c.skills[i],idx);
    bst=bstInsert(bst,c.sal,idx);
    avl=avlInsert(avl,c.exp,idx);
    activeCnt++;
    return true;
}
bool removeCand(int id){
    int idx=ids.find(id);
    if(idx==-1)return false;
    Candidate&c=arr.data[idx];
    ids.remove(id);
    for(int i=0;i<c.sc;i++)sk.del(c.skills[i],idx);
    bst=bstDelete(bst,c.sal,idx);
    avl=avlDelete(avl,c.exp,idx);
    c.active=false;
    activeCnt--;
    return true;
}
bool hasSkill(const Candidate&c,const char*s){
    for(int i=0;i<c.sc;i++)if(seq(c.skills[i],s))return true;
    return false;
}
double score(const Candidate&c,const Job&j){
    int m=0;
    for(int i=0;i<j.rc;i++)if(hasSkill(c,j.req[i]))m++;
    double sks=50.0*m/j.rc;
    double ex=j.minExp>0?(c.exp>=j.minExp?30.0:30.0*c.exp/j.minExp):30.0;
    double ed=c.edu>=j.minEdu?20.0:20.0*c.edu/j.minEdu;
    return sks+ex+ed;
}
void treeBench(bool sorted){
    int N=3000;
    int*keys=new int[N];
    for(int i=0;i<N;i++)keys[i]=i+1;
    if(!sorted){
        for(int i=N-1;i>0;i--){int j=rnd(i+1);int t=keys[i];keys[i]=keys[j];keys[j]=t;}
    }
    TNode*b=0;
    TNode*a=0;
    for(int i=0;i<N;i++){b=bstInsert(b,keys[i],keys[i]);a=avlInsert(a,keys[i],keys[i]);}
    cmpCount=0;
    for(int i=1;i<=N;i++)treeSearch(b,i,i);
    long bs=cmpCount;
    cmpCount=0;
    for(int i=1;i<=N;i++)treeSearch(a,i,i);
    long as=cmpCount;
    cout<<(sorted?"Sorted":"Random")<<" insertion of "<<N<<" keys"<<endl;
    cout<<"  BST height: "<<calcH(b)<<" | average search steps: "<<(double)bs/N<<endl;
    cout<<"  AVL height: "<<calcH(a)<<" | average search steps: "<<(double)as/N<<endl;
    freeTree(b);freeTree(a);delete[]keys;
}
void heapBench(){
    int N=5000;
    HItem*base=new HItem[N];
    HItem*w=new HItem[N];
    HItem*t=new HItem[N];
    for(int i=0;i<N;i++){base[i].s=rnd(10001)/100.0;base[i].exp=rnd(16);base[i].id=i+1;base[i].idx=i;}
    for(int i=0;i<N;i++)w[i]=base[i];
    cmpCount=0;
    msort(w,t,0,N);
    cout<<"Full merge sort of "<<N<<" candidates: "<<cmpCount<<" comparisons"<<endl;
    int ks[3]={10,100,1000};
    for(int q=0;q<3;q++){
        for(int i=0;i<N;i++)w[i]=base[i];
        cmpCount=0;
        Heap hp(w,N);
        for(int i=0;i<ks[q];i++)hp.pop();
        cout<<"Heap top "<<ks[q]<<": "<<cmpCount<<" comparisons"<<endl;
    }
    delete[]base;delete[]w;delete[]t;
}
void hashBench(){
    int N=5000;
    IdTable tb;
    int*lst=new int[N];
    for(int i=0;i<N;i++){lst[i]=i*3+1;tb.put(lst[i],i);}
    cmpCount=0;
    for(int i=0;i<N;i++)tb.find(lst[i]);
    long hs=cmpCount;
    cmpCount=0;
    for(int i=0;i<N;i++){
        for(int j=0;j<N;j++){
            cmpCount++;
            if(lst[j]==lst[i])break;
        }
    }
    long ls=cmpCount;
    cout<<"Searching "<<N<<" IDs"<<endl;
    cout<<"  Hash table average steps: "<<(double)hs/N<<endl;
    cout<<"  Linear array average steps: "<<(double)ls/N<<endl;
    delete[]lst;
}
void benchmarks(){
    cout<<"--- BST vs AVL ---"<<endl;
    treeBench(true);
    treeBench(false);
    cout<<"--- Heap top-K vs full sort ---"<<endl;
    heapBench();
    cout<<"--- Hash table vs linear search ---"<<endl;
    hashBench();
}