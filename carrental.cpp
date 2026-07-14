#include<iostream>
#include<fstream>
#include <iomanip>
#include <string>
#include <sstream>
#include <cstdlib> 
#include <vector>
#include <ctime> 
#include <cstdlib> 
#include <regex> 
#include <conio.h>
#include <algorithm>
#include <cctype>

using namespace std;

class temp{
	string username,password,email;
	string currentUser = "";
	fstream file;
	public:
		void userlogin();
		void userregistration();
		void usermenu();
		void adminmenu();
		void adminlogin();
		void forgotPassword();
		void usermodule();
		void adminmodule();
		void carmanagement();
		void addcar();
		void viewcar();
		void searchcar();
		void updatecar();
		void deletecar();
		void showAvailableCars();
		void rentCar();
		void bookingmanagement();
		void viewallBookings();
		void cancelBookings();
		void viewCarBookings();
//		void viewBookings();
		void cancelBooking();
		void adminusermanagement();
		void adminviewuser();
		void admindeleteuser();
		void adminupdateuser();
		void adminsearchuser();
		void mainMenu();	
}obj;

string getHiddenPassword()
{
    string pass = "";
    char ch;

    while (true) {
        ch = getch();

        if (ch == 13) 
			break;        
        else if (ch == 8) {         
            if (!pass.empty()) {
                cout << "\b \b";
                pass.pop_back();
            }
        } else {
            pass.push_back(ch);
            cout << "*";
        }
    }
    cout << endl;
    return pass;
}

string trim(string s)
{
    s.erase(s.begin(), find_if(s.begin(), s.end(),
        [](unsigned char ch) { return !isspace(ch); }));

    s.erase(find_if(s.rbegin(), s.rend(),
        [](unsigned char ch) { return !isspace(ch); }).base(), s.end());

    return s;
}

// Card number validation (16 digits)
bool isValidCard(const string &card)
{
    if (card.length() != 16) return false;
    for (char c : card)
        if (!isdigit(c)) return false;
    return true;
}

// UPI ID validation (simple)
bool isValidUPI(const string &upi)
{
    size_t atPos = upi.find('@');
    if (atPos == string::npos || atPos == 0 || atPos == upi.length() - 1)
        return false;
    return true;
}

// Payment method menu
int paymentMenu()
{
    int choice;
    cout << "\n========= PAYMENT OPTIONS =========\n";
    cout << "1. Cash\n";
    cout << "2. UPI\n";
    cout << "3. Debit / Credit Card\n";
    cout << "Choose Payment Method: ";
    cin >> choice;
    return choice;
}

// Parse DD-MM-YYYY using atoi
bool parseDate(const string &dateStr, tm &date)
{
    if (dateStr.length() != 10 || dateStr[2] != '-' || dateStr[5] != '-')
        return false;

    int day   = atoi(dateStr.substr(0, 2).c_str());
    int month = atoi(dateStr.substr(3, 2).c_str());
    int year  = atoi(dateStr.substr(6, 4).c_str());

    if (day < 1 || day > 31 || month < 1 || month > 12 || year < 1900)
        return false;

    date = {};
    date.tm_mday = day;
    date.tm_mon  = month - 1;
    date.tm_year = year - 1900;

    time_t t = mktime(&date);
    return (t != -1);
}

// Check booking date validity (today to +6 months)
bool isBookingDateValid(const string &bookingDate)
{
    tm bookDate;
    if (!parseDate(bookingDate, bookDate))
        return false;

    time_t now = time(0);
    tm today = *localtime(&now);

    today.tm_hour = today.tm_min = today.tm_sec = 0;
    time_t todayTime = mktime(&today);
    time_t bookTime  = mktime(&bookDate);

    if (bookTime < todayTime)
        return false;

    tm maxDate = today;
    maxDate.tm_mon += 6;
    time_t maxTime = mktime(&maxDate);

    return (bookTime <= maxTime);
}

// Mobile number validation
bool isValidMobile(const string &mobile)
{
    // Must be exactly 10 digits
    if (mobile.length() != 10)
        return false;

    // First digit must be 6–9 (Indian mobile rule)
    if (mobile[0] < '6' || mobile[0] > '9')
        return false;

    // All characters must be digits
    for (int i = 0; i < 10; i++)
    {
        if (!isdigit(mobile[i]))
            return false;
    }

    // Reject numbers with all same digits (e.g., 9999999999)
    bool allSame = true;
    for (int i = 1; i < 10; i++)
    {
        if (mobile[i] != mobile[0]) {
            allSame = false;
            break;
        }
    }
    if (allSame)
        return false;

    return true;  // ? Valid mobile number
}

//admin menu
void temp :: adminmenu(){
	int choice;
	do{
		cout << "\n\t\t\t\t\t+*************************************************+";
	    cout << "\n\t\t\t\t\t|                  ADMIN MENU                	   |";
	    cout << "\n\t\t\t\t\t|**************************************************";
	    cout << "\n\t\t\t\t\t|  1. Login                                       |";
	    cout << "\n\t\t\t\t\t|  2. Forgot Password                             |";
	    cout << "\n\t\t\t\t\t|  3. Logout                                      |";
	    cout << "\n\t\t\t\t\t+*************************************************+";
		cout << "\n\t\t\t\t\tMake Your Selection [1-3]: : ";
		cin >> choice;
		
		switch(choice){
			case 1:
				obj.adminlogin();
				break;
				
			case 2:
				obj.forgotPassword();
				break;
				
			case 3:
				cout << "\n\t\t\t\t\tLogout complete - Come back anytime";
				obj.mainMenu();
				break;
				
			default:
				cout << "Invalid choice";	
		}
	}while(choice != 4);
}

//Admin login

void temp::adminlogin() {
    string searchName, pass;

    cout << "\n\t\t\t\t\t+************************************************+";
    cout << "\n\t\t\t\t\t|                 LOGIN HERE!                    |";
    cout << "\n\t\t\t\t\t+************************************************+";

    cout << "\n\t\t\t\t\tEnter Your Username : ";
    cin >> searchName;

    // **************** PASSWORD MASKING ****************
    cout << "\n\t\t\t\t\tEnter Your Password : ";
    pass = getHiddenPassword();
    
    file.open("adminloginData.txt", ios::in);

    bool found = false;

    // Read file line-by-line (correct way)
    while (getline(file, username, ',') &&
           getline(file, email, ',') &&
           getline(file, password, '\n'))
    {
        if (username == searchName && password == pass) {
		    this->currentUser = searchName;   // ? SAVE LOGGED-IN USER
		    cout << "\n\n\t\t\t\t\tAccess Granted..Welcome!!...\n";
		    found = true;
		    adminmodule();
		    break;
		}
    }

    file.close();

    if (!found) {
        cout << "\n\n\t\t\t\t\tAuthentication Failed...Please check your credentials!\n";
    }
}

