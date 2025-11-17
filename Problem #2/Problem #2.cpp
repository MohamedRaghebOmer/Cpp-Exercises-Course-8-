#include <iostream>
using namespace std;

short ReadYear()
{
    short Year = 0;

    cout << "Please enter a year: "; 
    cin >> Year;

    return Year;
}

bool isLeapYear(short Year)
{
    if (Year % 400 == 0)
    {
        return true;
    }
    else if (Year % 4 == 0 && Year % 100 != 0)
    {
        return true;
    }
    else
        return false;
}

int main()
{
    short Year = ReadYear();

    if (isLeapYear(Year))
        cout << "\nYes, Year [" << Year << "] is a leap year! :-)" << endl;
    else 
        cout << "\nNo, Year [" << Year << "] is NOT a leap year. :-(" << endl;

    return 0;
}