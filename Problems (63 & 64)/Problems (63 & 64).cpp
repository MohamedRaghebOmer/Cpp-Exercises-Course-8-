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

string DateToString(stDate Date)
{
    return to_string(Date.Day) + "/" + to_string(Date.Month) + "/" + to_string(Date.Year);
}

int main()
{
    string DateString = ReadDateAsString("Please enter date dd/mm/yyyy: ");
    stDate Date = StringToDate(DateString);

    cout << "\nDay: " << Date.Day << endl;
    cout << "Month: " << Date.Month << endl;
    cout << "Year: " << Date.Year << endl;

    cout << "\nYour entered date: [" << DateToString(Date) << "]." << endl;

    return 0;
}