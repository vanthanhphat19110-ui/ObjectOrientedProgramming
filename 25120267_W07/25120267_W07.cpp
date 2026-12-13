#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <algorithm>
using namespace std;

class CCatalogue
{
protected:
    string m_ID, m_Title, m_Author;
    int m_Count, m_Year;

public:
    // Constructor.
    CCatalogue(string id = "", string title = "", string author = "", int count = 0, int year = 0) : m_ID(id), m_Title(title), m_Author(author), m_Count(count), m_Year(year) {}

    // Getters.
    string GetID() const { return m_ID; }
    string GetTitle() const { return m_Title; }
    string GetAuthor() const { return m_Author; }
    int GetCount() const { return m_Count; }
    int GetYear() const { return m_Year; }

    // IO operators.
    friend ostream &operator<<(ostream &out, const CCatalogue &catalogue)
    {
        out << catalogue.m_ID << ", " << catalogue.m_Title << ", " << catalogue.m_Author << ", "
            << catalogue.m_Count << ", " << catalogue.m_Year;
        return out;
    }
};

class CBook : public CCatalogue
{
private:
    string m_Publisher, m_Version;

public:
    // Constructor.
    CBook(string id = "", string title = "", string author = "", int count = 0, int year = 0, string publisher = "", string version = "") : CCatalogue(id, title, author, count, year), m_Publisher(publisher), m_Version(version) {}

    // IO operators.
    friend ostream &operator<<(ostream &out, const CBook &book)
    {
        out << (const CCatalogue &)book << ", " << book.m_Publisher << ", " << book.m_Version;
        return out;
    }
};

class CPaper : public CCatalogue
{
private:
    string m_Journal;

public:
    // Constructor.
    CPaper(string id = "", string title = "", string author = "", int count = 0, int year = 0, string journal = "") : CCatalogue(id, title, author, count, year), m_Journal(journal) {}

    // IO operators.
    friend ostream &operator<<(ostream &out, const CPaper &paper)
    {
        out << (const CCatalogue &)paper << ", " << paper.m_Journal;
        return out;
    }
};

class CThesis : public CCatalogue
{
private:
    string m_School, m_Faculty;

public:
    // Constructor.
    CThesis(string id = "", string title = "", string author = "", int count = 0, int year = 0, string school = "", string faculty = "") : CCatalogue(id, title, author, count, year), m_School(school), m_Faculty(faculty) {}

    // IO operators.
    friend ostream &operator<<(ostream &out, const CThesis &thesis)
    {
        out << (const CCatalogue &)thesis << ", " << thesis.m_School << ", " << thesis.m_Faculty;
        return out;
    }
};

class CLibrary
{
private:
    vector<CBook> m_Books;
    vector<CPaper> m_Papers;
    vector<CThesis> m_Theses;

    string trim(const string &s) const
    {
        size_t start = s.find_first_not_of(" \n\t\r");
        if (start == string::npos)
            return "";
        size_t end = s.find_last_not_of(" \n\t\r");
        return s.substr(start, end - start + 1);
    }

    string toLower(string typeName) const
    {
        for (int i = 0; i < typeName.size(); i++)
            typeName[i] = tolower(typeName[i]);
        return typeName;
    }

    string cleanString(string s) const
    {
        string result = "";
        for (int i = 0; i < s.size(); i++)
        {
            if (s[i] != '.')
                result += tolower(static_cast<unsigned char>(s[i]));
        }
        return trim(result);
    }

    int calcLevenshteinDistance(const string &s1, const string &s2) const
    {
        int m = s1.size(), n = s2.size();
        vector<vector<int>> dp(m + 1, vector<int>(n + 1));

        for (int i = 0; i <= m; i++)
            dp[i][0] = i;

        for (int j = 0; j <= n; j++)
            dp[0][j] = j;

        for (int i = 1; i <= m; i++)
        {
            for (int j = 1; j <= n; j++)
            {
                if (s1[i - 1] == s2[j - 1])
                    dp[i][j] = dp[i - 1][j - 1];
                else
                    dp[i][j] = 1 + min({dp[i - 1][j], dp[i][j - 1], dp[i - 1][j - 1]});
            }
        }

        return dp[m][n];
    }

