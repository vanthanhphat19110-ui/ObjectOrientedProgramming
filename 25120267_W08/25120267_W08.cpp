#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <algorithm>
#include <iomanip>
#include <ctime>
#include <map>
using namespace std;

struct Date
{
    int d, m, y;
};

int DayNumber(Date t)
{
    int y = t.y, m = t.m;
    if (m < 3)
    {
        y--;
        m += 12;
    }
    return 365 * y + y / 4 - y / 100 + y / 400 + (153 * m - 457) / 5 + t.d - 306;
}

string trim(const string &s)
{
    size_t start = s.find_first_not_of(" \n\t\r");
    if (start == string::npos)
        return "";
    size_t end = s.find_last_not_of(" \n\t\r");
    return s.substr(start, end - start + 1);
}

string DotSeparator(string price)
{
    string ans = "";
    int count = 0;

    for (int i = price.size() - 1; i >= 0; i--)
    {
        ans = price[i] + ans;
        count++;

        if (count == 3 && i != 0)
        {
            ans = "." + ans;
            count = 0;
        }
    }

    return ans;
}

class CItem
{
protected:
    string m_Code, m_Name;
    long long m_Price;
    int m_Quantity;

public:
    // Constructor.
    CItem(string code = "", string name = "", long long price = 0, int quantity = 0) : m_Code(code), m_Name(name), m_Price(price), m_Quantity(quantity) {}

    // Virtual destructor.
    virtual ~CItem() {}

    // Getters.
    string GetCode() const { return m_Code; }
    string GetName() const { return m_Name; }
    long long GetPrice() const { return m_Price; }
    int GetQuantity() const { return m_Quantity; }

    // Methods.
    void Sell(int quantity)
    {
        if (quantity <= 0 || m_Quantity < quantity)
            return;
        m_Quantity -= quantity;
    }

    // Pure virtual functions.
    virtual string Category() const = 0;
    virtual long long Discount(int quantity, Date day) const = 0;

    // Virtual functions.
    virtual bool IsExpired(Date day) const { return false; }

    virtual string ToString() const
    {
        return m_Code + ", " + m_Name + ", " + DotSeparator(to_string(m_Price)) + ", " + to_string(m_Quantity);
    }

    // IO operators.
    friend ostream &operator<<(ostream &out, const CItem &item)
    {
        out << item.ToString();
        return out;
    }
};

class CElectronic : public CItem
{
public:
    // Constructor.
    CElectronic(string code = "", string name = "", long long price = 0, int quantity = 0) : CItem(code, name, price, quantity) {}

    // Override pure virtual functions.
    string Category() const override { return "Dien tu"; }

    long long Discount(int quantity, Date day) const override
    {
        long long discountMoney = 0;
        if (DayNumber(day) % 7 == 6 || DayNumber(day) % 7 == 0)
            discountMoney = min(quantity * 1000000LL, quantity * m_Price * 15 / 100);
        return discountMoney;
    }
};

class CCeramic : public CItem
{
public:
    // Constructor.
    CCeramic(string code = "", string name = "", long long price = 0, int quantity = 0) : CItem(code, name, price, quantity) {}

    // Override pure virtual functions.
    string Category() const override { return "Sanh su"; }

    long long Discount(int quantity, Date day) const override
    {
        long long discountMoney = 0;
        if (DayNumber(day) % 7 == 6 || DayNumber(day) % 7 == 0)
            discountMoney = quantity * m_Price * 25 / 100;
        else if (quantity >= 6)
            discountMoney = quantity * m_Price * 10 / 100;
        return discountMoney;
    }
};

class CFood : public CItem
{
private:
    Date m_ExpDate;

public:
    // Constructor.
    CFood(string code = "", string name = "", long long price = 0, int quantity = 0, Date expiredDate = {1, 1, 1}) : CItem(code, name, price, quantity), m_ExpDate(expiredDate) {}

    // Override pure virtual functions.
    string Category() const override { return "Thuc pham"; }

    long long Discount(int quantity, Date day) const override
    {
        long long discountMoney = 0;
        if (DayNumber(m_ExpDate) - DayNumber(day) >= 0 && DayNumber(m_ExpDate) - DayNumber(day) <= 2)
            discountMoney = quantity * m_Price * 50 / 100;
        else if (DayNumber(day) % 7 == 6 || DayNumber(day) % 7 == 0)
            discountMoney = quantity * m_Price * 20 / 100;
        return discountMoney;
    }

