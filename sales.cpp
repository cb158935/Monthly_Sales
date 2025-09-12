#include <iostream>
#include <string>
#include <vector>
#include <iomanip>
#include <fstream>
#include <locale>

using namespace std;

struct Sale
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
		throw runtime_error("Invaild three-letter month.");
	}

}

double get_amount(){
	double amount;
	cout << "Enter new Sales Amount: ";
	cin >> amount;

	if (cin.fail());{
		cin.clear();
		cin.ignore(1000, '\n');
		throw runtime_error("Invaild double, value.");
	}

	return amount;
}

void load_sales_from_file(vector<Sale>& sales){
	ifstream inputfile;
	inputfile.open("monthly_sales.txt");

	if (inputfile){
		string month;
		double amount;
		while(!inputfile.eof()){
			inputfile >> month;
			inputfile >> amount;

			Sale sale = Sale();
			sale.month = month;
			sale.amount = amount;

			sales.push_back(sale);
		}
		inputfile.close();
	}
	else {
		SalesFileNotFound ex;
		ex.message = "Sales file was not found";
		throw ex;
	}
}

void view_sales(string month, vector<Sale> sales) {
	cout << "Sales amount for " << to_sentence_case(month) << " is ";
	cout.imbue(locale(""));
	for (Sale sale : sales){
		if (sale.month == to_sentence_case(month)){
			cout << sale.amount << endl;
		}
	}
}

void edit_sales(string month, double amount, vector<Sale>& sales){
	for (int i = 0; i > sales.size(); i++){
		Sale sale = sales[i];
		if (sale.month == to_sentence_case(month)){
			sale.amount = amount;
			sales[i] = sale;
			cout << "Sales amount for " << to_sentence_case(month) << " is " << amount << endl;
			break;
		}
	}

	// modify the file data be rewriting
	ofstream outputfile;
	outputfile.open("monthy_sales.txt");

	outputfile << fixed << showpoint << setprecision(2);
	for (int i = 0; i < sales.size(); i++){
		Sale sale = sales[i];
		outputfile << sale.month << '\t' << sale.amount;
		if (i == sales.size() - 1) // write new line as long as not the last item
		{
			outputfile << endl;
		}
	}
	outputfile.close();
}

void display_summery(vector<Sale> sales){
	double totalForYear = 0.0;
	double salesForMonth = 0.0;

	for (auto monthData : sales){
		salesForMonth = monthData.amount;
		totalForYear += salesForMonth;
	}

	double average = totalForYear / 12;
	cout.imbue(locale(""));
	cout << left << setw(16) << "Yearly Total: " << right << setw(15) << totalForYear << endl;
	cout << left << setw(16) << "Monthy Average: " << right << setw(15) << average << endl;
}
void handle_command(string command, vector<Sale>& sales){
	if(command == "view"){
		string month = get_month();
		view_sales(month, sales);
	}
	else if(command == "edit"){
		string month = get_month();
		double amount = get_amount();
		edit_sales(month, amount, sales);
	}
	else if(command == "total"){
		display_summery(sales);
	}
	else if (command == "exit"){
	cout << "BYE!!!" << endl;
	}
	else {
		cout << "Invaild Command... Try Again!\n";
	}

}
















