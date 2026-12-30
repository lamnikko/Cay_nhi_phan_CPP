#include<bits/stdc++.h>
using namespace std;
struct node{ //khai bao cau truc node (moi node la 1 nut trong cay np)
	char d;	//d luu ky tu cua node
	node *l=NULL, *r=NULL; //l,r tro den node con ben trai, phai
	node(char d){ //ham khoi tao node, nhan vao 1 ky tu d
		this->d=d; //gan ky tu truyen vao bien d cua node
	}
};

void inOrder(node *root){ //ham duyet cay, trai->goc->phai
	if(root==NULL) return;	//node hien tai ko ton tai->dung
	inOrder(root->l);	//duyet toan bo cay con ben trai
	cout<<root->d;	//in gia tri cua node hien tai (node goc)
	inOrder(root->r); //duyet toan bo cay con ben phai
}
int main(){
	int t; cin>>t;
	while(t--){
		string s; cin>>s;
		stack<node*> st;
		for(char c:s){ //duyet ll tung ky tu
			if(isalpha(c)) //neu c la chu cai -> c la toan hang
				st.push(new node(c)); //tao node moi chua toan hang c->dua vao
			else{	//neu c ko phai toan hang->c la toan tu
				node *sign =new node(c);	//tao node moi
				sign->r=st.top(); st.pop();
				sign->l=st.top(); st.pop();
				st.push(sign);	
			}
		}
		inOrder(st.top());
		cout<<endl;
	}
}
