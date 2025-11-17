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

string ReplaceWordInString(string S1, string StringToReplace, string sReplaceTo)
{
    short pos = S1.find(StringToReplace);

    while (pos != std::string::npos)
    {
        S1 = S1.replace(pos, StringToReplace.length(), sReplaceTo);
        pos = S1.find(StringToReplace); // find next
    }

    return S1;
}

string FormatDate(stDate Date, string DateFormat = "dd/mm/yyyy")
{
    string FormattedDateString = "";

    FormattedDateString = ReplaceWordInString
    (DateFormat, "dd", to_string(Date.Day));

    FormattedDateString = ReplaceWordInString
    (FormattedDateString, "mm", to_string(Date.Month));

    FormattedDateString = ReplaceWordInString
    (FormattedDateString, "yyyy", to_string(Date.Year));

    return  FormattedDateString;
}

int main()
{
    string DateString = ReadDateAsString("Please enter date dd/mm/yyyy: ");
    stDate Date = StringToDate(DateString);

    cout << endl;
    cout << FormatDate(Date) << endl;
    cout << endl;
    cout << FormatDate(Date, "yyyy/dd/mm") << endl;
    cout << endl;
    cout << FormatDate(Date, "mm/dd/yyyy") << endl;
    cout << endl;
    cout << FormatDate(Date, "mm-dd-yyyy") << endl;
    cout << endl;
    cout << FormatDate(Date, "dd-mm-yyyy") << endl;
    cout << endl;
    cout << FormatDate(Date, "Day: dd, Month: mm, Year: yyyy") << endl;

    return 0;
}