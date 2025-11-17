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
    return (Year % 400 == 0) || (Year % 4 == 0 && Year % 100 != 0);
}

string MonthShortName(short Month)
{
    string Months[13] =
    { "", "Jan", "Feb", "Mar", "Apr", "May", "Jun", "Jul", "Aug", "Sep", "Oct", "Nov", "Dec" };
    return Months[Month];
}

short NumberOfDaysInMonth(short Year, short Month)
{
    if (Month == 2)
    {
        return isLeapYear(Year) ? 29 : 28;
    }

    short Arr31DaysMonths[7] = { 1, 3, 5, 7, 8, 10, 12 };

    for (int i = 0; i < 7; i++)
    {
        if (Arr31DaysMonths[i] == Month)
            return 31;
    }

    return 30;
}

short DayOfWeekOrder(short Day, short Month, short Year)
{
    short a = (14 - Month) / 12;
    short y = Year - a;
    short m = Month + 12 * a - 2;

    // Sunday = 0, Monday = 1, Tuesday = 2, etc.....
    return (Day + y + (y / 4) - (y / 100) + (y / 400) + ((31 * m) / 12)) % 7;
}

void PrintMonthCalendar(short Month, short Year)
{
    int NumberOfDays = NumberOfDaysInMonth(Year, Month);
    int Current = DayOfWeekOrder(1, Month, Year);

    printf("\n----------------------%s----------------------\n\n", MonthShortName(Month).c_str());
    cout << "  Sun  Mon  Tue  Wed  Thu  Fri  Sat" << endl;

    int i;
    for (i = 0; i < Current; i++)
    {
        printf("     ");
    }

    for (int j = 1; j <= NumberOfDays; j++)
    {
        printf("%5.2d", j);

        if (++i == 7)
        {
            cout << endl;
            i = 0;
        }
    }

    cout << "\n----------------------------------------------" << endl;
}

void PrintYearCalendar(short Year)
{
    cout << "\n\n------------------------------------" << endl;
    cout << "\n\tCalendar - " << Year << endl;
    cout << "\n------------------------------------" << endl;

    for (int i = 1; i <= 12; i++)
    {
        PrintMonthCalendar(i,Year);
    }
}

int main()
{
    short Year = ReadYear();
    PrintYearCalendar(Year);

    return 0;
}