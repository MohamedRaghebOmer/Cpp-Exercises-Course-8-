#include <iostream>
using namespace std;

struct stDate
{
    short Year;
    short Month;
    short Day;
};

struct stPeriod
{
	stDate StartDate;
	stDate EndDate;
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

bool IsDate1BeforeDate2(stDate Date1, stDate Date2)
{
	return (Date1.Year < Date2.Year) ? true : ((Date1.Year == Date2.Year) ? (Date1.Month < Date2.Month ? true : (Date1.Month == Date2.Month ? Date1.Day < Date2.Day : false)) : false);
}

bool IsDate1EqualsDate2(stDate Date1, stDate Date2)
{
	return (Date1.Year == Date2.Year) && (Date1.Month == Date2.Month) && (Date1.Day == Date2.Day);
}

bool IsDate1AfterDate2(stDate Date1, stDate Date2)
{
	return (!IsDate1BeforeDate2(Date1, Date2)) && (!IsDate1EqualsDate2(Date1, Date2));
}

bool IsOverLapPeriods(stPeriod Period1, stPeriod Period2)
{

	if (IsDate1BeforeDate2(Period2.StartDate,Period1.StartDate))
	{
		if (IsDate1BeforeDate2(Period2.EndDate, Period1.StartDate))
		{
			return false;
		}
		else if (IsDate1EqualsDate2(Period2.EndDate, Period1.StartDate))
		{
			return false;
		}
		else
		{
			return true;
		}
	}
	else if (IsDate1EqualsDate2(Period2.StartDate, Period1.StartDate))
	{
		if (IsDate1EqualsDate2(Period2.EndDate, Period1.StartDate))
		{
			return false;
		}
		else
		{
			return true;
		}
	}
	else
	{
		if (IsDate1BeforeDate2(Period2.StartDate, Period1.EndDate))
		{
			return true;
		}
		else
		{
			return false;
		}
	}

	return false;
}

int main()
{
	cout << "====================[Peroid 1]====================" << endl;
	stPeriod Period1;

	cout << "Start date:" << endl;
	Period1.StartDate = ReadFullDate(); // Read Period1 start date

	cout << "\nEnd date:" << endl;
	Period1.EndDate = ReadFullDate(); //  Read Period1 end date

	// Check if Period1 begining before it's ending.
	while (!IsDate1BeforeDate2(Period1.StartDate, Period1.EndDate))
	{
		cout << "\nInvaild Period, You have to make begining before ending." << endl;
		cout << "Please try again:" << endl;

		cout << "\nStart date:" << endl;
		Period1.StartDate = ReadFullDate();

		cout << "\nEnd date:" << endl;
		Period1.EndDate = ReadFullDate();
	}


	cout << "\n\n====================[Peroid 2]====================" << endl;
	stPeriod Period2;

	cout << "Start date:" << endl;
	Period2.StartDate = ReadFullDate(); // Read Period2 start date

	cout << "\nEnd date:" << endl;
	Period2.EndDate = ReadFullDate(); //  Read Period2 end date

	// Check if Period2 begining before it's ending.
	while (!IsDate1BeforeDate2(Period2.StartDate, Period2.EndDate))
	{
		cout << "\nInvaild Period, You have to make begining before ending." << endl;
		cout << "Please try again:" << endl;

		cout << "\nStart date:" << endl;
		Period2.StartDate = ReadFullDate();

		cout << "\nEnd date:" << endl;
		Period2.EndDate = ReadFullDate();
	}


	if (IsOverLapPeriods(Period1, Period2))
	{
		cout << "\nYes, Periods are Overlaped! :-)" << endl;
	}
	else
	{
		cout << "\nNo, Periods are NOT Overlaped. :-(" << endl;
	}

    return 0;
}