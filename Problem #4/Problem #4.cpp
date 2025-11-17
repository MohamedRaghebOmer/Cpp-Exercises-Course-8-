#include <iostream>
using namespace std;

short ReadYear()
{
    short Year = 0;

    cout << "Please enter a year to check: ";
    cin >> Year;

    return Year;
}

bool isLeapYear(short Year)
{
    return (Year % 400 == 0) || (Year % 4 == 0 && Year % 100 != 0);
}

short NumberOfDaysInYear(short Year)
{
    return isLeapYear(Year) ?  366 :  365;
}

short NumberOfHoursInYear(short Year)
{
    return NumberOfDaysInYear(Year) * 24;
}

int NumberOfMinutesInYear(short Year)
{
    return NumberOfHoursInYear(Year) * 60;
}

int NumberOfSecondsInYear(short Year)
{
    return NumberOfMinutesInYear(Year) * 60;
}

void PrintResult(short Year)
{
    cout << "\nNumber of days    in year [" << Year << "] is: " << NumberOfDaysInYear(Year) << endl;
    cout << "Number of Hours   in year [" << Year << "] is: " << NumberOfHoursInYear(Year) << endl;
    cout << "Number of Minutes in year [" << Year << "] is: " << NumberOfMinutesInYear(Year) << endl;
    cout << "Number of Seconds in year [" << Year << "] is: " << NumberOfSecondsInYear(Year) << endl;
}

int main()
{
    short Year = ReadYear();
    PrintResult(Year);

    return 0;
}