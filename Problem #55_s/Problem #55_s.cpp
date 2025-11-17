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

short ReadVacationPerid()
{
	short VacationPeriod = 0;

	do
	{
		cout << "Please enter vacation period: ";
		cin >> VacationPeriod;
	} while (VacationPeriod < 1);

	return VacationPeriod;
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

string DayName(stDate Date)
{
	short DayOrder = DayOfWeekOrder(Date);
	string Name[7] = { "Sun", "Mon", "Tue", "Wed", "Thu", "Fri", "Sat" };

	return Name[DayOrder];
}

bool IsDate1BeforeDate2(stDate Date1, stDate Date2)
{
	return (Date1.Year < Date2.Year) ? true : ((Date1.Year == Date2.Year) ? (Date1.Month < Date2.Month ? true : (Date1.Month == Date2.Month ? Date1.Day < Date2.Day : false)) : false);
}

bool IsLastDayInMonth(stDate Date)
{
	return Date.Day == NumberOfDaysInMonth(Date.Year, Date.Month);
}

bool IsLastMonthInYear(short Month)
{
	return Month == 12;
}

stDate IncreaseDateByOneDay(stDate& Date)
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

stDate CalculateReturnFromVacation(stDate DateFrom, short VacationPeriod)
{
	short WeekEndCounter = 0;

	// Count the weekend in the start of vacation and start from a business day
	while (IsWeekend(DateFrom))
	{
		DateFrom = IncreaseDateByOneDay(DateFrom);
	}


	 /*This loop counts through all vacation days plus any weekends encountered.
	 For each iteration:
	   - If the current date is a weekend, increment WeekEndCounter
	     (to extend the loop and compensate for lost business days).
	   - Move to the next day.
	 As a result, only business days are effectively counted toward the vacation.*/
	for (short i = 1; i <= VacationPeriod + WeekEndCounter; i++)
	{

		if (IsWeekend(DateFrom))
			WeekEndCounter++;

		DateFrom = IncreaseDateByOneDay(DateFrom);
	}

	while (IsWeekend(DateFrom))
	{
		DateFrom = IncreaseDateByOneDay(DateFrom);
	}

	return DateFrom;
}

int main()
{
	cout << "Vacation begining:" << endl;
	stDate DateFrom = ReadFullDate();

	cout << endl;

	short VacationPeriod = ReadVacationPerid();
	stDate ComebackDate = CalculateReturnFromVacation(DateFrom, VacationPeriod);

	cout << "\nReturn in date: " << DayName(ComebackDate) << "day, "
		<< ComebackDate.Day << "/" << ComebackDate.Month << "/" << ComebackDate.Year
		<< "." << endl;

	return 0;
}