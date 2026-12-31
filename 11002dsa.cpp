#include<bits/stdc++.h>
using namespace std;

string tree[1001]; //Mang tree luu cac node
int calc(int i){	//ham tinh gia tri bieu thuc
	if(tree[i]=="+")	//neu node hien tai la phep cong
		return calc(2*i+1)+calc(2*i+2);
	else if(tree[i]=="-")	//tru
		return calc(2*i+1)-calc(2*i+2);
	else if(tree[i]=="*")	//nhan
		return calc(2*i+1)*calc(2*i+2);
	else if(tree[i]=="/")	//chia
		return calc(2*i+1)/calc(2*i+2);
	else	//neu node hien tai ko phai toan tu->la node la chua 1 so nguyen 
		return stoi(tree[i]); //chuyen chuoi thanh so nguyen =stroi()
							//sau do tra ve gia tri cua node la
}
int main(){
	int t; cin>>t;
	while(t--){
		int n; cin>>n;
		for(int i=0; i<n;++i)
			cin>>tree[i];
		cout<<calc(0)<<endl;
	}
}