//User Register
void temp::userregistration() {
	string pass;
	
    cout << "\n\t\t\t\t\t+*************************************************+";
    cout << "\n\t\t\t\t\t|                 REGISTER HERE!                  |";
    cout << "\n\t\t\t\t\t+*************************************************+";

    cout << "\n\t\t\t\t\tEnter your username : ";
    cin >> username;

    cout << "\t\t\t\t\tEnter your email address : ";
    cin >> email;

    cout << "\t\t\t\t\tEnter your password : ";
//    cin >> password;

    pass = getHiddenPassword();
    
    file.open("userloginData.txt", ios::out | ios::app);
    file << username << "," << email << "," << pass << "\n";
    file.close();

    cout << "\n\n\t\t\t\t\tWelcome! Your registration was successful. Let’s get started!!";
}

//User login
void temp::userlogin() {
    string currentUser,searchName, pass;
    currentUser = searchName;


    cout << "\n\t\t\t\t\t+*************************************************+";
    cout << "\n\t\t\t\t\t|                 LOGIN HERE!                     |";
    cout << "\n\t\t\t\t\t+*************************************************+";

    cout << "\n\t\t\t\t\tEnter Your Username : ";
    cin >> searchName;

    cout << "\n\t\t\t\t\tEnter Your Password : ";

    // ********** PASSWORD MASKING **********
    pass = getHiddenPassword();
    
    file.open("userloginData.txt", ios::in);

    bool found = false;

    // Read each record line-by-line
    while (getline(file, username, ',') &&
           getline(file, email, ',') &&
           getline(file, password, '\n'))
    {
        if (username == searchName && password == pass) {
		    this->currentUser = searchName;   //  SAVE LOGGED-IN USER
		    cout << "\n\n\t\t\t\t\tAccess Granted..Welcome!!...\n";
		    found = true;
		    usermodule();
		    break;
		}
    }

    file.close();

    if (!found) {
        cout << "\n\n\t\t\t\t\tAuthentication Failed...Check your credentials!!!\n";
    }
}


//forgot Password
void temp :: forgotPassword() {
    cout << "\n\t\t\t\t\t+************************************************+";
    cout << "\n\t\t\t\t\t|                 FORGOT PASSWORD!               |";
    cout << "\n\t\t\t\t\t+************************************************+";
    cout << "\n\t\t\t\t\tEnter your registered Username or Email: ";
    string search;
    cin >> search;

    ifstream file("userloginData.txt");
    ofstream tempFile("temp.txt");  // temporary file to store updated data

    if (!file) {
        cout << "\t\t\t\t\tError: User data file not found!\n";
        return;
    }

    bool found = false;
    string line;

    while (getline(file, line)) {
        stringstream ss(line);
        string fileUsername, fileEmail, filePassword;

        getline(ss, fileUsername, ',');
        getline(ss, fileEmail, ',');
        getline(ss, filePassword, ',');

        if (fileUsername == search || fileEmail == search) {
            found = true;
            cout << "\n\t\t\t\t\tAccount found!";
            cout << "\n\t\t\t\t\tEnter new password:";
            string newPassword;
            cin >> newPassword;

            // Write updated password
            tempFile << fileUsername << "," << fileEmail << "," << newPassword << "\n";
            cout << "\n\t\t\t\t\tPassword changed successfully!\n";
        } else {
            // Write the original data if not matched
            tempFile << line << "\n";
        }
    }

    file.close();
    tempFile.close();

    // Replace old file with updated file
    remove("userloginData.txt");
    rename("temp.txt", "userloginData.txt");

    if (!found)
        cout << "\t\t\t\t\tNo account found with that Username/Email.\n";
}

//user menu
void temp :: usermenu(){
	int choice;
	do{
		cout << "\n\t\t\t\t\t+*************************************************+";
	    cout << "\n\t\t\t\t\t|                  USER MENU                	  |";
	    cout << "\n\t\t\t\t\t|**************************************************";
	    cout << "\n\t\t\t\t\t|  1. Login                                       |";
	    cout << "\n\t\t\t\t\t|  2. Registration                                |";
	    cout << "\n\t\t\t\t\t|  3. Forgot Password                             |";
	    cout << "\n\t\t\t\t\t|  4. Back to Main Menu                           |";
	    cout << "\n\t\t\t\t\t+*************************************************+";
		cout << "\n\t\t\t\t\tMake Your Selection [1-4]: : ";
		cin >> choice;
		
		switch(choice){
			case 1:
				obj.userlogin();
				break;
				
			case 2:
				obj.userregistration();
				break;
				
			case 3:
				obj.forgotPassword();
				break;
				
			case 4:
				cout << "\n\t\t\t\t\tLogout complete - Come back anytime";
				break;
				
			default:
				cout << "Invalid choice";	
		}
	}while(choice !=4);
}

//admin module
void temp :: adminmodule(){
	int choice;
	do{
		cout << "\n\t\t\t\t\t+****************************************************+";
	    cout << "\n\t\t\t\t\t|                  ADMIN  MODULE                     |";
	    cout << "\n\t\t\t\t\t|****************************************************|";
	    cout << "\n\t\t\t\t\t|  1. Car management                                 |";
	    cout << "\n\t\t\t\t\t|  2. Booking management                             |";
	    cout << "\n\t\t\t\t\t|  3. User management                                |";
	    cout << "\n\t\t\t\t\t|  4. View All Bookings                              |";
	    cout << "\n\t\t\t\t\t|  5. Logout                                         |";
	    cout << "\n\t\t\t\t\t+****************************************************+";
	    cout << "\n\t\t\t\t\tWhat would you like to do? Enter option [1-5]: ";
	    cin >> choice;
        
        switch(choice){
        	case 1:
        		obj.carmanagement();
        		break;
        		
        	case 2:
        		obj.bookingmanagement();
        		break;
        	
        	case 3:
        		obj.adminusermanagement();
        		break;
        		
        	case 4:
        		obj.viewallBookings();
        		break;
        		
        	case 5:
        		obj.adminmenu();
        		break;
        		
        	default:
        		cout << "\n\t\t\t\t\tInvalid Choice. Try again!\n";
		}
	} while(choice != 5);
}