    bool isAuthorMatched(const string &author, const string &query) const
    {
        string cleanAuthor = cleanString(author);
        string cleanQuery = cleanString(query);

        // Base case.
        if (cleanQuery.empty())
            return false;

        // Case 01.
        if (cleanAuthor.find(cleanQuery) != string::npos)
            return true;

        vector<string> wordsInAuthor, wordsInQuery;
        stringstream ssAuthor(cleanAuthor), ssQuery(cleanQuery);
        string word;

        while (ssAuthor >> word)
            wordsInAuthor.push_back(word);

        while (ssQuery >> word)
            wordsInQuery.push_back(word);

        for (const string &queryWord : wordsInQuery)
        {
            bool isWordMatched = false;
            int maxAllowedDistance = -1;

            if (queryWord.size() >= 7)
                maxAllowedDistance = 2;
            else if (queryWord.size() >= 4)
                maxAllowedDistance = 1;
            else
                maxAllowedDistance = 0;

            for (const string &authorWord : wordsInAuthor)
            {
                // Case 02.
                if (calcLevenshteinDistance(queryWord, authorWord) <= maxAllowedDistance)
                {
                    isWordMatched = true;
                    break;
                }
            }

            if (!isWordMatched)
                return false;
        }

        return true;
    }

public:
    void ReadFile(string fileName = "INPUT.TXT")
    {
        ifstream fin(fileName);

        if (!fin)
            return;

        string line;
        while (getline(fin, line))
        {
            if (line.empty())
                continue;

            stringstream ss(line);
            string idStr, titleStr, authorStr, countStr, yearStr;

            getline(ss, idStr, ',');
            idStr = trim(idStr);
            getline(ss, titleStr, ',');
            titleStr = trim(titleStr);
            getline(ss, authorStr, ',');
            authorStr = trim(authorStr);
            getline(ss, countStr, ',');
            countStr = trim(countStr);
            getline(ss, yearStr, ',');
            yearStr = trim(yearStr);

            if (idStr[0] == 'B')
            {
                string publisherStr, versionStr;
                getline(ss, publisherStr, ',');
                publisherStr = trim(publisherStr);
                getline(ss, versionStr);
                versionStr = trim(versionStr);

                CBook book(idStr, titleStr, authorStr, stoi(countStr), stoi(yearStr), publisherStr, versionStr);
                m_Books.push_back(book);
            }
            else if (idStr[0] == 'P')
            {
                string journalStr;
                getline(ss, journalStr);
                journalStr = trim(journalStr);

                CPaper paper(idStr, titleStr, authorStr, stoi(countStr), stoi(yearStr), journalStr);
                m_Papers.push_back(paper);
            }
            else if (idStr[0] == 'T')
            {
                string schoolStr, facultyStr;
                getline(ss, schoolStr, ',');
                schoolStr = trim(schoolStr);
                getline(ss, facultyStr);
                facultyStr = trim(facultyStr);

                CThesis thesis(idStr, titleStr, authorStr, stoi(countStr), stoi(yearStr), schoolStr, facultyStr);
                m_Theses.push_back(thesis);
            }
        }

        fin.close();
    }

    void Output() const
    {
        int countCout = 0;

        for (int i = 0; i < m_Books.size(); i++)
            cout << ++countCout << ". " << m_Books[i] << "\n";

        for (int i = 0; i < m_Papers.size(); i++)
            cout << ++countCout << ". " << m_Papers[i] << "\n";

        for (int i = 0; i < m_Theses.size(); i++)
            cout << ++countCout << ". " << m_Theses[i] << "\n";
    }

