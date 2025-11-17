#include <iostream>
using namespace std;

struct stDate
{
	short Year;
	short Month;
	short Day;
};

short NumberOfDaysInMonth(short Year, short Month);

stDate ReadFullDate()
{
	stDate Date;

	do
	{
		cout << "Please enter a year: ";
		cin >> Date.Year;
	} while (Date.Year < 1);

	do
	{
		cout << "Please enter a month: ";
		cin >> Date.Month;
	} while (Date.Month < 1 || Date.Month > 12);

	do
	{
		cout << "Please enter a day: ";
		cin >> Date.Day;
	} while (Date.Day < 1 || Date.Day > NumberOfDaysInMonth(Date.Year, Date.Month));

	return Date;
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

short DayOfWeekOrder(stDate Date)
{
	short a = (14 - Date.Month) / 12;
	short y = Date.Year - a;
	short m = Date.Month + 12 * a - 2;

	// Sunday = 0, Monday = 1, Tuesday = 2, etc.....
	return (Date.Day + y + (y / 4) - (y / 100) + (y / 400) + ((31 * m) / 12)) % 7;
}

string DayName(short DayOrder)
{
	string Name[7] = { "Sun", "Mon", "Tue", "Wed", "Thu", "Fri", "Sat" };
	return Name[DayOrder];
}

bool IsDate1BeforeDate2(stDate DateFrom, stDate DateTo)
{
	return (DateFrom.Year < DateTo.Year) ? true : ((DateFrom.Year == DateTo.Year) ? (DateFrom.Month < DateTo.Month ? true : (DateFrom.Month == DateTo.Month ? DateFrom.Day < DateTo.Day : false)) : false);
}

bool IsLastDayInMonth(stDate Date)
{
	return Date.Day == NumberOfDaysInMonth(Date.Year, Date.Month);
}

bool IsLastMonthInYear(short Month)
{
	return Month == 12;
}

stDate IncreaseDateByOneDay(stDate Date)
{
	if (IsLastDayInMonth(Date) && IsLastMonthInYear(Date.Month)) // Last day in month & year
	{
		Date.Day = 1;
		Date.Month = 1;
		Date.Year++;
	}
	else if (IsLastDayInMonth(Date)) // Last day in month
	{
		Date.Day = 1;
		Date.Month++;
	}
	else // Normal day. not last day in month
	{
		Date.Day++;
	}

	return Date;
}

bool IsWeekend(stDate Date)
{
	short DayOrder = DayOfWeekOrder(Date);
	return DayOrder == 5 || DayOrder == 6;
}

bool IsBusinessDay(stDate Date)
{
	return !IsWeekend(Date);
}

int CalculateVacationDays(stDate DateFrom, stDate DateTo)
{
	int DaysCounter = 0;

	while (IsDate1BeforeDate2(DateFrom, DateTo))
	{
		if (IsBusinessDay(DateFrom))
			DaysCounter++;

		DateFrom = IncreaseDateByOneDay(DateFrom);
	}

	return DaysCounter;
}

int main()
{
	cout << "Vacation begining:" << endl;
	stDate DateFrom = ReadFullDate();

	cout << "\nVacation end:" << endl;
	stDate DateTo = ReadFullDate();

	cout << "\nVacation From: " << DayName(DayOfWeekOrder(DateFrom)) <<
		"day, " << DateFrom.Day << "/"
		<< DateFrom.Month << "/"<< DateFrom.Year << "." << endl;

	cout << "Vacation To: " << DayName(DayOfWeekOrder(DateTo)) <<
		"day, " << DateTo.Day << "/"
		<< DateTo.Month << "/" << DateTo.Year << "." << endl;

	int VacationPeriod = CalculateVacationDays(DateFrom, DateTo);

	cout << "\nActual Vacation period is: " << VacationPeriod << " day(s)." << endl;

    return 0;
}