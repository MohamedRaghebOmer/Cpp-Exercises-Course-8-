#include <iostream>
using namespace std;

int ReadNumber()
{
    int Number = 0;

    cout << "Please enter a number: ";
    cin >> Number;

    return Number;
}

string NumberToText(int Number)
{
    if (Number == 0)
    {
        return "";
    }
    else if (Number >= 1 && Number <= 19)
    {
        string arr[] =
        {
            "", "One", "Two", "Three", "Four", "Five", "Six", "Seven", "Eight", "Nine",
                "Ten", "Eleven", "Twelve", "Thirteen", "Fourteen", "Fifteen", "Sixteen",
                "Seventeen", "Eighteen", "Nineteen"
        };

        return arr[Number] + " ";
    }
    else if (Number >= 20 && Number <= 99)
    {
        string arr[] =
        { "", "", "Twenty", "Thirty", "Forty", "Fifty",
            "Sixty", "Seventy", "Eighty", "Ninety"
        };

        return arr[Number / 10] + " " + NumberToText(Number % 10);
    }
    else if (Number >= 100 && Number <= 199)
    {
        return "One Hundred " + NumberToText(Number % 100);
    }
    else if (Number >= 200 && Number <= 999)
    {
        return NumberToText(Number / 100) + "Hundred " + NumberToText(Number % 100);
    }
    else if (Number >= 1000 && Number <= 1999)
    {
        return "One Thousand " + NumberToText(Number % 1000);
    }
    else if (Number >= 2000 && Number <= 999999)
    {
        return NumberToText(Number / 1000) + "Thousand " + NumberToText(Number % 1000);
    }
    else if (Number >= 1000000 && Number <= 1999999)
    {
        return "One Million " + NumberToText(Number % 1000000);
    }
    else if (Number >= 2000000 && Number <= 999999999)
    {
        return NumberToText(Number / 1000000) + "Million " + NumberToText(Number % 1000000);
    }
    else if (Number >= 1000000000 && Number <= 1999999999)
    {
        return "One Billion " + NumberToText(Number % 1000000000);
    }
    else
    {
        return NumberToText(Number / 1000000000) + "Billion " + NumberToText(Number % 1000000000);
    }
}

int main()
{
    int Number = ReadNumber();
    string Text = NumberToText(Number);

    cout << Text << endl;

    return 0;
}