//Car Management
void temp :: carmanagement()
{
	int choice;
	do{
		cout << "\n\t\t\t\t\t+***************************************************+";
	    cout << "\n\t\t\t\t\t|              	CAR MANAGEMENT  	            |";
	    cout << "\n\t\t\t\t\t|***************************************************|";
	    cout << "\n\t\t\t\t\t|  1. Add Car                                       |";
	    cout << "\n\t\t\t\t\t|  2. View Car                                      |";
	    cout << "\n\t\t\t\t\t|  3. Search Car by Id/Model                        |";
	    cout << "\n\t\t\t\t\t|  4. Update Car                                    |";
	    cout << "\n\t\t\t\t\t|  5. Delete Car                                    |";
	    cout << "\n\t\t\t\t\t|  6. Back to Admin Menu                            |";
	    cout << "\n\t\t\t\t\t+***************************************************+";
	    cout << "\n\t\t\t\t\tSelect your operation : ";
	    cin >> choice;
        
        switch(choice){
        	case 1:
        		cout << "\n\t\t\t\t\tAdding cars....\n";
        		obj.addcar();
        		break;
        	
        	case 2:
        		cout << "\n\t\t\t\t\tView cars....\n";
        		obj.viewcar();
        		break;
			
			case 3:
        		cout << "\n\t\t\t\t\tSearch cars....\n";
        		obj.searchcar();
        		break;
        		
        	case 4:
        		cout << "\n\t\t\t\t\tUpdated cars....\n";
        		obj.updatecar();
        		break;
        		
        	case 5:
        		cout << "\n\t\t\t\t\tDelete car....\n";
        		obj.deletecar();
        		break;
        		
        	case 6:
        		obj.adminmodule();
        		break;
        		
        	default:
        		cout << "\n\t\t\t\t\tInvalid Choice. Try again!\n";
		}
	}while(choice!=6);
	
}
// Add Car
void temp::addcar() {
    string carID, carName, brand, type, fuelType, seats, availability, pricePerDay;

    cout << "\n\t\t\t\t\t========== Add New Car ==========\n";
    cout << "\t\t\t\t\tEnter Car ID        : ";
    cin >> carID;
    cout << "\t\t\t\t\tEnter Car Name      : ";
    cin >> carName;
    cout << "\t\t\t\t\tEnter Brand         : ";
    cin >> brand;
    cout << "\t\t\t\t\tEnter Type (SUV/Sedan/Hatchback) : ";
    cin >> type;
    cout << "\t\t\t\t\tEnter Fuel Type (Petrol/Diesel)  : ";
    cin >> fuelType;
    cout << "\t\t\t\t\tEnter No. of Seats (4/5/6): ";
    cin >> seats;
    cout << "\t\t\t\t\tEnter Availability (Available/Rented): ";
    cin >> availability;
    cout << "\t\t\t\t\tEnter Price/Day    : ";
    cin >> pricePerDay;

    ofstream fout("cars.txt", ios::app);
    if (!fout) {
        cout << "\n\t\t\t\t\tError: Unable to open cars.txt file!\n";
        return;
    }

    fout << carID << "," << carName << "," << brand << "," << type << ","
         << fuelType << "," << seats << "," << availability << "," << pricePerDay << "\n";
    fout.close();

    cout << "\n\t\t\t\t\t? Car added successfully!\n";

    // Display in well-aligned table
    cout << "\n\t+--------+----------------+----------------+------------+------------+-------+---------------+-------------+\n";
    cout << "\t| CarID  | Car Name       | Brand          | Type       | Fuel Type  | Seats | Availability  | Price/Day   |\n";
    cout << "\t+--------+----------------+----------------+------------+------------+-------+---------------+-------------+\n";
    cout << "\t| " << left << setw(6) << carID
         << " | " << setw(14) << carName
         << " | " << setw(14) << brand
         << " | " << setw(10) << type
         << " | " << setw(10) << fuelType
         << " | " << setw(5) << seats
         << " | " << setw(13) << availability
         << " | " << setw(11) << pricePerDay
         << " |\n";
    cout << "\t+--------+----------------+----------------+------------+------------+-------+---------------+-------------+\n";
}


//View Add
void temp::viewcar() {
    ifstream file("cars.txt");
    if (!file) {
        cout << "\n\t\t\t\t\tError: Unable to open cars.txt file!\n";
        return;
    }

    string line;

     // Table Header
    cout << "\n\t+--------+----------------------+-----------------+-----------+----------+-------+-------------+-------------+\n";
    cout << "\t| CarID  | Car Name             | Brand           | Type      | FuelType | Seats | Availability| Price/Day   |\n";
    cout << "\t+--------+----------------------+-----------------+-----------+----------+-------+-------------+-------------+\n";

    while (getline(file, line)) {
        stringstream ss(line);
        string carID, carName, brand, type, fuelType, seats, availability, pricePerDay;

        getline(ss, carID, ',');
        getline(ss, carName, ',');
        getline(ss, brand, ',');
        getline(ss, type, ',');
        getline(ss, fuelType, ',');
        getline(ss, seats, ',');
        getline(ss, availability, ',');
        getline(ss, pricePerDay, '\n');

        cout << "\t| " << left << setw(6) << carID
             << " | " << setw(20) << carName
             << " | " << setw(15) << brand
             << " | " << setw(9) << type
             << " | " << setw(8) << fuelType
             << " | " << setw(5) << seats
             << " | " << setw(11) << availability
             << " | " << setw(11) << pricePerDay
             << " |\n";

        cout << "\t+--------+----------------------+-----------------+-----------+----------+-------+-------------+-------------+\n";
    }
    file.close();
}

