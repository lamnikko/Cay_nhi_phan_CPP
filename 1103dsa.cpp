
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

int n;                  // Số lượng node của cây
int pre[1001];          // Mảng lưu thứ tự duyệt Preorder
int curIdx;             // Vị trí hiện tại đang xét trong mảng Preorder

map<int, int> indexOf;  // Lưu vị trí của từng giá trị trong mảng Inorder
                        // indexOf[x] = vị trí của x trong Inorder

// Hàm xây dựng cây nhị phân từ hai dãy Inorder và Preorder
// l, r: phạm vi đang xét trong mảng Inorder
node* build(int l, int r){

    // Nếu phạm vi không hợp lệ thì không có node
    // Trả về NULL để kết thúc nhánh đệ quy
    if(l>r) return NULL;

    // Theo Preorder: node gốc luôn được thăm đầu tiên
    // Lấy giá trị node gốc từ mảng Preorder tại vị trí curIdx
    node *root= new node(pre[curIdx]);

    // Tìm vị trí của node gốc trong mảng Inorder
    // Vị trí m chia mảng thành hai phần:
    // Bên trái m: các node thuộc cây con trái
    // Bên phải m: các node thuộc cây con phải
    int m=indexOf[pre[curIdx]];

    // Chuyển sang node tiếp theo trong mảng Preorder
    curIdx++;

    // Xây dựng cây con trái trước
    // Các node nằm trong đoạn [l, m-1] của Inorder
    root->l=build(l, m-1);

    // Sau khi xây dựng xong cây con trái,
    // tiếp tục xây dựng cây con phải
    // Các node nằm trong đoạn [m+1, r] của Inorder
    root->r=build(m+1, r);

    // Trả về node gốc của cây vừa xây dựng
    return root;
}

// Hàm duyệt cây theo thứ tự Postorder
// Quy tắc: Trái -> Phải -> Gốc
void postOrder(node *root){

    // Nếu node rỗng thì kết thúc đệ quy
    if(root==NULL) return;

    // Bước 1: Duyệt toàn bộ cây con trái
    postOrder(root->l);

    // Bước 2: Duyệt toàn bộ cây con phải
    postOrder(root->r);

    // Bước 3: In giá trị node gốc
    cout<<root->d<<" ";
}

int main(){

    int t;
    cin>>t;                 // Nhập số lượng bộ test

    while(t--){

        cin>>n;             // Nhập số lượng node của cây

        // Đọc dãy Inorder và lưu vị trí từng phần tử
        for(int i=0; i<n; ++i){
            int e;
            cin>>e;

            // Lưu vị trí của giá trị e trong Inorder
            // Ví dụ: indexOf[1] = 3
            indexOf[e]=i;
        }

        // Đọc dãy Preorder
        for(int i=0; i<n; ++i)
            cin>>pre[i];

        // Bắt đầu xây dựng cây từ phần tử đầu tiên của Preorder
        curIdx=0;

        // Xây dựng cây nhị phân hoàn chỉnh
        // Ban đầu xét toàn bộ phạm vi Inorder từ 0 đến n-1
        node *root=build(0, n-1);

        // Sau khi có cây, duyệt theo Postorder và in kết quả
        postOrder(root);

        cout<<endl;

        // Xóa dữ liệu map để chuẩn bị cho bộ test tiếp theo
        indexOf.clear();
    }
}
