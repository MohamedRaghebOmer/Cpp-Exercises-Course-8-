#include <iostream>
using namespace std;

short ReadYear()
{
    short Year = 0;

    cout << "Please enter a year: ";
    cin >> Year;

    return Year;
}

short ReadMonth()
{
    short Month = 0;

    cout << "Please enter a month: ";
    cin >> Month;

    return Month;
}

short ReadDay()
{
    short Day = 0;

    cout << "Please enter a day: ";
    cin >> Day;

    return Day;
}

void PrintDate(short Day, short Month, short Year)
{
    cout << "Data     : " << Day << "/" << Month << "/" << Year << endl;
}

short DayOfWeekOrder(short Day, short Month, short Year)
{
    short a = (14 - Month) / 12;
    short y = Year - a;
    short m = Month + 12 * a - 2;

    // Sunday = 0, Monday = 1, Tuesday = 2, etc.....
    return (Day + y + (y / 4) - (y / 100) + (y / 400) + ((31 * m) / 12)) % 7;
}

string DayName(short DayOrder)
{
    string Name[7] = {"Sun", "Mon", "Tue", "Wed", "Thu", "Fri", "Sat"};
    return Name[DayOrder];
}

int main()
{
    short Year = ReadYear();
    short Month = ReadMonth();
    short Day = ReadDay();
    short DayOrder = DayOfWeekOrder(Day, Month, Year);
    string Name = DayName(DayOrder);

    cout << endl;

    PrintDate(Day, Month, Year);
    cout << "Day Order: " << DayOrder << endl;
    cout << "Day Name : " << Name << endl;

    return 0;
}