//search car
void temp::searchcar() {
    ifstream file("cars.txt");
    if (!file) {
        cout << "\n\t\t\t\t\tError: Unable to open cars.txt file!\n";
        return;
    }

    string keyword;
    cout << "\n\t\t\t\t\tEnter Car ID or Car Name to search: ";
    cin >> keyword;

    string line;
    bool found = false;

    // Print table header
    cout << "\n\t+--------+----------------------+-----------------+-----------+----------+-------+-------------+-------------+\n";
    cout << "\t| CarID  | Car Name             | Brand           | Type      | FuelType | Seats | Availability| Price/Day   |\n";
    cout << "\t+--------+----------------------+-----------------+-----------+----------+-------+-------------+-------------+\n";

    while (getline(file, line)) {
        stringstream ss(line);
        string carID, carName, brand, type, fuelType, seats, availability, pricePerDay;

        getline(ss, carID, ',');
        getline(ss, carName, ',');
        getline(ss, brand, ',');
        getline(ss, type, ',');
        getline(ss, fuelType, ',');
        getline(ss, seats, ',');
        getline(ss, availability, ',');
        getline(ss, pricePerDay, '\n');

        // Match CarID or CarName (case-sensitive for now)
        if (carID == keyword || carName == keyword) {
        	cout << "\t| " << left << setw(6) << carID
             << " | " << setw(20) << carName
             << " | " << setw(15) << brand
             << " | " << setw(9) << type
             << " | " << setw(8) << fuelType
             << " | " << setw(5) << seats
             << " | " << setw(11) << availability
             << " | " << setw(11) << pricePerDay
             << " |\n";
			found = true;
		}
	}
	
    cout << "\t+--------+----------------------+-----------------+-----------+----------+-------+-------------+-------------+\n";		
    
	if (!found) {
        cout << "\n\t\t\t\t\tNo car found with ID/Name: " << keyword << "\n";
    }

    file.close();
}

//Update car
void temp::updatecar() {
    string carID;
    cout << "\n\t\t\t\t\tEnter CarID to update: ";
    cin >> carID;

    ifstream fin("cars.txt");
    if (!fin) {
        cout << "\n\t\t\t\tError: Unable to open cars.txt file!\n";
        return;
    }

    vector<string> rows;
    string line;
    bool found = false;

    while (getline(fin, line)) {
        stringstream ss(line);
        string id, carName, brand, type, fuelType, seats, availability, price;
        getline(ss, id, ',');
        getline(ss, carName, ',');
        getline(ss, brand, ',');
        getline(ss, type, ',');
        getline(ss, fuelType, ',');
        getline(ss, seats, ',');
        getline(ss, availability, ',');
        getline(ss, price, '\n');

        if (id == carID) {
            found = true;
            cout << "\n\t\t\t\t\tCar Found! Enter new details \n";
            cout << "\t\t\t\t\tEnter New Car Name: ";
            cin >> carName;
            cout << "\t\t\t\t\tEnter New Brand: ";
            cin >> brand;
            cout << "\t\t\t\t\tEnter New Type: ";
            cin >> type;
            cout << "\t\t\t\t\tEnter New Fuel Type: ";
            cin >> fuelType;
            cout << "\t\t\t\t\tEnter New Seats: ";
            cin >> seats;
            cout << "\t\t\t\t\tEnter New Availability: ";
            cin >> availability;
            cout << "\t\t\t\t\tEnter New Price/Day: ";
            cin >> price;

            // Replace with updated row
            line = id + "," + carName + "," + brand + "," + type + "," + fuelType + "," + seats + "," + availability + "," + price;
        }

        rows.push_back(line);
    }
    fin.close();

    if (!found) {
        cout << "\n\t\t\t\t\tCarID not found!\n";
        return;
    }

    // Rewrite file with updated data
    ofstream fout("cars.txt", ios::out | ios::trunc);
    for (int i = 0; i < rows.size(); i++) {   // ? normal loop
        fout << rows[i] << "\n";
    }
    fout.close();

    cout << "\n\t\t\t\t\t Car updated successfully!\n";
    // Show table after update
cout << "\n\t+--------+------------------------+---------------+------------+------------+-------+-------------+------------+\n";
cout << "\t| CarID  | Car Name               | Brand         | Type       | Fuel Type  | Seats | Availability| Price/Day  |\n";
cout << "\t+--------+------------------------+---------------+------------+------------+-------+-------------+------------+\n";

for (int i = 0; i < rows.size(); i++) {
    stringstream ss(rows[i]);
    string id, carName, brand, type, fuelType, seats, availability, price;
    getline(ss, id, ',');
    getline(ss, carName, ',');
    getline(ss, brand, ',');
    getline(ss, type, ',');
    getline(ss, fuelType, ',');
    getline(ss, seats, ',');
    getline(ss, availability, ',');
    getline(ss, price, '\n');

    cout << "\t| " << left << setw(6)  << id
         << " | " << setw(22) << carName
         << " | " << setw(13) << brand
         << " | " << setw(10) << type
         << " | " << setw(10) << fuelType
         << " | " << setw(5)  << seats
         << " | " << setw(11) << availability
         << " | " << setw(10) << price
         << " |\n";
}
cout << "\t+--------+------------------------+---------------+------------+------------+-------+-------------+------------+\n";



}


