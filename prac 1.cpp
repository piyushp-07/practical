#include<iostream>
#include <string>
using namespace std;

int GaussCalls = 0;
int GaussMults = 0; 
int GaussAdd=0;
int karaCalls = 0, karaMults = 0, karaAdds = 0;

long long Gaussmultiply(long long a, long long b){
    GaussCalls++ ;

    if (a<10 && b<10){
        GaussMults++;
          return a*b;
    }
    
 int n= max(to_string(a).length(), to_string(a).length());
 int half = n/2;
 long long power=1;
 for (int i= 0; i<half; i++)power*=10;
 long long p= a/power;
 long long q= a%power;
 long long r= b/power;
 long long s= b%power;

 long long e=Gaussmultiply(p,r);
    long long f=Gaussmultiply(p,s);
    long long g=Gaussmultiply(q, r);
    long long h=Gaussmultiply(q,s);

    GaussAdd+=2;
    return e*power*power+ (f+g)*power+ h;
}

int main(){
    long long a,b;
    cout<< "eneter 1st no: ";
    cin>>a;
    cout<< "enter 2nd no: ";
    cin>>b;
    long long result= Gaussmultiply(a,b);

    cout<<"result; "<<result<<endl;
    cout<<"Gauss calls: "<<GaussCalls<<endl;
    cout<<"Gauss multiplications: "<<GaussMults<<endl;
    return 0;
}