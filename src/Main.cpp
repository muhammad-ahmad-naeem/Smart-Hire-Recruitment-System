#include "header.h"
const char*eduName(int e){return e==1?"Bachelors":e==2?"Masters":"PhD";}
void show(const Candidate&c){
    cout<<c.id<<" | "<<c.name<<" | exp "<<c.exp<<" yrs | "<<eduName(c.edu)<<" | salary "<<c.sal<<"k | skills:";
    for(int i=0;i<c.sc;i++)cout<<" "<<c.skills[i];
    cout<<endl;
}
bool dupSkill(char s[][20],int i){
    for(int j=0;j<i;j++)if(seq(s[j],s[i]))return true;
    return false;
}
void readSkills(char s[][20],int n){
    for(int i=0;i<n;i++){
        while(true){
            cout<<"Skill "<<i+1<<": ";
            readWord(s[i],20);
            lowerStr(s[i]);
            if(!dupSkill(s,i))break;
            cout<<"Duplicate skill"<<endl;
        }
    }
}
void readCand(Candidate&c){
    cout<<"Name (no spaces): ";
    readWord(c.name,30);
    c.exp=readInt("Years of experience (0-60): ",0,60);
    c.edu=readInt("Education (1=Bachelors 2=Masters 3=PhD): ",1,3);
    c.sal=readInt("Expected salary in thousands (1-10000): ",1,10000);
    c.sc=readInt("Number of skills (1-8): ",1,8);
    readSkills(c.skills,c.sc);
}
void addMenu(){
    Candidate c;
    c.id=readInt("Candidate ID (positive number): ",1,2000000000);
    if(ids.find(c.id)!=-1){cout<<"ID already exists"<<endl;return;}
    readCand(c);
    addCand(c);
    cout<<"Candidate added"<<endl;
}
void updateMenu(){
    Candidate c;
    c.id=readInt("Candidate ID: ",1,2000000000);
    if(ids.find(c.id)==-1){cout<<"Candidate not found"<<endl;return;}
    readCand(c);
    removeCand(c.id);
    addCand(c);
    cout<<"Candidate updated"<<endl;
}
void deleteMenu(){
    int id=readInt("Candidate ID: ",1,2000000000);
    if(removeCand(id))cout<<"Candidate deleted"<<endl;
    else cout<<"Candidate not found"<<endl;
}
void searchId(){
    int id=readInt("Candidate ID: ",1,2000000000);
    int idx=ids.find(id);
    if(idx==-1)cout<<"Candidate not found"<<endl;
    else show(arr.data[idx]);
}
void searchSkill(){
    char s[20];
    cout<<"Skill: ";
    readWord(s,20);
    lowerStr(s);
    SkNode*nd=sk.get(s);
    if(!nd||nd->n==0){cout<<"No candidates have this skill"<<endl;return;}
    for(int i=0;i<nd->n;i++)show(arr.data[nd->idx[i]]);
    cout<<nd->n<<" candidate(s) found"<<endl;
}
void listAll(){
    for(int i=0;i<arr.size;i++)if(arr.data[i].active)show(arr.data[i]);
    cout<<"Total candidates: "<<activeCnt<<endl;
}
void rangeQ(TNode*t,int lo,int hi,int&cnt){
    if(!t)return;
    if(t->key>=lo)rangeQ(t->l,lo,hi,cnt);
    if(t->key>=lo&&t->key<=hi){show(arr.data[t->idx]);cnt++;}
    if(t->key<=hi)rangeQ(t->r,lo,hi,cnt);
}
void expRange(){
    int lo=readInt("Minimum experience: ",0,60);
    int hi=readInt("Maximum experience: ",lo,60);
    int cnt=0;
    rangeQ(avl,lo,hi,cnt);
    cout<<cnt<<" candidate(s) found"<<endl;
}
void salRange(){
    int lo=readInt("Minimum salary (thousands): ",1,10000);
    int hi=readInt("Maximum salary (thousands): ",lo,10000);
    int cnt=0;
    rangeQ(bst,lo,hi,cnt);
    cout<<cnt<<" candidate(s) found"<<endl;
}
void createJob(){
    if(jobCnt==20){cout<<"Job limit reached"<<endl;return;}
    Job&j=jobs[jobCnt];
    cout<<"Job title (no spaces): ";
    readWord(j.title,30);
    j.minExp=readInt("Minimum experience (0-60): ",0,60);
    j.minEdu=readInt("Minimum education (1=Bachelors 2=Masters 3=PhD): ",1,3);
    j.rc=readInt("Number of required skills (1-8): ",1,8);
    readSkills(j.req,j.rc);
    jobCnt++;
    cout<<"Job created with number "<<jobCnt<<endl;
}
void listJobs(){
    for(int i=0;i<jobCnt;i++){
        cout<<i+1<<". "<<jobs[i].title<<" | min exp "<<jobs[i].minExp<<" | min edu "<<eduName(jobs[i].minEdu)<<" | skills:";
        for(int k=0;k<jobs[i].rc;k++)cout<<" "<<jobs[i].req[k];
        cout<<endl;
    }
    if(jobCnt==0)cout<<"No jobs created"<<endl;
}
void rankJob(){
    if(jobCnt==0){cout<<"No jobs created"<<endl;return;}
    int j=readInt("Job number: ",1,jobCnt)-1;
    int k=readInt("How many top candidates (1-1000): ",1,1000);
    int cap=arr.size;
    HItem*items=new HItem[cap+1];
    bool*mark=new bool[cap+1];
    for(int i=0;i<cap;i++)mark[i]=false;
    int n=0;
    for(int r=0;r<jobs[j].rc;r++){
        SkNode*nd=sk.get(jobs[j].req[r]);
        if(!nd)continue;
        for(int q=0;q<nd->n;q++){
            int idx=nd->idx[q];
            if(mark[idx])continue;
            mark[idx]=true;
            Candidate&c=arr.data[idx];
            items[n].s=score(c,jobs[j]);
            items[n].exp=c.exp;
            items[n].id=c.id;
            items[n].idx=idx;
            n++;
        }
    }
    if(n==0){
        cout<<"No candidate matches any required skill"<<endl;
        delete[]items;delete[]mark;
        return;
    }
    cmpCount=0;
    Heap hp(items,n);
    int shown=k<n?k:n;
    cout<<"Candidates matching at least one skill: "<<n<<endl;
    for(int i=1;i<=shown;i++){
        HItem t=hp.pop();
        cout<<i<<". score "<<t.s<<" | ";
        show(arr.data[t.idx]);
    }
    cout<<"Heap comparisons used: "<<cmpCount<<endl;
    delete[]items;delete[]mark;
}
void generate(){
    int n=readInt("How many candidates (1-20000): ",1,20000);
    const char*names[10]={"ali","sara","hamza","ayesha","bilal","fatima","usman","zainab","hassan","maryam"};
    const char*pool[12]={"cpp","python","java","sql","react","js","ml","docker","git","linux","html","css"};
    int made=0;
    while(made<n){
        Candidate c;
        c.id=1000+rnd(1000000);
        scopy(c.name,names[rnd(10)]);
        int l=slen(c.name);
        c.name[l++]='_';
        char t[12];
        int k=0;
        int v=c.id;
        while(v>0){t[k++]='0'+v%10;v/=10;}
        while(k>0)c.name[l++]=t[--k];
        c.name[l]=0;
        c.exp=rnd(16);
        c.edu=1+rnd(3);
        c.sal=30+rnd(170);
        c.sc=2+rnd(5);
        for(int i=0;i<c.sc;i++){
            while(true){
                scopy(c.skills[i],pool[rnd(12)]);
                if(!dupSkill(c.skills,i))break;
            }
        }
        if(addCand(c))made++;
    }
    cout<<n<<" candidates generated"<<endl;
}
int main(){
    while(true){
        cout<<endl<<"===== SmartHire ====="<<endl;
        cout<<"1. Add candidate"<<endl;
        cout<<"2. Update candidate"<<endl;
        cout<<"3. Delete candidate"<<endl;
        cout<<"4. Search by ID (hash table)"<<endl;
        cout<<"5. Search by skill (hash table)"<<endl;
        cout<<"6. List all candidates (dynamic array)"<<endl;
        cout<<"7. Search by experience range (AVL)"<<endl;
        cout<<"8. Search by salary range (BST)"<<endl;
        cout<<"9. Create job"<<endl;
        cout<<"10. List jobs"<<endl;
        cout<<"11. Rank candidates for a job (heap)"<<endl;
        cout<<"12. Generate sample candidates"<<endl;
        cout<<"13. Run benchmarks"<<endl;
        cout<<"0. Exit"<<endl;
        int ch=readInt("Choice: ",0,13);
        if(ch==0)break;
        else if(ch==1)addMenu();
        else if(ch==2)updateMenu();
        else if(ch==3)deleteMenu();
        else if(ch==4)searchId();
        else if(ch==5)searchSkill();
        else if(ch==6)listAll();
        else if(ch==7)expRange();
        else if(ch==8)salRange();
        else if(ch==9)createJob();
        else if(ch==10)listJobs();
        else if(ch==11)rankJob();
        else if(ch==12)generate();
        else if(ch==13)benchmarks();
    }
    return 0;
}