    // Override virtual functions.
    bool IsExpired(Date day) const override { return DayNumber(m_ExpDate) - DayNumber(day) < 0; }

    string ToString() const override
    {
        stringstream ss("");
        ss << CItem::ToString() << ", HSD " << setfill('0')
           << setw(2) << m_ExpDate.d << "/"
           << setw(2) << m_ExpDate.m << "/"
           << setw(4) << m_ExpDate.y;
        return ss.str();
    }
};

class CSupermarket
{
private:
    vector<CItem *> m_Items;

public:
    // Destructor.
    ~CSupermarket()
    {
        for (CItem *item : m_Items)
            delete item;
        m_Items.clear();
    }

    // Methods.
    void ReadFile(string fileName = "INPUT.TXT")
    {
        ifstream fin(fileName);

        if (!fin)
            return;

        string line;
        while (getline(fin, line))
        {
            line = trim(line);
            if (line.empty())
                continue;

            stringstream ss(line);
            string codeStr, nameStr, priceStr, quantityStr;

            getline(ss, codeStr, ',');
            codeStr = trim(codeStr);
            getline(ss, nameStr, ',');
            nameStr = trim(nameStr);
            getline(ss, priceStr, ',');
            priceStr = trim(priceStr);
            getline(ss, quantityStr, ',');
            quantityStr = trim(quantityStr);

            if (codeStr[0] == 'E')
            {
                CItem *item = new CElectronic(codeStr, nameStr, stoll(priceStr), stoi(quantityStr));
                m_Items.push_back(item);
            }
            else if (codeStr[0] == 'C')
            {
                CItem *item = new CCeramic(codeStr, nameStr, stoll(priceStr), stoi(quantityStr));
                m_Items.push_back(item);
            }
            else if (codeStr[0] == 'F')
            {
                string expiredDateStr;
                getline(ss, expiredDateStr);
                expiredDateStr = trim(expiredDateStr);

                stringstream ds(expiredDateStr);
                char slash;
                int day, month, year;
                ds >> day >> slash >> month >> slash >> year;

                CItem *item = new CFood(codeStr, nameStr, stoll(priceStr), stoi(quantityStr), {day, month, year});
                m_Items.push_back(item);
            }
        }

        fin.close();
    }

    void Output() const
    {
        for (int i = 0; i < m_Items.size(); i++)
            cout << i + 1 << ". " << *m_Items[i] << "\n";
    }

    vector<CItem *> DealsToday(Date day) const
    {
        vector<CItem *> deals;
        for (CItem *item : m_Items)
        {
            if (item->GetQuantity() > 0 && !item->IsExpired(day) && item->Discount(1, day) > 0)
                deals.push_back(item);
        }

        stable_sort(deals.begin(), deals.end(), [day](CItem *a, CItem *b)
                    { return a->Discount(1, day) > b->Discount(1, day); });
        return deals;
    }

    long long Checkout(vector<pair<string, int>> cart, Date day)
    {
        string dayOfWeek;
        int stt = DayNumber(day) % 7;
        if (stt == 0)
            dayOfWeek = "Chu Nhat";
        else if (stt == 1)
            dayOfWeek = "Thu Hai";
        else if (stt == 2)
            dayOfWeek = "Thu Ba";
        else if (stt == 3)
            dayOfWeek = "Thu Tu";
        else if (stt == 4)
            dayOfWeek = "Thu Nam";
        else if (stt == 5)
            dayOfWeek = "Thu Sau";
        else if (stt == 6)
            dayOfWeek = "Thu Bay";

        cout << "HOA DON - " << dayOfWeek << " " << setfill('0')
             << setw(2) << day.d << "/"
             << setw(2) << day.m << "/"
             << setw(4) << day.y << "\n";

        int countSucess = 0;
        long long totalMoney = 0, totalDiscount = 0;

        for (auto product : cart)
        {
            string code = product.first;
            int quantity = product.second;
            bool isFound = false;

            for (CItem *item : m_Items)
            {
                if (item->GetCode() == code)
                {
                    isFound = true;
                    if (item->IsExpired(day))
                    {
                        cout << code << ": da qua han dung, khong ban\n";
                        break;
                    }
                    else if (item->GetQuantity() < quantity)
                    {
                        cout << code << ": khong du hang (con " << item->GetQuantity() << ")\n";
                        break;
                    }
                    else
                    {
                        countSucess++;
                        long long lineTotal = item->GetPrice() * quantity;
                        long long lineDiscount = item->Discount(quantity, day);
                        totalMoney += lineTotal;
                        totalDiscount += lineDiscount;
                        item->Sell(quantity);

                        cout << countSucess << ". " << item->GetCode() << ", "
                             << item->GetName() << ": " << quantity << " x " << DotSeparator(to_string(item->GetPrice()))
                             << " = " << DotSeparator(to_string(lineTotal)) << ", giam " << DotSeparator(to_string(lineDiscount)) << "\n";
                        break;
                    }
                }
            }

            if (!isFound)
                cout << code << ": khong co mat hang nay\n";
        }

        long long totalMoneyAfterDiscount = totalMoney - totalDiscount;
        long long extraDiscount = (totalMoneyAfterDiscount > 10000000LL) ? (totalMoneyAfterDiscount * 5 / 100) : 0;
        long long finalPayment = totalMoneyAfterDiscount - extraDiscount;

        cout << "Tong tien hang: " << DotSeparator(to_string(totalMoney)) << "\n"
             << "Giam gia mat hang: " << DotSeparator(to_string(totalDiscount)) << "\n"
             << "Giam them 5% (hoa don tren 10.000.000): " << DotSeparator(to_string(extraDiscount)) << "\n"
             << "So tien thanh toan: " << DotSeparator(to_string(finalPayment)) << "\n";
        return finalPayment;
    }

