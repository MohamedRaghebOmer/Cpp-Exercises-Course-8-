#include <iostream>
using namespace std;

short ReadYear()
{
    short Year = 0;

    cout << "Please enter a year to check: ";
    cin >> Year;

    return Year;
}

short ReadMonth()
{
    short Month = 0;

    while (Month < 1 || Month > 12)
    {
        cout << "Please enter a month to check: ";
        cin >> Month;
    }

    return Month;
}

bool isLeapYear(short Year)
{
    return (Year % 400 == 0) || (Year % 4 == 0 && Year % 100 != 0);
}

short NumberOfDaysInMonth(short Year, short Month)
{
    short DaysInMonths[13] = { 0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
    
    if (isLeapYear(Year) && Month == 2)
        return DaysInMonths[Month] + 1;
    else
        return DaysInMonths[Month];
}

short NumberOfHoursInMonth(short Year, short Month)
{
    return NumberOfDaysInMonth(Year, Month) * 24;
}

int NumberOfMinutesInMonth(short Year, short Month)
{
    return NumberOfHoursInMonth(Year, Month) * 60;
}

int NumberOfSecondsInMonth(short Year, short Month)
{
    return NumberOfMinutesInMonth(Year, Month) * 60;
}

void PrintResult(short Year, short Month)
{
    cout << "\nNumber of days in   month [" << Month << "] is: "
        << NumberOfDaysInMonth(Year, Month) << endl;

    cout << "Number of hours in    month [" << Month << "] is: "
        << NumberOfHoursInMonth(Year, Month) << endl;

    cout << "Number of minutes in  month [" << Month << "] is: "
        << NumberOfMinutesInMonth(Year, Month) << endl;

    cout << "Number of seconds in   month [" << Month << "] is: "
        << NumberOfSecondsInMonth(Year, Month) << endl;
}

int main()
{
    short Year = ReadYear();
    short Month = ReadMonth();
    
    PrintResult(Year, Month);
	return 0;
}