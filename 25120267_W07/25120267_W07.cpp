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
    string getID() const { return m_ID; }
    string getTitle() const { return m_Title; }
    string getAuthor() const { return m_Author; }
    int getCount() const { return m_Count; }
    int getYear() const { return m_Year; }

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

    string toLower(string typeName)
    {
        for (int i = 0; i < typeName.size(); i++)
            typeName[i] = tolower(typeName[i]);
        return typeName;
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
            getline(ss, titleStr, ',');
            getline(ss, authorStr, ',');
            getline(ss, countStr, ',');
            getline(ss, yearStr, ',');

            if (idStr[0] == 'B')
            {
                string publisherStr, versionStr;
                getline(ss, publisherStr, ',');
                getline(ss, versionStr);
                CBook book(idStr, titleStr, authorStr, stoi(countStr), stoi(yearStr), publisherStr, versionStr);
                m_Books.push_back(book);
            }
            else if (idStr[0] == 'P')
            {
                string journalStr;
                getline(ss, journalStr);
                CPaper paper(idStr, titleStr, authorStr, stoi(countStr), stoi(yearStr), journalStr);
                m_Papers.push_back(paper);
            }
            else if (idStr[0] == 'T')
            {
                string schoolStr, facultyStr;
                getline(ss, schoolStr, ',');
                getline(ss, facultyStr);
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
        int index = -1;
        if (id[0] == 'B')
        {
            for (int i = 0; i < m_Books.size(); i++)
            {
                if (id == m_Books[i].getID())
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
                if (id == m_Papers[i].getID())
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
                if (id == m_Theses[i].getID())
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
             { return a.getYear() < b.getYear(); });

        sort(m_Papers.begin(), m_Papers.end(), [](const CPaper &a, const CPaper &b)
             { return a.getYear() < b.getYear(); });

        sort(m_Theses.begin(), m_Theses.end(), [](const CThesis &a, const CThesis &b)
             { return a.getYear() < b.getYear(); });
    }

    void FilterByType(string typeName)
    {
        typeName = toLower(typeName);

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
};

int main()
{
    return 0;
}