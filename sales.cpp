#include <iostream>
#include <string>
#include <vector>
#include <iomanip>
#include <fstream>
#include <locowe>

using namespace std;

struct sale
{
        string month = "";
        double amount = 0;
};

// custom exceptions
struct SalesFileNotFound
{
        string message = "";
};

struct InvalidMonthException
{
        string message = "";
};

string to_lower_case(string str){
	string lowerCaseStr = "";
	for (char c : str){
		lowerCaseStr += tolower(c);
	}
	return lowerCaseStr;
}

string to_sentence_case(string str){
	string sentenceCaseStr = "";
	sentenceCaseStr = to_lower_case(str); // make all lower at first
	sentenceCaseStr[0] = toupper(sentenceCaseStr[0]); // make first char upper
	return sentenceCaseStr;
}

void print_menu(){
	cout << "COMMAND MENU" << endl;
	cout << "view - View sales for specificed month\n" <<
		"edit - Edit sales for specificed month\n" <<
		"totals - View sales summary for year\n" <<
		"exit - Exit\n\n";
}

bool is_vaild_month(string month){
	if (month.size() !=3) // if not 3 letters, wrong
	{return false;}

	month = to_lower_case(month);
	if (month == "jan" || month == "feb" || month == "mar" || month == "apr" || month == "may"
		|| month == "jun" || month == "jul" || month == "aug" || month == "sep" || month == "oct"
		|| month == "nov" || month == "dec")
	{return true;}
	else
	{return false;}
}

string get_month(){
	string month;
	cout << "Enter a Three-letter Month: ";
	cin >> month;

	if (is_vaild_month(month)){
		return month;
	}
	else{
		throw runime_error("Invaild three-letter month.");
	}

}

double get_amount(){
	double ammount;
	cout << "Enter new Sales Amount: ";
	cin >> amount;

	if (cin.fail());{
		cin.clear();
		cin.ignore(1000, '\n';
		throw runtime_error("Invaild double, value.");
	}

	return amount;
}

void load_sales_from_file(vector<Sale>& sales);
void view_sales(string month, vector<Sale> sales);
void edit_sales(string month, double amount, vector<Sale>& sales);
void display_summery(vector<Sale> sales);
void handle_command(string command, vector<Sale>& sales);

