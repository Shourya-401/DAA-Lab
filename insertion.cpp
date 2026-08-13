#include<bits/stdc++.h>

void arrgen(int arr[],int size){
   
    for(int i=0; i<size; i++){
        arr[i]=rand() %100 +1;
        std::cout << arr[i] << " " ;
}
std::cout << std::endl;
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

void merge(int arr1[],int arr2[],int s1, int s2){
    std::cout << "Union of arrays is:" ;
    int i=0,j=0;
    while(i<s1 && j<s2){
    if(arr1[i]<arr2[j]){
        std::cout << arr1[i++] << " ";
    }
    else if(arr1[i]>arr2[j]){
        std::cout << arr2[j++] << " ";
    }else {
        std::cout << arr1[i++]<<" ";
        j++;
    }}
    while(i<s1 ){
        std::cout << arr1[i++];
}
while(j<s2 ){
        std::cout << arr2[j++];
}
std::cout << std::endl;}

void intersection(int arr1[],int arr2[], int s1, int s2){
    std::cout << "Intersection of arrays is:" ;
    int i=0,j=0;
    while(i<s1 && j<s2){
    if(arr1[i]<arr2[j]){
        i++ ;
    }
    else if(arr1[i]>arr2[j]){
        j++ ;
    }else {
        std::cout << arr1[i++]<<" ";
        j++;
    }}
    
}

void merge(int arr[]){

}

int main(){
     srand(time(0));
    int s1,s2;
    std::cin >> s1 >> s2;
    int arr1[s1],arr2[s2];
    arrgen(arr1,s1);
    arrgen(arr2,s2);    
    insertion(arr1,s1);
    insertion(arr2,s2);
    merge(arr1,arr2,s1,s2);
    int arr3 [] ={1,2,3,4,5};
    int arr4 [] = {2,3,5,7,11};
   int s3 = sizeof(arr3) / sizeof(int);
    int s4 = sizeof(arr4) / sizeof(int);
    intersection (arr3,arr4,s3,s4);
    merge (arr1);

    return 0;
}   