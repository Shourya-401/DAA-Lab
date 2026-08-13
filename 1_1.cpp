#include<bits/stdc++.h>
using namespace std::chrono;
void arrgen(int arr[],int size){
   
    for(int i=0; i<size; i++){
        arr[i]=rand() %100 +1;
}
    }
    
void insertion(int arr[],int size){
    for(int i=1; i<size; i++){
        int key =arr[i];
        int j=i-1;
        while(j>=0 && arr[j]>key){
            arr[j+1]=arr[j];
            j--;
        }
        arr[j+1]=key ;
    }
}

int main(){
    int n[]={10,100,1000,10000,100000};
    for(int i=0; i<5; i++){
    int s= n[i];
    srand(time(0));
    int arr1[s];
    arrgen(arr1,s); 
    auto start = high_resolution_clock::now();
    insertion(arr1,s);
    auto stop = high_resolution_clock::now();
    auto time = duration_cast<microseconds>(stop-start);
    std::cout << n[i] << "\t" <<  time.count() << " microseconds" << std::endl;
}
    return 0;
}   