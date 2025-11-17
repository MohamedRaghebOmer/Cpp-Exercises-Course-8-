#include <iostream>
using namespace std;

short NumberOfDaysInMonth(short Year, short Month);

short ReadYear()
{
    short Year = 0;

    do
    {
        cout << "Please enter a year: ";
        cin >> Year;
    } while (Year < 1);

    return Year;
}

short ReadMonth()
{
    short Month = 0;

    do
    {
        cout << "Please enter a month: ";
        cin >> Month;
    } while (Month < 1 || Month > 12);

    return Month;
}

short ReadDay(short Year, short Month)
{
    short Day = 0;

    do
    {
        cout << "Please enter a day: ";
        cin >> Day;
    } while (Day < 1 || Day > NumberOfDaysInMonth(Year, Month));

    return Day;
}

int ReadDaysToAdd()
{
    int DaysToAdd = 0;

    do
    {
        cout << "\nHow meny days do you want to add: ";
        cin >> DaysToAdd;
    } while (DaysToAdd < 0);

    return DaysToAdd;
}

bool isLeapYear(short Year)
{
    return (Year % 400 == 0) || (Year % 4 == 0 && Year % 100 != 0);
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

struct stDate
{
    short Year;
    short Month;
    short Day;
};

stDate AddDaysToDate(short Day, short Month, short Year, int DaysToAdd)
{
    stDate Date;
    short RemainingDays = DaysToAdd;
    Date.Year = Year;
    Date.Month = Month;
    Date.Day = Day;

    while (RemainingDays > 0)
    {
        RemainingDays--;
        Date.Day++;

        if (Date.Day > NumberOfDaysInMonth(Date.Year, Date.Month))
        {
            Date.Day = 1;
            Date.Month++;
        }

        if (Date.Month > 12)
        {
            Date.Month = 1;
            Date.Year++;
        }
    }

    return Date;
}

int main()
{
    short Year = ReadYear();
    short Month = ReadMonth();
    short Day = ReadDay(Year, Month);
    int DaysToAdd = ReadDaysToAdd();
    stDate DateAfterAdding = AddDaysToDate(Day, Month, Year, DaysToAdd);
    
    cout << "\nDate before adding is: " << Day << "/" << Month << "/" << Year << endl;
    cout << "Date after adding is: " << DateAfterAdding.Day << "/" << DateAfterAdding.Month << "/" << DateAfterAdding.Year << endl;

    return 0;
}