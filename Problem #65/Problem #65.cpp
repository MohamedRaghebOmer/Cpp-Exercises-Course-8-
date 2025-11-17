#include <iostream>
#include <string>
#include <vector>
using namespace std;

string ReadDateAsString(string Message)
{
    string DateString;

    cout << Message;
    getline(cin >> ws, DateString);

    return DateString;
}

vector <string> SplitString(string Date, string Delim = " ")
{
    vector <string> vWord;

    size_t Pos = 0; // The position of Delim
    string Word = ""; // Empty string

    while ((Pos = Date.find(Delim)) != string::npos)
    {
        Word = Date.substr(0, Pos); // Stor word

        if (Word != "")
            vWord.push_back(Word);

        Date.erase(0, Pos + Delim.length()); // Delet printed word from string
    }

    if (Date != "")
        vWord.push_back(Date);

    return vWord;
}

struct stDate
{
    short Year;
    short Month;
    short Day;
};

stDate StringToDate(string DateString)
{
    stDate Date;
    vector <string> vDate = SplitString(DateString, "/");

    Date.Day = stoi(vDate[0]);
    Date.Month = stoi(vDate[1]);
    Date.Year = stoi(vDate[2]);

    return Date;
}

enum enDateFormat { dmy, ydm, mdy, m_d_y, d_m_y, Normal };

string FormatDate(stDate Date, enDateFormat Format)
{
    if (Format == dmy)
    {
        return to_string(Date.Day) + "/" + to_string(Date.Month) + "/" + to_string(Date.Year);
    }
    else if (Format == ydm)
    {
        return to_string(Date.Year) + "/" + to_string(Date.Day) + "/" + to_string(Date.Month);
    }
    else if (Format == mdy)
    {
        return to_string(Date.Month) + "/" + to_string(Date.Day) + "/" + to_string(Date.Year);
    }
    else if (Format == m_d_y)
    {
        return to_string(Date.Month) + "-" + to_string(Date.Day) + "-" + to_string(Date.Year);
    }
    else if (Format == d_m_y)
    {
        return to_string(Date.Day) + "-" + to_string(Date.Month) + "-" + to_string(Date.Year);
    }
    else
    {
        return "Day: " + to_string(Date.Day) + ", Month: "
            + to_string(Date.Month) + ", Year: " + to_string(Date.Year);
    }
}

int main()
{
    string DateString = ReadDateAsString("Please enter date dd/mm/yyyy: ");
    stDate Date = StringToDate(DateString);

    cout << endl;
    cout << FormatDate(Date, dmy) << endl;
    cout << endl;
    cout << FormatDate(Date, ydm) << endl;
    cout << endl;
    cout << FormatDate(Date, mdy) << endl;
    cout << endl;
    cout << FormatDate(Date, m_d_y) << endl;
    cout << endl;
    cout << FormatDate(Date, d_m_y) << endl;
    cout << endl;
    cout << FormatDate(Date, Normal) << endl;

    return 0;
}