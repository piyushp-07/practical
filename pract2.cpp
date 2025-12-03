#include <iostream>
#include <string>
using namespace std;


void sortDec(int arr[], int n) {
    for (int i  =0; i<n-1; i++){
        for (int j=0;j<n-1-i; j++){
            if (arr[j]< arr[j+1]){
                int temp=arr[j];
                arr[j]= arr[j+i];
                arr[j+1]= temp;
            }
        }
    }
}
int main(){
    int denominations[] = {2000, 500, 200, 100, 50, 20, 10, 5, 2};
    int n= sizeof(denominations)/ sizeof(denominations[0]);
int amount;
cout << "enter amount";
cin>>amount;
if (amount<=0){
    cout<<"invalid amount";
    return 0;
}

int smallest= denominations [n-1];
if (amount< smallest){
    cout<<"amount is smaller than smallest denomination"<< smallest<< endl;
    return 0;
}

sortDec(denominations, n);
int notes[100];
int notesCount=0;
for (int i=0; i<n;i++){
    if(amount >=denominations[i]){
        int count= amount/ denominations[i];
        amount -= count* denominations[i];
        for (int k =0 ; k<count ; k++){
            notes[notesCount++]= denominations[i];
        }
        }
    }

cout<<"\nnotes used are: "<<notesCount<<endl;
cout<<"denominations are: ";
for (int i=0; i<notesCount; i++){
    cout<< notes[i]<<" ";
}
cout<< endl;
return 0;
}   