// Delete Car
void temp::deletecar() {
    string carID;
    cout << "\n\t\t\t\t\tEnter CarID to delete: ";
    cin >> carID;

    ifstream fin("cars.txt");
    if (!fin) {
        cout << "\n\t\t\t\t\tError: Unable to open cars.txt file!\n";
        return;
    }

    vector<string> rows;
    string line;
    bool found = false;

    while (getline(fin, line)) {
        stringstream ss(line);
        string id, carName, brand, type, fuelType, seats, availability, price;
        getline(ss, id, ',');
        getline(ss, carName, ',');
        getline(ss, brand, ',');
        getline(ss, type, ',');
        getline(ss, fuelType, ',');
        getline(ss, seats, ',');
        getline(ss, availability, ',');
        getline(ss, price, '\n');

        if (id == carID) {
            found = true;
            cout << "\n\t\t\tCar Found and Deleted Successfully!\n";

            // Show deleted car details
            cout << "\n\tDeleted Car Details:\n";
            cout << "\t+--------+------------------------+---------------+------------+------------+-------+-------------+------------+\n";
            cout << "\t| CarID  | Car Name               | Brand         | Type       | Fuel Type  | Seats | Availability| Price/Day  |\n";
            cout << "\t+--------+------------------------+---------------+------------+------------+-------+-------------+------------+\n";
            cout << "\t| " << left << setw(6) << id
                 << " | " << setw(22) << carName
                 << " | " << setw(13) << brand
                 << " | " << setw(10) << type
                 << " | " << setw(10) << fuelType
                 << " | " << setw(5)  << seats
                 << " | " << setw(11) << availability
                 << " | " << setw(10) << price
                 << " |\n";
            cout << "\t+--------+------------------------+---------------+------------+------------+-------+-------------+------------+\n";

            continue; // skip writing this row (delete it)
        }
        rows.push_back(line);
    }
    fin.close();

    if (!found) {
        cout << "\n\t\t\tCarID not found!\n";
        return;
    }

    // Rewrite file without deleted car
    ofstream fout("cars.txt", ios::out | ios::trunc);
    for (int i = 0; i < rows.size(); i++) {
        fout << rows[i] << "\n";
    }
    fout.close();

    // Remaining cars
    cout << "\n\tRemaining Cars After Deletion:\n";
    cout << "\t+--------+------------------------+---------------+------------+------------+-------+-------------+------------+\n";
    cout << "\t| CarID  | Car Name               | Brand         | Type       | Fuel Type  | Seats | Availability| Price/Day  |\n";
    cout << "\t+--------+------------------------+---------------+------------+------------+-------+-------------+------------+\n";

    for (int i = 0; i < rows.size(); i++) {
        stringstream ss(rows[i]);
        string id, carName, brand, type, fuelType, seats, availability, price;
        getline(ss, id, ',');
        getline(ss, carName, ',');
        getline(ss, brand, ',');
        getline(ss, type, ',');
        getline(ss, fuelType, ',');
        getline(ss, seats, ',');
        getline(ss, availability, ',');
        getline(ss, price, '\n');

        cout << "\t| " << left << setw(6) << id
             << " | " << setw(22) << carName
             << " | " << setw(13) << brand
             << " | " << setw(10) << type
             << " | " << setw(10) << fuelType
             << " | " << setw(5)  << seats
             << " | " << setw(11) << availability
             << " | " << setw(10) << price
             << " |\n";
    }
    cout << "\t+--------+------------------------+---------------+------------+------------+-------+-------------+------------+\n";
}

void temp :: bookingmanagement()
{
	int choice;
	do{
		cout << "\n\t\t\t\t\t+---------------------------------------------------+";
	    cout << "\n\t\t\t\t\t|              	Booking MANAGEMENT  	            |";
	    cout << "\n\t\t\t\t\t|---------------------------------------------------|";
	    cout << "\n\t\t\t\t\t|  1. View All Booking                              |";
	    cout << "\n\t\t\t\t\t|  2. Cancel Booking                                |";
	    cout << "\n\t\t\t\t\t|  3. Back to Manager Menu                          |";
	    cout << "\n\t\t\t\t\t+---------------------------------------------------+";
	    cout << "\n\t\t\t\tSelect your operation : ";
	    cin >> choice;
        
        switch(choice){
        	case 1:
        		obj.viewallBookings();
        		break;
        	
        	case 2:
        		obj.cancelBooking();
        		break;
			
			case 3:
        		obj.adminmodule();
        		break;
        		
        	default:
        		cout << "\n\t\t\t\t\tInvalid Choice. Try again!\n";
		}
	}while(choice!=3);
	
}

//view booking
void temp::viewallBookings()
{
    ifstream file("bookings.txt");
    if (!file) {
        cout << "\nNo bookings found!\n";
        return;
    }

    string line;
    bool hasData = false;
    string user = trim(this->currentUser);   // logged-in user

    // ----------- Table Header -----------
    cout << "\t\t\t\t\t\n================================================= YOUR BOOKINGS =================================================\n";
    cout << left
         << setw(10) << "BookingID"
         << setw(15) << "Name"
         << setw(20) << "Address"
         << setw(12) << "Mobile"
         << setw(15) << "Car Model"
         << setw(15) << "Booking Date"   // increased width for spacing
         << setw(20) << "Return Date"    // increased width for spacing
         << setw(10) << "Status" << "\n";

    cout << string(114, '-') << "\n";

    // ----------- Table Rows -----------
    while (getline(file, line))
    {
        if (line.empty()) continue;

        stringstream ss(line);
        string bookingID, uname, address, mobile, carModel, bookingDate, returnDate, status;

        getline(ss, bookingID, ',');
        getline(ss, uname, ',');
        getline(ss, address, ',');
        getline(ss, mobile, ',');
        getline(ss, carModel, ',');
        getline(ss, bookingDate, ',');
        getline(ss, returnDate, ',');
        getline(ss, status, ',');

        bookingID   = trim(bookingID);
        uname       = trim(uname);
        address     = trim(address);
        mobile      = trim(mobile);
        carModel    = trim(carModel);
        bookingDate = trim(bookingDate);
        returnDate  = trim(returnDate);
        status      = trim(status);


        cout << left
             << setw(10) << bookingID
             << setw(15) << uname
             << setw(20) << address
             << setw(12) << mobile
             << setw(15) << carModel
             << setw(15) << bookingDate   // spacing
             << setw(20) << returnDate    // spacing
             << setw(10) << status << "\n";
    }

//    if (!hasData)
//        cout << "\nYou have no bookings.\n";

    cout << "\t\t\t\t\t\n=================================================================================================================\n";
    file.close();
}

void temp::cancelBookings() {
    string carModelInput, bookingDateInput;
    cout << "Enter Car Model to Cancel: ";
    cin.ignore();
    getline(cin, carModelInput);
    carModelInput = trim(carModelInput);

    ifstream inFile("bookings.txt");
    ofstream tempFile("temp.txt");

    if (!inFile) {
        cout << "No bookings found!\n";
        return;
    }

    string line;
    bool found = false;

    while (getline(inFile, line)) {
        if (line.empty()) continue;

        stringstream ss(line);
        string bookingID, uname, address, mobile, carModel, bookingDate, returnDate, status, paymentMode;

        getline(ss, bookingID, ',');
        getline(ss, uname, ',');
        getline(ss, address, ',');
        getline(ss, mobile, ',');
        getline(ss, carModel, ',');
        getline(ss, bookingDate, ',');
        getline(ss, returnDate, ',');
        getline(ss, status, ',');
        getline(ss, paymentMode);

        bookingID   = trim(bookingID);
        uname       = trim(uname);
        carModel    = trim(carModel);
        bookingDate = trim(bookingDate);
        status      = trim(status);



        tempFile << bookingID << "," << uname << "," << address << "," << mobile << "," 
                 << carModel << "," << bookingDate << "," << returnDate << "," << status << "," 
                 << paymentMode << "\n";
    }

    inFile.close();
    tempFile.close();

    remove("bookings.txt");
    rename("temp.txt", "bookings.txt");

    if (!found)
        cout << "No matching booking found to cancel!\n";
}