    void RemoveExpired(Date day)
    {
        for (int i = 0; i < m_Items.size();)
        {
            if (m_Items[i]->IsExpired(day))
            {
                cout << *m_Items[i] << "\n";
                delete m_Items[i];
                m_Items.erase(m_Items.begin() + i);
            }
            else
                i++;
        }
    }

    vector<CItem *> OutOfStock() const
    {
        vector<CItem *> outOfStockItems;
        for (CItem *item : m_Items)
        {
            if (item->GetQuantity() == 0)
                outOfStockItems.push_back(item);
        }
        return outOfStockItems;
    }

    void Report() const
    {
        struct Statistic
        {
            int countItems = 0;
            int quantity = 0;
            long long totalValue = 0;
        };
        map<string, Statistic> sta;

        for (CItem *item : m_Items)
        {
            string category = item->Category();
            sta[category].countItems++;
            sta[category].quantity += item->GetQuantity();
            sta[category].totalValue += item->GetQuantity() * item->GetPrice();
        }

        for (const auto &[category, statistic] : sta)
            cout << category << ", " << statistic.countItems << ", "
                 << statistic.quantity << ", " << DotSeparator(to_string(statistic.totalValue)) << "\n";
    }
};

int main()
{
    Date day = {19, 12, 2026};
    CSupermarket mySupermarket;
    mySupermarket.ReadFile("INPUT.TXT");

    cout << "======================================= DANH SACH MAT HANG =======================================\n";
    mySupermarket.Output();
    cout << "\n";

    cout << "======================================= KHUYEN MAI HOM NAY =======================================\n";
    vector<CItem *> deals = mySupermarket.DealsToday(day);
    for (int i = 0; i < deals.size(); i++)
        cout << i + 1 << ". " << *deals[i] << " (giam " << DotSeparator(to_string(deals[i]->Discount(1, day))) << ")\n";
    cout << "\n";

    cout << "========================================== GIO HANG ==========================================\n";
    cout << "Nhap gio hang (nhap dong trong de ket thuc):\n";

    vector<pair<string, int>> cart;
    string line;
    while (getline(cin, line))
    {
        line = trim(line);
        if (line.empty())
            break;

        stringstream ss(line);
        string code;
        int quantity;

        if (ss >> code >> quantity)
            cart.push_back({code, quantity});
    }

    cout << "========================================== HOA DON ==========================================\n";
    mySupermarket.Checkout(cart, day);
    cout << "\n";

    cout << "======================================= MAT HANG DA HET =======================================\n";
    vector<CItem *> outOfStock = mySupermarket.OutOfStock();
    for (int i = 0; i < outOfStock.size(); i++)
        cout << i + 1 << ". " << *outOfStock[i] << "\n";
    cout << "\n";

    cout << "======================================= MAT HANG QUA HAN =======================================\n";
    mySupermarket.RemoveExpired(day);
    cout << "\n";

    cout << "======================================= THONG KE KHO HANG =======================================\n";
    mySupermarket.Report();
    cout << "\n";

    return 0;
}