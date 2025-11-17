#include <iostream>
using namespace std;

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

short NumberOfDaysInMonth(short Year, short Month);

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

short CountDaysFromStartOfYear(short Day, short Month, short Year)
{
    short TotalDays = 0;

    for (int i = 1; i < Month; i++)
    {
        TotalDays += NumberOfDaysInMonth(Year, i);
    }

    return TotalDays + Day;
}

struct stDate
{
    short Year;
    short Month;
    short Day;
};

stDate GetDateFromNumberOfDays(short TotalDays, short Year)
{
    stDate Date;
    Date.Year = Year;
    Date.Month = 1;
    short RemainingDays = TotalDays;
    short DaysInCurrentMonth = 0;
    
    while (true)
    {
        DaysInCurrentMonth = NumberOfDaysInMonth(Year, Date.Month);
        
        if (RemainingDays > DaysInCurrentMonth)
        {
            RemainingDays -= DaysInCurrentMonth;
            Date.Month++;

            if (Date.Month > 12)
            {
                Date.Year++;
                Date.Month = 1;
            }
        }
        else
        {
            Date.Day = RemainingDays;
            break;
        }
    }

    return Date;
}

int main()
{
    short Year = ReadYear();
    short Month = ReadMonth();
    short Day = ReadDay(Year, Month);
    short TotalDays = CountDaysFromStartOfYear(Day, Month, Year);
    stDate Date = GetDateFromNumberOfDays(TotalDays, Year);

    cout << "\nThere are " << TotalDays << " Days from the beginning of year " << Year
        << " until the date you entered." << endl;

    cout << "\nDate for [" << TotalDays << "] is: " <<
        Date.Day << "/" << Date.Month << "/" << Date.Year << endl;

    return 0;
}