//Admin User Management
void temp :: adminusermanagement()
{
	int choice;
	do{
		cout << "\n\t\t\t\t\t+-----------------------------------------------------+";
	    cout << "\n\t\t\t\t\t|              Admin USER MANAGEMENT  	              |";
	    cout << "\n\t\t\t\t\t|-----------------------------------------------------|";
	    cout << "\n\t\t\t\t\t|  1. View All Users                                  |";
	    cout << "\n\t\t\t\t\t|  2. Delete users                                    |";
	    cout << "\n\t\t\t\t\t|  3. Search for a user                               |";
	    cout << "\n\t\t\t\t\t|  4. Back to Manager Module                          |";
	    cout << "\n\t\t\t\t\t+-----------------------------------------------------+";
	    cout << "\n\t\t\t\t\t";
	    cout << "\n\t\t\t\tSelect your operation : ";
	    cin >> choice;
	    
	    switch(choice){
        	case 1:
        		obj.adminviewuser();
        		break;
			
			case 2:
        		obj.admindeleteuser();
        		break;
        		
        	case 3:
        		obj.adminsearchuser();
        		break;
        		
        	case 4:
				obj.adminmodule();
        		break;
        		
        	default:
        		cout << "\n\t\t\t\t\tInvalid Choice. Try again!\n";
		}
	}while(choice!=5);
	
}

// Admin View All Users
void temp::adminviewuser() {
    ifstream file("userloginData.txt");
    if (!file) {
        cout << "\n\t\t\tError: Unable to open userloginData.txt file!\n";
        return;
    }

    string uname, mail, pass;

    // Print table header
    cout << "\n\t\t\t\t+---------------+------------------------------+---------------+\n";
    cout << "\t\t\t\t| Username      | Email                        | Password      |\n";
    cout << "\t\t\t\t+---------------+------------------------------+---------------+\n";

    while (getline(file, uname, ',') &&
           getline(file, mail, ',') &&
           getline(file, pass, '\n')) 
    {
        string hiddenPass;
        hiddenPass.assign(pass.length(), '*');

            cout << "\t\t\t\t| " << left << setw(13) << uname
                 << " | " << setw(28) << mail
                 << " | " << setw(13) << hiddenPass << " |\n";
	}

    cout << "\t\t\t\t+---------------+------------------------------+---------------+\n";

    file.close();
}

//admin delete user
void temp :: admindeleteuser() {
    string unameToDelete;
    ifstream file("userloginData.txt");
    string uname, mail, pass;

    
    cout << "\n\t\t\t\t\t+---------------+------------------------------+---------------+\n";
    cout << "\t\t\t\t\t| Username      | Email                        | Password      |\n";
    cout << "\t\t\t\t\t+---------------+------------------------------+---------------+\n";

    while (getline(file, uname, ',') &&
           getline(file, mail, ',') &&
           getline(file, pass, '\n')) 
    {
    	string hiddenPass;
        hiddenPass.assign(pass.length(), '*');
        
            cout << "\t\t\t\t\t| " << left << setw(13) << uname
                 << " | " << setw(28) << mail
                 << " | " << setw(13) << hiddenPass << " |\n";
        
	}
	
	cout << "\t\t\t\t\t+---------------+------------------------------+---------------+\n";
	
	
    cout << "\n\t\t\t\t\tEnter Username to delete: ";
    cin >> unameToDelete;

    ifstream fin("userloginData.txt");
    if (!fin) {
        cout << "\n\t\t\t\t\tUser file not found!\n";
        return;
    }

    ofstream fout("temp.txt");
    bool found = false;


    while (getline(fin, uname, ',') &&
           getline(fin, mail, ',') &&
           getline(fin, pass, '\n')) 
    {
        if (uname == unameToDelete) {
            found = true;
            cout << "\n\t\t\t\t\tUser Deleted Successfully!\n";

            // Show deleted user in table format
            cout << "\t\t\t\t+---------------+------------------------------+---------------+\n";
            cout << "\t\t\t\t| Username      | Email                        | Password      |\n";
            cout << "\t\t\t\t+---------------+------------------------------+---------------+\n";
            cout << "\t\t\t\t| " << left << setw(13) << uname
                 << " | " << setw(28) << mail
                 << " | " << setw(13) << pass << " |\n";
            cout << "\t\t\t\t+---------------+------------------------------+---------------+\n";

            continue; // skip writing this record ? deletes it
        }
        // copy remaining users
        fout << uname << "," << mail << "," << pass << "\n";
    }

	file.close();
    fin.close();
    fout.close();

    remove("userloginData.txt");
    rename("temp.txt", "userloginData.txt");

    if (!found) {
        cout << "\n\t\t\t\t\tUser not found!\n";
    }
}

