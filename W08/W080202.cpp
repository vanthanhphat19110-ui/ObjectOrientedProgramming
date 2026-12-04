#include <iostream>
using namespace std;

/* AI declaration: Sinh viên không sử dụng AI trong quá trình làm bài tập này. */

class B
{
public:
    // Constructors.
    B() { cout << "B::B()\n"; }
    B(int t) { cout << "B::B(int)\n"; }
    B(int t, int k) { cout << "B::B(int,int)\n"; }
    B(const B &src) { cout << "B::B(const B&)\n"; }

    // Operator.
    B &operator=(const B &src)
    {
        cout << "B::operator=()\n";
        return *this;
    }

    // Methods.
    virtual void doSth(int x) { cout << "B::doSth(int)\n"; }
    void doSthE(int x) { cout << "B::doSthE(int)\n"; }

    // Virtual destructor.
    virtual ~B() { cout << "B::~B()\n"; }
};

class D : public B
{
public:
    // Constructors.
    D() { cout << "D::D()\n"; }
    D(int t) : B(t) { cout << "D::D(int)\n"; }
    D(int t, int k) { cout << "D::D(int, int)\n"; }
    D(const D &src) : B(src) { cout << "D::D(const D&)\n"; }

    // Operator.
    D &operator=(const D &src)
    {
        cout << "D::operator=()\n";
        return *this;
    }

    // Methods.
    void doSth(int x) { cout << "D::doSth(int)\n"; }
    void doSthE(int x) { cout << "D::doSthE(int)\n"; }

    // Destructor.
    ~D() { cout << "D::~D()\n"; }
};

void testing(B &first, D second)
{
    cout << "Testing 3: " << endl;
    D x;
    x = second;
    first.doSth(1);
    first.doSthE(2);
    cout << "Testing 4: " << endl;
    x.doSth(3);
    x.doSthE(4);
}

