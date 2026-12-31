
#include<bits/stdc++.h>
using namespace std;

// Khai báo mảng tree để lưu các node của cây biểu thức
// Mỗi phần tử là một chuỗi, có thể chứa:
// - Toán tử: +, -, *, /
// - Toán hạng: các số nguyên
string tree[1001];

// Hàm calc(i) dùng để tính giá trị biểu thức
// bắt đầu từ node có chỉ số i trong mảng tree
int calc(int i){

    // Nếu node hiện tại là phép cộng
    // Cây con trái có chỉ số 2*i+1
    // Cây con phải có chỉ số 2*i+2
    // Tính giá trị hai cây con rồi cộng lại
    if(tree[i]=="+")
        return calc(2*i+1) + calc(2*i+2);

    // Nếu node hiện tại là phép trừ
    // Lấy giá trị cây con trái trừ giá trị cây con phải
    else if(tree[i]=="-")
        return calc(2*i+1) - calc(2*i+2);

    // Nếu node hiện tại là phép nhân
    // Nhân giá trị của hai cây con
    else if(tree[i]=="*")
        return calc(2*i+1) * calc(2*i+2);

    // Nếu node hiện tại là phép chia
    // Chia giá trị cây con trái cho giá trị cây con phải
    else if(tree[i]=="/")
        return calc(2*i+1) / calc(2*i+2);

    // Nếu node hiện tại không phải toán tử
    // thì đây là node lá chứa một số nguyên
    else
        // Chuyển chuỗi thành số nguyên bằng stoi()
        // Sau đó trả về giá trị của node lá
        return stoi(tree[i]);
}

int main(){

    // Nhập số lượng bộ test
    int t;
    cin>>t;

    // Lặp để xử lý từng bộ test
    while(t--){

        // Nhập số lượng node của cây
        int n;
        cin>>n;

        // Nhập nội dung các node của cây
        // Các node được lưu lần lượt vào mảng tree
        // Node gốc nằm ở vị trí 0
        for(int i=0; i<n; ++i)
            cin>>tree[i];

        // Gọi hàm calc(0) để tính giá trị biểu thức
        // Bắt đầu từ node gốc tại vị trí 0
        // Kết quả được in ra màn hình
        cout<<calc(0)<<endl;
    }
}