// Admin Search User
void temp::adminsearchuser() {
    ifstream file("userloginData.txt");
    string uname, mail, pass;

    if (!file) {
        cout << "\n\t\t\t\t\tUser file not found!\n";
        return;
    }

    // ----------- Show All Users (Password Hidden) -----------
    cout << "\n\t\t\t\t\t+---------------+------------------------------+---------------+\n";
    cout << "\t\t\t\t\t| Username      | Email                        | Password      |\n";
    cout << "\t\t\t\t\t+---------------+------------------------------+---------------+\n";

    while (getline(file, uname, ',') &&
           getline(file, mail, ',') &&
           getline(file, pass, '\n')) 
    {
        cout << "\t\t\t\t\t| " << left << setw(13) << uname
             << " | " << setw(28) << mail
             << " | " << setw(13) << "******" << " |\n";
    }

    cout << "\t\t\t\t\t+---------------+------------------------------+---------------+\n";

    file.close();

    // ----------- Search User -----------
    string searchUser;
    cout << "\n\t\t\t\t\tEnter Username or Email to search: ";
    cin >> searchUser;

    ifstream fin("userloginData.txt");
    if (!fin) {
        cout << "\n\t\t\t\t\tUser file not found!\n";
        return;
    }

    bool found = false;

    cout << "\n\t\t\t\t\t==================== Search Result ====================\n";
    cout << "\t\t\t\t\t+---------------+-------------------------+---------------+\n";
    cout << "\t\t\t\t\t| Username      | Email                   | Password      |\n";
    cout << "\t\t\t\t\t+---------------+-------------------------+---------------+\n";

    while (getline(fin, uname, ',') &&
           getline(fin, mail, ',') &&
           getline(fin, pass, '\n')) 
    {
        if (uname == searchUser || mail == searchUser) {
            cout << "\t\t\t\t\t| " << left << setw(13) << uname
                 << " | " << setw(23) << mail
                 << " | " << setw(13) << "******" << " |\n";
            found = true;
        }
    }

    if (!found) {
        cout << "\t\t\t\t\t|              No user found matching input            |\n";
    }

    cout << "\t\t\t\t\t+---------------+-------------------------+---------------+\n";

    fin.close();
}

//User module
void temp :: usermodule() {
    int choice;
    do {
        cout << "\n\t\t\t\t\t+****************************************************+";
	    cout << "\n\t\t\t\t\t|                  USER  MODULE                      |";
	    cout << "\n\t\t\t\t\t|****************************************************|";
	    cout << "\n\t\t\t\t\t|  1. View Available Cars                            |";
	    cout << "\n\t\t\t\t\t|  2. Rent a Car                                     |";
	    cout << "\n\t\t\t\t\t|  3. View Car Booking                               |";
	    cout << "\n\t\t\t\t\t|  4. Cancel Car Booking                             |";
	    cout << "\n\t\t\t\t\t|  5. Logout                                         |";
	    cout << "\n\t\t\t\t\t+****************************************************+";
	    cout << "\n\t\t\t\t\tWhat would you like to do? Enter option [1-5]: ";
	    cin >> choice;

        switch(choice) {
            case 1:
            	cout << "\n\t\t\t\t\tShowing available cars...\n";
                obj.showAvailableCars();
                break;

            case 2:
            	cout << "\n\t\t\t\t\tRent a car...\n";
                obj.rentCar();
                break;

            case 3:
            	cout << "\n\t\t\t\t\tView Rented Car Booking...\n";
                obj.viewCarBookings();
                break;

            case 4:
                cout << "\n\t\t\t\t\tCancel Rented Car Booking...\n";
                obj.cancelBooking();
                break;

            case 5:
                cout << "\n\t\t\t\t\tLogging out from User Module...\n";
                break;

            default:
                cout << "\n\t\t\t\t\tInvalid choice, please try again.";
        }
    } while(choice != 5);
}

// View Available Car
void temp::showAvailableCars() {
    ifstream file("cars.txt");
    if (!file) {
        cout << "\t\t\tError: Cars data file not found!\n";
        return;
    }

    string line;

    // Print table header
    cout << "\t+--------+------------------------+---------------+------------+------------+-------+-------------+------------+\n";
    cout << "\t| CarID  | Car Name               | Brand         | Type       | Fuel Type  | Seats | Availability| Price/Day  |\n";
    cout << "\t+--------+------------------------+---------------+------------+------------+-------+-------------+------------+\n";

    // Skip TXT header
    getline(file, line);

    // Read and print each car
    while (getline(file, line)) {
        stringstream ss(line);
        string carID, carName, brand, type, fuelType, seats, availability, pricePerDay;

        getline(ss, carID, ',');
        getline(ss, carName, ',');
        getline(ss, brand, ',');
        getline(ss, type, ',');
        getline(ss, fuelType, ',');
        getline(ss, seats, ',');
        getline(ss, availability, ',');
        getline(ss, pricePerDay, '\n');

        cout << "\t| " << left << setw(6) << carID
             << " | " << setw(22) << carName
             << " | " << setw(13) << brand
             << " | " << setw(10) << type
             << " | " << setw(10) << fuelType
             << " | " << setw(5)  << seats
             << " | " << setw(11) << availability
             << " | " << setw(10) << pricePerDay
             << " |\n";
    }

    // Bottom border
    cout << "\t+--------+------------------------+---------------+------------+------------+-------+-------------+------------+\n";

    file.close();
}


void temp::rentCar()
{
    ifstream file("cars.txt");
    if (!file) {
        cout << "\nError: cars.txt file not found!\n";
        return;
    }

    vector<string> allLines;
    string line;

    while (getline(file, line))
        allLines.push_back(line);

    file.close();

    if (allLines.size() <= 1) {
        cout << "\nNo cars available!\n";
        return;
    }

    cout << "\n=== Available Cars ===\n";
    for (size_t i = 1; i < allLines.size(); i++) {
        stringstream ss(allLines[i]);
        string carID, carName, brand, type, fuelType, seats, availability, price;

        getline(ss, carID, ',');
        getline(ss, carName, ',');
        getline(ss, brand, ',');
        getline(ss, type, ',');
        getline(ss, fuelType, ',');
        getline(ss, seats, ',');
        getline(ss, availability, ',');
        getline(ss, price);

        if (availability == "Available")
            cout << carID << " - " << carName << " (" << brand << ") Rs." << price << "/day\n";
    }

    string uname, address, mobile, bookingDate, selectedCar;
    int days;

    cin.ignore();

    cout << "\nEnter Your Name: ";
    getline(cin, uname);

    cout << "Enter Address: ";
    getline(cin, address);

    // Mobile validation
    do {
        cout << "Enter Mobile Number (10 digits): ";
        getline(cin, mobile);
    } while (!isValidMobile(mobile));

    // Booking date validation
    do {
        cout << "Enter Booking Date (DD-MM-YYYY): ";
        getline(cin, bookingDate);

        if (!isBookingDateValid(bookingDate))
            cout << "? Invalid date! Only today to next 6 months allowed.\n";
    } while (!isBookingDateValid(bookingDate));

    cout << "Enter Car ID: ";
    getline(cin, selectedCar);

    // Days validation
    do {
        cout << "Enter number of days: ";
        cin >> days;

        if (days <= 0)
            cout << "? Days must be greater than 0\n";
    } while (days <= 0);

    bool found = false;

    for (size_t i = 1; i < allLines.size(); i++) {
        stringstream ss(allLines[i]);
        string carID, carName, brand, type, fuelType, seats, availability, price;

        getline(ss, carID, ',');
        getline(ss, carName, ',');
        getline(ss, brand, ',');
        getline(ss, type, ',');
        getline(ss, fuelType, ',');
        getline(ss, seats, ',');
        getline(ss, availability, ',');
        getline(ss, price);

        if (carID == selectedCar) {
            found = true;

            if (availability != "Available") {
                cout << "\nCar already rented!\n";
                return;
            }

            int dailyPrice = atoi(price.c_str());
            int totalCost = dailyPrice * days;

            cout << "\nCar Rented Successfully!\n";
            cout << "Car: " << carName << " (" << brand << ")\n";
            cout << "Days: " << days << "\n";
            cout << "Total Price: Rs." << totalCost << "\n";

            allLines[i] = carID + "," + carName + "," + brand + "," + type + "," +
                          fuelType + "," + seats + ",Rented," + price;

            srand(time(0));
            string bookingID = "B" + to_string(rand() % 10000);

            string returnDate = "After " + to_string(days) + " days";

            ofstream book("bookings.txt", ios::app);
            book << bookingID << "," << uname << "," << address << "," << mobile << ","
                 << carName << "," << bookingDate << "," << returnDate << ",Active\n";
            book.close();

            break;
        }
    }

    if (!found) {
        cout << "\nCar ID not found!\n";
        return;
    }

    ofstream out("cars.txt");
    for (string &l : allLines)
        out << l << "\n";
    out.close();
}