int main()
{
    cout << "Testing 1: " << endl;
    D x(5), y(3, 7);
    cout << "Testing 2: " << endl;
    testing(x, y);
    cout << "Testing 5: " << endl;
    return 0;

    // Output:
    // Testing 1:
    // B::B(int)
    // D::D(int)
    // B::B()
    // D::D(int, int)
    // Testing 2:
    // B::B(const B&)
    // D::D(const D&)
    // Testing 3:
    // B::B()
    // D::D()
    // D::operator=()
    // D::doSth(int)
    // B::doSthE(int)
    // Testing 4:
    // D::doSth(int)
    // D::doSthE(int)
    // D::~D()
    // B::~B()
    // D::~D()
    // B::~B()
    // Testing 5:
    // D::~D()
    // B::~B()
    // D::~D()
    // B::~B()

    /* Giải thích:
    - Câu lệnh: cout << "Testing 1: " << endl;
    ==> Kết quả: in ra màn hình dòng chữ: "Testing 1: ".
    - Câu lệnh: D x(5), y(3, 7);
    ==> Kết quả: tạo đối tượng x và y.
    +) Tạo đối tượng x:
        . Gọi constructor 1 tham số của class B: in ra màn hình dòng chữ "B::B(int)".
        . Gọi constructor 1 tham số của class D: in ra màn hình dòng chữ "D::D(int)".
    +) Tạo đối tượng y:
        . Gọi default constructor của class B: in ra màn hình dòng chữ "B::B()".
        . Gọi constructor 2 tham số của class D: in ra màn hình dòng chữ "D::D(int, int)".
    - Câu lệnh: cout << "Testing 2: " << endl;
    ==> Kết quả: in ra màn hình dòng chữ: "Testing 2: ".
    - Câu lệnh: testing(x, y);
    ==> Kết quả: gọi hàm testing() với x đóng vai trò là first, y đóng vai trò là second. Trong đó:
    +) x được truyền vào hàm theo kiểu pass-by-reference nên không tạo bản sao.
    +) y được truyền vào hàm theo kiểu pass-by-value nên trước khi thực thi hàm testing() thì ta tạo một bản sao của y.
        . Gọi copy constructor của class B: in ra màn hình dòng chữ "B::B(const B&)".
        . Gọi copy constructor của class D: in ra màn hình dòng chữ "D::D(const D&)".
    - Thực thi hàm testing():
    +) Câu lệnh: cout << "Testing 3: " << endl;
    ==> Kết quả: in ra màn hình dòng chữ: "Testing 3: ".
    +) Câu lệnh: D x;
    ==> Kết quả: tạo đối tượng x (biến cục bộ trong hàm testing(), khác với biến x trong hàm main()).
        . Gọi default constructor của class B: in ra màn hình dòng chữ "B::B()".
        . Gọi default constructor của class D: in ra màn hình dòng chữ "D::D()".
    +) Câu lệnh: x = second;
    ==> Kết quả: gán x bằng second. Gọi copy assignment operator của class D, in ra màn hình dòng chữ "D::operator=()".
    +) Câu lệnh: first.doSth(1);
    ==> Kết quả: first hiện đang là tham chiếu của lớp cha (class B) trỏ đến ô nhớ của đối tượng x (trong hàm main()) thuộc lớp con (class D),
    hàm doSth() trong class B được khai báo "virtual" nên chương trình áp dụng tính đa hình, gọi phiên bản ghi đè ở trong class D.
    Do đó, nó in ra màn hình là: "D::doSth(int)".
    +) Câu lệnh: first.doSthE(2);
    ==> Kết quả: hàm doSthE() trong class B không được khai báo "virtual" nên chương trình không áp dụng tính đa hình. Do đó, nó thực thi
    logic của hàm doSthE() trong class B, in ra màn hình là: "B::doSthE(int)".
    +) Câu lệnh: cout << "Testing 4: " << endl;
    ==> Kết quả: in ra màn hình dòng chữ: "Testing 4: ".
    +) Câu lệnh: x.doSth(3); x.doSthE(4);
    ==> Kết quả: đối tượng x (biến cục bộ trong hàm testing()) đang có kiểu dữ liệu là D. Do đó, chương trình gọi hàm doSth() và
    doSthE() trong class D, in ra màn hình lần lượt là: "D::doSth(int)", "D::doSthE(int)".
    +) Kết thúc hàm testing(): chương trình sẽ xóa các đối tượng theo thứ tự ngược lại với thứ tự mà nó đã tạo ra.
    +) Xóa đối tượng x (biến cục bộ trong hàm testing()):
        . Gọi destructor của class D: in ra màn hình dòng chữ "D::~D()".
        . Gọi virtual destructor của class B: in ra màn hình dòng chữ "B::~B()".
    +) Xóa bản sao của đối tượng y mà ta đã tạo ra trước khi thực thi hàm testing():
        . Gọi destructor của class D: in ra màn hình dòng chữ "D::~D()".
        . Gọi virtual destructor của class B: in ra màn hình dòng chữ "B::~B()".
    - Quay trở lại hàm main(), chương trình sẽ thực hiện tiếp câu lệnh: cout << "Testing 5: " << endl;
    ==> Kết quả: in ra màn hình dòng chữ "Testing 5: ".
    - Kết thúc hàm main(): chương trình sẽ xóa các đối tượng theo thứ tự ngược lại với thứ tự mà nó đã tạo ra.
    +) Xóa đối tượng y:
        . Gọi destructor của class D: in ra màn hình dòng chữ "D::~D()".
        . Gọi virtual destructor của class B: in ra màn hình dòng chữ "B::~B()".
    +) Xóa đối tượng x (biến cục bộ trong hàm main()):
        . Gọi destructor của class D: in ra màn hình dòng chữ "D::~D()".
        . Gọi virtual destructor của class B: in ra màn hình dòng chữ "B::~B()".
     */
}