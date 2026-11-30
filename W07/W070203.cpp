#include <iostream>
using namespace std;

/* AI Declaration: Sinh viên không sử dụng AI trong quá trình làm bài tập này. */

/* Trả lời:
a. Không thể tạo đối tượng của lớp absList. Lớp absList được gọi là lớp trừu tượng (abstract class).
b. Hàm hủy ~linearList() chạy tổng cộng 9 lần. Giải thích:
+) Câu lệnh: absList *lnkLst = new linearList(37);
==> Tạo ra một đối tượng của lớp linearList có dataId = 37, được quản lý bởi con trỏ lnkLst của lớp absList.
+) Vòng lặp: for (int i = 1; i <= 8; i++) { lnkLst = lnkLst->addFirst(i * i - 7 * i); }
==> Tạo ra thêm một đối tượng mới ở đầu danh sách trong mỗi vòng lặp. Tổng cộng có 8 vòng lặp nên có 8 đối tượng được tạo mới.
==> Sau vòng lặp for, danh sách do con trỏ lnkLst đang có tổng cộng 9 đối tượng.
+) Câu lệnh: delete lnkLst;
==> lnkLst là một con trỏ của lớp absList, có hàm hủy ~absList() đã khai báo virtual, nên cơ chế đa hình được kích hoạt.
Nó gọi hàm hủy ~linearList() của lớp con. Trong hàm hủy ~linearList(), có lệnh delete subLst, sẽ gọi hàm hủy của đối tượng
kế tiếp trong danh sách, cứ như vậy cho tới hết danh sách.
==> Như vậy, hàm hủy ~linearList() được gọi tổng cộng 9 lần, xóa tất cả 9 đối tượng có trong danh sách.
e. Cấu trúc dữ liệu của lớp linearList là singly linked list (danh sách liên kết đơn).
 */

class absList
{ // Bắt đầu của lớp absList
protected:
    int dataId;

public:
    absList(int pId = 0) { dataId = pId; }
    virtual ~absList() {}
    int getData() { return dataId; }
    virtual absList *addFirst(int pId) = 0;
    virtual absList *getSubItem() = 0;
    virtual void showAll(ostream &) = 0;
    virtual int countAll() { return 0; }
}; // Kết thức lớp absList

// Lớp linearList
class linearList : public absList
{
    absList *subLst;

public:
    linearList(int pId) : absList(pId) { subLst = NULL; }

    virtual ~linearList()
    {
        if (subLst != NULL)
            delete subLst;
    }

    virtual absList *addFirst(int pId)
    {
        linearList *Lst = new linearList(pId);
        Lst->subLst = this;
        return Lst;
    }

    virtual absList *getSubItem()
    {
        return subLst;
    }

    // Câu d.
    virtual void showAll(ostream &outDev)
    {
        outDev << dataId << " ";
        if (subLst != nullptr)
            subLst->showAll(outDev);
    }

    // Câu c.
    virtual int countAll()
    {
        if (subLst != nullptr)
            return 1 + subLst->countAll();
        return 1;
    }

}; // Kết thúc linearList

class simpleList : public absList
{
public:
    simpleList(int pId) : absList(pId) {}

    virtual absList *addFirst(int pId)
    {
        dataId = pId;
        return this;
    }

    virtual absList *getSubItem() { return NULL; }
    virtual void showAll(ostream &outDev) { outDev << dataId << " "; }
    virtual int countAll() { return 1; }
};

void main()
{
    simpleList *sLst = new simpleList(-13);
    absList *lnkLst = new linearList(37);

    for (int i = 1; i <= 8; i++)
    {
        lnkLst = lnkLst->addFirst(i * i - 7 * i);
    }

    delete lnkLst;
}