//view booking
void temp::viewCarBookings()
{
    ifstream file("bookings.txt");
    if (!file) {
        cout << "\nNo bookings found!\n";
        return;
    }

    string line;
    bool hasData = false;
    string user = trim(this->currentUser);   // logged-in user

    // ----------- Table Header -----------
    cout << "\n================================================= YOUR BOOKINGS =================================================\n";
    cout << left
         << setw(10) << "BookingID"
         << setw(15) << "Name"
         << setw(20) << "Address"
         << setw(12) << "Mobile"
         << setw(15) << "Car Model"
         << setw(15) << "Booking Date"   // increased width for spacing
         << setw(20) << "Return Date"    // increased width for spacing
         << setw(10) << "Status" << "\n";

    cout << string(113, '-') << "\n";

    // ----------- Table Rows -----------
    while (getline(file, line))
    {
        if (line.empty()) continue;

        stringstream ss(line);
        string bookingID, uname, address, mobile, carModel, bookingDate, returnDate, status;

        getline(ss, bookingID, ',');
        getline(ss, uname, ',');
        getline(ss, address, ',');
        getline(ss, mobile, ',');
        getline(ss, carModel, ',');
        getline(ss, bookingDate, ',');
        getline(ss, returnDate, ',');
        getline(ss, status, ',');

        bookingID   = trim(bookingID);
        uname       = trim(uname);
        address     = trim(address);
        mobile      = trim(mobile);
        carModel    = trim(carModel);
        bookingDate = trim(bookingDate);
        returnDate  = trim(returnDate);
        status      = trim(status);

        // Show only logged-in user's bookings
        if (uname != user)
            continue;

        hasData = true;

        cout << left
             << setw(10) << bookingID
             << setw(15) << uname
             << setw(20) << address
             << setw(12) << mobile
             << setw(15) << carModel
             << setw(15) << bookingDate   // spacing
             << setw(20) << returnDate    // spacing
             << setw(10) << status << "\n";
    }

    if (!hasData)
        cout << "\nYou have no bookings.\n";

    cout << "=================================================================================================================\n";
    file.close();
}

void temp::cancelBooking() {
    string carIdInput;
    cout << "Enter Booking ID to Cancel: ";
    cin.ignore();
    getline(cin, carIdInput);
    carIdInput = trim(carIdInput);

    ifstream inFile("bookings.txt");
    ofstream tempFile("temp.txt");

    if (!inFile) {
        cout << "No bookings found!\n";
        return;
    }

    string line;
    bool found = false;

    while (getline(inFile, line)) {
        if (line.empty()) continue;

        stringstream ss(line);
        string bookingID, uname, address, mobile, carModel;
        string bookingDate, returnDate, status, paymentMode;

        getline(ss, bookingID, ',');
        getline(ss, uname, ',');
        getline(ss, address, ',');
        getline(ss, mobile, ',');
        getline(ss, carModel, ',');
        getline(ss, bookingDate, ',');
        getline(ss, returnDate, ',');
        getline(ss, status, ',');
        getline(ss, paymentMode);

        bookingID = trim(bookingID);

        // ? Skip writing if CarId matches (means delete it)
        if (bookingID == carIdInput) {
            found = true;
            continue;
        }

        // ? Write remaining bookings
        tempFile << bookingID << "," << uname << "," << address << "," << mobile << ","
                 << carModel << "," << bookingDate << "," << returnDate << "," << status << ","
                 << paymentMode << "\n";
    }

    inFile.close();
    tempFile.close();

    remove("bookings.txt");
    rename("temp.txt", "bookings.txt");

    if (found)
        cout << "Booking cancelled successfully!\n";
    else
        cout << "No matching Car ID found!\n";
}

//main menu
void temp::mainMenu() {
    int mainchoice;
    do {
        cout << "\n\t\t\t\t\t*************************************************";
		cout << "\n\t\t\t\t\t|                 MAIN MENU                     |";
		cout << "\n\t\t\t\t\t*************************************************";
		cout << "\n\t\t\t\t\t|  1. Admin                                     |";
		cout << "\n\t\t\t\t\t|  2. User                                      |";
		cout << "\n\t\t\t\t\t|  3. Exit                                      |";
		cout << "\n\t\t\t\t\t*************************************************";
		cout << "\n\t\t\t\t\tSelect Your Role : ";
		cin >> mainchoice;

        switch(mainchoice) {
            case 1:
                obj.adminlogin();
                break;
            case 2:
                obj.usermenu();
                break;
            case 3:
                cout << "Goodbye!\n";
                break;
            default:
                cout << "Invalid Choice! Try again.\n";
        }
    } while(mainchoice != 3);
}

int main() {
    temp obj;

    srand((unsigned int) time(0));

    obj.mainMenu();

    return 0;
}
