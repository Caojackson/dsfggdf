#include<bits/stdc++.h>
#define lowbit(x) x&(-x)
using namespace std;
const int N = 1e5+5;
const int V = 2e5+5;
struct yuan{
    int a,b,c;
    bool operator == (const yuan &t) const{
        return a==t.a&&b==t.b&&c==t.c;}
}a[N];
bool cmp(yuan a,yuan b){
    if(a.a!=b.a) return a.a<b.a;
    if(a.b!=b.b) return a.b<b.b;
    else return a.c<b.c;
}
int rot[V],ans[N],cnt,k,n,Sum=1;
int sum[20000005],ls[20000005],rs[20000005];
void modify(int &rt,int l,int r,int p,int k){
    if(!rt) rt=++cnt;sum[rt]+=k;
    if(l==r) return;int mid=(l+r)>>1;
    if(p<=mid) modify(ls[rt],l,mid,p,k);
    else modify(rs[rt],mid+1,r,p,k);
}int query(int rt,int l,int r,int ll,int rr){
    if(!rt) return 0;
    if(ll<=l&&rr>=r) return sum[rt];
    int ans=0,mid=(l+r)>>1;
    if(ll<=mid) ans+=query(ls[rt],l,mid,ll,rr);
    if(rr>mid) ans+=query(rs[rt],mid+1,r,ll,rr);
    return ans;
}void change(int x,int y,int val){
    for(int i=x;i<=k;i+=lowbit(i))
        modify(rot[i],1,k,y,val);
}int ask(int x,int y){
    int ans=0;
    while(x){ans+=query(rot[x],1,k,1,y);x-=lowbit(x);}
    return ans;
}int main(){
    cin>>n>>k;
    for(int i=1;i<=n;i++) cin>>a[i].a>>a[i].b>>a[i].c;
    sort(a+1,a+n+1,cmp);
    for(int i=1;i<=n;i++){
        if(a[i]==a[i+1]){Sum++;continue;}
        change(a[i].b,a[i].c,Sum);
        int res=ask(a[i].b,a[i].c);
        ans[res]+=Sum;
        cerr<<res<<" "; 
        Sum=1;
    }for(int i=1;i<=n;i++) cout<<ans[i]<<"\n";
    return 0 ;
}
