
#include<bits/stdc++.h>
using namespace std;

// Khai báo cấu trúc một node trong cây nhị phân
struct node{
    int d;                  // d: giá trị lưu trong node
    node *l=NULL, *r=NULL;  // l: con trỏ đến node con trái
                            // r: con trỏ đến node con phải

    // Hàm khởi tạo node với giá trị d
    node(int d){
        this->d=d;
    }
};

// Khai báo các biến toàn cục
int par, chi;   // par: giá trị node cha
                // chi: giá trị node con

char c;         // c xác định vị trí node con:
                // 'L': node con nằm bên trái
                // 'R': node con nằm bên phải

// Hàm xây dựng cây nhị phân
// root: node hiện tại đang xét
void build(node *root){

    // Nếu node hiện tại rỗng thì kết thúc
    if(root==NULL) return;

    // Kiểm tra node hiện tại có phải node cha cần tìm không
    if(root->d==par){

        // Nếu c = 'L', tạo node con bên trái
        if(c=='L')
            root->l=new node(chi);

        // Ngược lại, tạo node con bên phải
        else
            root->r=new node(chi);
    }

    // Nếu chưa tìm thấy node cha ở node hiện tại
    else{

        // Tìm kiếm node cha trong cây con trái
        build(root->l);

        // Tìm kiếm node cha trong cây con phải
        build(root->r);
    }
}

// Hàm duyệt cây theo thứ tự Level-order
// Level-order: Duyệt từng tầng từ trên xuống dưới
// Trong cùng một tầng: duyệt từ trái sang phải
void levelOrder(node *root){

    // Khởi tạo hàng đợi lưu các node cần duyệt
    queue<node*> q;

    // Đưa node gốc vào hàng đợi đầu tiên
    q.push(root);

    // Tiếp tục duyệt khi hàng đợi chưa rỗng
    while(q.size()){

        // Lấy node ở đầu hàng đợi
        node *f=q.front();

        // Xóa node vừa lấy ra khỏi hàng đợi
        q.pop();

        // In giá trị của node hiện tại
        cout<<f->d<<" ";

        // Nếu node hiện tại có con trái
        // Đưa node con trái vào cuối hàng đợi
        if(f->l!=NULL)
            q.push(f->l);

        // Nếu node hiện tại có con phải
        // Đưa node con phải vào cuối hàng đợi
        if(f->r!=NULL)
            q.push(f->r);
    }
}

int main(){

    int t;
    cin>>t;                  // Nhập số lượng bộ test

    while(t--){

        int n;
        cin>>n;              // Nhập số lượng cạnh của cây

        node *root=NULL;     // Ban đầu cây chưa có node gốc

        // Đọc lần lượt n cạnh của cây
        while(n--){

            // Nhập node cha, node con và vị trí node con
            cin>>par>>chi>>c;

            // Nếu cây chưa có node gốc
            // Lấy node cha của cạnh đầu tiên làm node gốc
            if(root==NULL){
                root=new node(par);
            }

            // Tìm node cha và thêm node con vào cây
            build(root);
        }

        // Sau khi xây dựng xong cây
        // Tiến hành duyệt cây theo Level-order
        levelOrder(root);

        // Xuống dòng sau mỗi bộ test
        cout<<endl;
    }
}