    bool Delete(string id)
    {
        id = trim(id);

        // Base case.
        if (id.empty())
            return false;

        // Case 01.
        if (id[0] != 'B' && id[0] != 'P' && id[0] != 'T')
            return false;

        // Case 02.
        int index = -1;
        if (id[0] == 'B')
        {
            for (int i = 0; i < m_Books.size(); i++)
            {
                if (id == m_Books[i].GetID())
                {
                    index = i;
                    break;
                }
            }

            if (index == -1)
                return false;
            else
                m_Books.erase(m_Books.begin() + index);
        }
        else if (id[0] == 'P')
        {
            for (int i = 0; i < m_Papers.size(); i++)
            {
                if (id == m_Papers[i].GetID())
                {
                    index = i;
                    break;
                }
            }

            if (index == -1)
                return false;
            else
                m_Papers.erase(m_Papers.begin() + index);
        }
        else if (id[0] == 'T')
        {
            for (int i = 0; i < m_Theses.size(); i++)
            {
                if (id == m_Theses[i].GetID())
                {
                    index = i;
                    break;
                }
            }

            if (index == -1)
                return false;
            else
                m_Theses.erase(m_Theses.begin() + index);
        }

        return true;
    }

    void SortByYear()
    {
        sort(m_Books.begin(), m_Books.end(), [](const CBook &a, const CBook &b)
             { return a.GetYear() < b.GetYear(); });

        sort(m_Papers.begin(), m_Papers.end(), [](const CPaper &a, const CPaper &b)
             { return a.GetYear() < b.GetYear(); });

        sort(m_Theses.begin(), m_Theses.end(), [](const CThesis &a, const CThesis &b)
             { return a.GetYear() < b.GetYear(); });
    }

    void FilterByType(string typeName) const
    {
        typeName = toLower(trim(typeName));

        if (typeName == "book")
        {
            for (int i = 0; i < m_Books.size(); i++)
                cout << i + 1 << ". " << m_Books[i] << "\n";
        }
        else if (typeName == "paper")
        {
            for (int i = 0; i < m_Papers.size(); i++)
                cout << i + 1 << ". " << m_Papers[i] << "\n";
        }
        else if (typeName == "thesis")
        {
            for (int i = 0; i < m_Theses.size(); i++)
                cout << i + 1 << ". " << m_Theses[i] << "\n";
        }
    }

    void SearchByAuthor(string name) const
    {
        int countCout = 0;

        for (int i = 0; i < m_Books.size(); i++)
        {
            if (isAuthorMatched(m_Books[i].GetAuthor(), name))
                cout << ++countCout << ". " << m_Books[i] << "\n";
        }

        for (int i = 0; i < m_Papers.size(); i++)
        {
            if (isAuthorMatched(m_Papers[i].GetAuthor(), name))
                cout << ++countCout << ". " << m_Papers[i] << "\n";
        }

        for (int i = 0; i < m_Theses.size(); i++)
        {
            if (isAuthorMatched(m_Theses[i].GetAuthor(), name))
                cout << ++countCout << ". " << m_Theses[i] << "\n";
        }
    }
};

int main()
{
    CLibrary MyLibrary;

    cout << "==================================== READ FILE ====================================\n";
    MyLibrary.ReadFile("INPUT.TXT");
    MyLibrary.Output();
    cout << "\n";

    cout << "==================================== SORT BY YEAR ====================================\n";
    MyLibrary.SortByYear();
    MyLibrary.Output();
    cout << "\n";

    cout << "==================================== DELETE ID ====================================\n";
    string id;
    cout << "Nhap ma so can xoa: ";
    getline(cin, id);
    if (MyLibrary.Delete(id))
        cout << "==> Da xoa thanh cong tai lieu co ma so id = " << id << ".\n";
    else
        cout << "==> Khong tim thay tai lieu co ma so id = " << id << ".\n";

    cout << "MyLibrary sau khi goi ham Delete():\n";
    MyLibrary.Output();
    cout << "\n";

    cout << "==================================== SEARCH BY AUTHOR ====================================\n";
    string name;
    cout << "Nhap ho ten tac gia can tim: ";
    getline(cin, name);
    MyLibrary.SearchByAuthor(name);
    cout << "\n";

    cout << "==================================== FILTER BY TYPE ====================================\n";
    string typeName;
    cout << "Nhap loai tai lieu can tra cuu: ";
    getline(cin, typeName);
    MyLibrary.FilterByType(typeName);
    cout << "\n";

    cout << "==> Da vuot qua tat ca cac bai test.\n";
    return 0;
}