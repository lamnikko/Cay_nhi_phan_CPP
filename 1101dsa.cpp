
#include<bits/stdc++.h>
#define ll long long
using namespace std;

// Khai báo cấu trúc Node (mỗi node là một nút trong cây nhị phân)
struct node{
    char d;              // d lưu ký tự của node: toán hạng hoặc toán tử
    node *l = NULL;      // Con trỏ l trỏ đến node con bên trái
    node *r = NULL;      // Con trỏ r trỏ đến node con bên phải

    // Hàm khởi tạo node, nhận vào một ký tự d
    node(char d){
        this->d = d;     // Gán ký tự truyền vào cho biến d của node
    }
};

// Hàm duyệt cây theo thứ tự giữa (Inorder Traversal)
// Quy tắc: Trái -> Gốc -> Phải
void inOrder(node *root){

    // Nếu node hiện tại không tồn tại thì dừng đệ quy
    if(root == NULL) return;

    // Bước 1: Duyệt toàn bộ cây con bên trái trước
    inOrder(root->l);

    // Bước 2: In giá trị của node hiện tại (node gốc)
    cout << root->d;

    // Bước 3: Duyệt toàn bộ cây con bên phải
    inOrder(root->r);
}

int main(){

    // Nhập số lượng bộ test
    int t;
    cin >> t;

    // Lặp qua từng bộ test
    while(t--){

        // Nhập biểu thức hậu tố (Postfix Expression)
        string s;
        cin >> s;

        // Khai báo stack lưu địa chỉ các node của cây
        // Mỗi phần tử trong stack là một con trỏ node*
        stack<node*> st;

        // Duyệt lần lượt từng ký tự trong biểu thức hậu tố
        for(char c : s){

            // Nếu c là chữ cái thì coi c là toán hạng
            if(isalpha(c))

                // Tạo node mới chứa toán hạng c rồi đưa vào stack
                st.push(new node(c));

            // Nếu không phải chữ cái thì coi c là toán tử (+, -, *, /...)
            else{

                // Tạo node mới chứa toán tử c
                node *sign = new node(c);

                // Lấy phần tử trên cùng của stack làm cây con bên phải
                // Vì trong biểu thức hậu tố, toán hạng bên phải
                // được đưa vào stack sau toán hạng bên trái
                sign->r = st.top();

                // Xóa node vừa lấy ra khỏi stack
                st.pop();

                // Lấy phần tử tiếp theo làm cây con bên trái
                sign->l = st.top();

                // Xóa node vừa lấy ra khỏi stack
                st.pop();

                // Đưa node toán tử (đã có 2 cây con)
                // trở lại stack để tiếp tục xây dựng cây
                st.push(sign);
            }
        }

        // Sau khi duyệt hết biểu thức hậu tố,
        // stack chỉ còn một node duy nhất: node gốc của cây biểu thức

        // Duyệt cây theo thứ tự giữa để đưa ra biểu thức trung tố
        inOrder(st.top());

        // Xuống dòng sau mỗi bộ test
        cout << endl;
    }
}
