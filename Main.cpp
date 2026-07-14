#include<iostream>
#include<fstream>
#include <iomanip>
#include <string>
#include <sstream>
#include <cstdlib> 
#include <vector>
using namespace std;

class temp{
	string username,password,email;
	fstream file;
	public:
		void userlogin();
		void userregistration();
		void usermenu();
		void adminmenu();
		void adminlogin();
		void usermodule();
		void adminmodule();
		void carmanagement();// car management
		void addcar();// car management
		void viewcar();// car management
		void searchcar();// car management
		void updatecar();// car management
		void deletecar();// car management
		void showAvailableCars();//user
		void adminusermanagement();//admin user management
		void adminviewuser();//admin user management
//		void adminadduser();//admin add user
		void admindeleteuser();//admin user delete
		void adminupdateuser();//admin user update
		void adminsearchuser();//admin search user
		void rentcar();
		
}obj;

//admin menu
void temp :: adminmenu(){
	int choice;
	do{
		cout << "\n\t\t\t\t\t+=================================================+";
	    cout << "\n\t\t\t\t\t|                  ADMIN MENU                	   |";
	    cout << "\n\t\t\t\t\t+=================================================+";
	    cout << "\n\t\t\t\t\t|  1. Login                                       |";
	    cout << "\n\t\t\t\t\t|  2. Registration                                |";
	    cout << "\n\t\t\t\t\t|  3. Forgot Password                             |";
	    cout << "\n\t\t\t\t\t|  4. Logout                                      |";
	    cout << "\n\t\t\t\t\t+=================================================+";
	    cout << "\n\t\t\t\t\t++";
		cout << "\n\t\t\t\t\tMake Your Selection [1-4]: : ";
		cin >> choice;
		
		switch(choice){
			case 1:
				obj.adminlogin();
				break;
				
			case 2:
//				obj.adminregistration();
				break;
				
			case 3:
//				obj.forgotPassword();
				break;
				
			case 4:
				cout << "\n\t\t\t\t\tLogout complete - Come back anytime";
				break;
				
			default:
				cout << "Invalid choice";	
		}
	}while(choice !=4);
}

//Admin login
void temp :: adminlogin(){
	string searchName,searchPassword;
	cout << "\n\t\t\t\t\t+================================================+";
	cout << "\n\t\t\t\t\t|                 LOGIN HERE!                    |";
	cout << "\n\t\t\t\t\t+================================================+";
	cout << "\n\t\t\t\t\t++";
	cout << "\n\t\t\t\t\tEnter Your Username : ";
	cin >> searchName;
	
	cout << "\n\t\t\t\t\tEnter Your Password : ";
	cin >> searchPassword;
	
	file.open("adminloginData.txt",ios::in);
	getline(file,username,','); //getline:- read data until the delimeter.delimeter means ',' means separator.
	getline(file,email,',');
	getline(file,password,'\n');
	
	bool found = false;   // flag to check if login is successful

	while(getline(file, username, ',') &&
      getline(file, email, ',') &&
      getline(file, password, '\n')) {
    
    	if(username == searchName && password == searchPassword) {
        	cout << "\n\n\t\t\t\t\tAccess Granted..Welcome!!...\n";
        	found = true; // mark success
			adminmodule();  
        	break;          // stop checking further records
    	}
	}

// after loop ends
if(!found) {
    cout << "\n\n\t\t\t\t\t Authentication Failed...Check your security information!!!\n";
}

	file.close();
}

////User Register
//void temp :: userregistration(){
//	cout << "\n\t\t\t\t\t+=================================================+";
//	cout << "\n\t\t\t\t\t|                 REGISTER HERE!                  |";
//	cout << "\n\t\t\t\t\t+=================================================+";
//	cout << "\n\t\t\t\t\t++";
//	cout << "\n\t\t\t\t\tEnter your username : ";
//	cin >> username;
//		
//	cout << "\t\t\t\t\tEnter your email address : ";
//	cin >> email;
//	
//	cout << "\t\t\t\t\tEnter your password : ";
//	cin >> password;
//	
//	file.open("userloginData.csv",ios::out | ios::app);//out is used to read a file and app is used to write.
//	//write data for this structure
//	file << username << "," << email << "," << password << "\n"; // , is used for sperator.
//	file.close();
//	
//	cout << "\n\t\t\t\t\tWelcome! Your registration was successful. Let’s get started.!!";
//	
//}
//
////User login
//void temp :: userlogin(){
//	string searchName,searchPassword;
//	cout << "\n\t\t\t\t\t+=================================================+";
//	cout << "\n\t\t\t\t\t|                 LOGIN HERE!                     |";
//	cout << "\n\t\t\t\t\t+=================================================+";
//	cout << "\n\t\t\t\t\t++";
//	cout << "\n\t\t\t\t\tEnter Your Username : ";
//	cin >> searchName;
//	
//	cout << "\n\t\t\t\t\tEnter Your Password : ";
//	cin >> searchPassword;
//	
//	file.open("userloginData.csv",ios::in);
//	getline(file,username,','); //getline:- read data until the delimeter.delimeter means ',' means separator.
//	getline(file,email,',');
//	getline(file,password,'\n');
//	
//	bool found = false;   // flag to check if login is successful
//
//	while(getline(file, username, ',') &&
//      getline(file, email, ',') &&
//      getline(file, password, '\n')) {
//    
//    	if(username == searchName && password == searchPassword) {
//        	cout << "\n\n\t\t\t\t\tAccess Granted..Welcome!!...\n";
//        	found = true; // mark success
//			usermodule();
//        	break;          // stop checking further records
//    	}
//	}
//
//// after loop ends
//if(!found) {
//    cout << "\n\n\t\t\t\t\t Authentication Failed...Check your security information!!!\n";
//}
//
//	file.close();
//}

//register user
void temp :: userregistration(){
	cout << "\n\t\t\t\t\t+=================================================+";
	cout << "\n\t\t\t\t\t|                 REGISTER HERE!                  |";
	cout << "\n\t\t\t\t\t+=================================================+";
	cout << "\n\t\t\t\t\t++";
	cout << "\t\t\t\t\tEnter your username : ";
	cin >> username;
		
	cout << "\t\t\t\t\tEnter your email address : ";
	cin >> email;
	
	cout << "\t\t\t\t\tEnter your password : ";
	cin >> password;
	
	file.open("userloginData.csv",ios::out | ios::app);//out is used to read a file and app is used to write.
	//write data for this structure
	file << username << "," << email << "," << password << "\n"; // , is used for sperator.
	file.close();
	
	cout << "\n\t\t\t\t\tWelcome! Your registration was successful. Let’s get started.!!";
	
}

//login user
void temp :: userlogin(){
	string searchName,searchPassword;
	cout << "\n\t\t\t\t\t+================================================+";
	cout << "\n\t\t\t\t\t|                 LOGIN HERE!                    |";
	cout << "\n\t\t\t\t\t+================================================+";
	cout << "\n\t\t\t\t\t++";
	cout << "\n\t\t\t\t\tEnter Your Username : ";
	cin >> searchName;
	
	cout << "\n\t\t\t\t\tEnter Your Password : ";
	cin >> searchPassword;
	
	
	
	file.open("userloginData.csv",ios::in);
	getline(file,username,','); //getline:- read data until the delimeter.delimeter mSSeans ',' means separator.
	getline(file,email,',');
	getline(file,password,'\n');
	
	bool found = false;   // flag to check if login is successful

	while(getline(file, username, ',') &&
      getline(file, email, ',') &&
      getline(file, password, '\n')) {
    
    if(username == searchName && password == searchPassword) {
        cout << "\n\n\t\t\t\t\tAccess Granted..Welcome!!...\n";
        found = true; // mark success
		usermodule();
        break;          // stop checking further records
    }
}

// after loop ends
if(!found) {
    cout << "\n\n\t\t\t\t\t Authentication Failed...Check your security information!!!\n";
}

	file.close();
}


//user menu
void temp :: usermenu(){
	int choice;
	do{
		cout << "\n\t\t\t\t\t+=================================================+";
	    cout << "\n\t\t\t\t\t|                  USER MENU                	   |";
	    cout << "\n\t\t\t\t\t+=================================================+";
	    cout << "\n\t\t\t\t\t|  1. Login                                       |";
	    cout << "\n\t\t\t\t\t|  2. Registration                                |";
	    cout << "\n\t\t\t\t\t|  3. Forgot Password                             |";
	    cout << "\n\t\t\t\t\t|  4. Logout                                      |";
	    cout << "\n\t\t\t\t\t+-------------------------------------------------+";
	    cout << "\n\t\t\t\t\t++";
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
				//obj.forgotPassword();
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
		cout << "\n\t\t\t\t\t+====================================================+";
	    cout << "\n\t\t\t\t\t|                  ADMIN  MODULE                     |";
	    cout << "\n\t\t\t\t\t+====================================================+";
	    cout << "\n\t\t\t\t\t|  1. Car management                                 |";
	    cout << "\n\t\t\t\t\t|  2. Booking management                             |";
	    cout << "\n\t\t\t\t\t|  3. User management                                |";
	    cout << "\n\t\t\t\t\t|  4. View All Bookings                              |";
	    cout << "\n\t\t\t\t\t|  5. Logout                                         |";
	    cout << "\n\t\t\t\t\t+----------------------------------------------------+";
	    cout << "\n\t\t\t\t\t++";
	    cout << "\n\t\t\t\t\tWhat would you like to do? Enter option [1-5]: ";
	    cin >> choice;
        
        switch(choice){
        	case 1:
        		obj.carmanagement();
        		break;
        		
        	case 2:
        		
        		break;
        	
        	case 3:
        		obj.adminusermanagement();
        		break;
        		
        	case 4:
        		
        		break;
        		
        	case 5:
        		cout << "\n\t\t\t\t\tLogout complete - Come back anytime";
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
		cout << "\n\t\t\t\t\t+---------------------------------------------------+";
	    cout << "\n\t\t\t\t\t|              	 CAR MANAGEMENT  	             |";
	    cout << "\n\t\t\t\t\t+---------------------------------------------------+";
	    cout << "\n\t\t\t\t\t|  1. Add Car                                       |";
	    cout << "\n\t\t\t\t\t|  2. View Car                                      |";
	    cout << "\n\t\t\t\t\t|  3. Search Car by Id/Name                         |";
	    cout << "\n\t\t\t\t\t|  4. Update Car                                    |";
	    cout << "\n\t\t\t\t\t|  5. Delete Car                                    |";
	    cout << "\n\t\t\t\t\t|  6. Back to Admin Menu                            |";
	    cout << "\n\t\t\t\t\t+---------------------------------------------------+";
	    cout << "\n\t\t\t\t\t++";
	    cout << "\n\t\t\t\t\tSelect your operation : ";
	    cin >> choice;
        
        switch(choice){
        	case 1:
        		obj.addcar();
        		break;
        	
        	case 2:
        		obj.viewcar();
        		break;
			
			case 3:
        		obj.searchcar();
        		break;
        		
        	case 4:
        		obj.updatecar();
        		break;
        		
        	case 5:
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

	cout << "\n\t\t\t\t\t+===============================+";
    cout << "\n\t\t\t\t\t|          Add New Car          |\n";
    cout << "\n\t\t\t\t\t+===============================+";
    cout << "\n\t\t\t\t\t++";
    cout << "\n\t\t\t\t\tEnter Car ID        : ";
    cin >> carID;
    cout << "\n\t\t\t\t\tEnter Car Name      : ";
    cin >> carName;
    cout << "\n\t\t\t\t\tEnter Brand         : ";
    cin >> brand;
    cout << "\n\t\t\t\t\tEnter Type (SUV/Sedan/Hatchback) : ";
    cin >> type;
    cout << "\n\t\t\t\t\tEnter Fuel Type (Petrol/Diesel)  : ";
    cin >> fuelType;
    cout << "\n\t\t\t\t\tEnter No. of Seats (4/5/6): ";
    cin >> seats;
    cout << "\n\t\t\t\t\tEnter Availability (Available/Rented): ";
    cin >> availability;
    cout << "\n\t\t\t\t\tEnter Price/Day    : ";
    cin >> pricePerDay;

    ofstream fout("cars.txt", ios::app);
    if (!fout) {
        cout << "\n\t\t\t\t\tError: Unable to open cars.csv file!\n";
        return;
    }

    fout << carID << "," << carName << "," << brand << "," << type << ","
         << fuelType << "," << seats << "," << availability << "," << pricePerDay << "\n";
    fout.close();

    cout << "\n\t\t\t\t\t? Car added successfully!\n";

    // Show the added car in table format
        cout << "\n+--------+---------------+---------------+----------+----------+-------+-------------+-------------+\n";
        cout << "| CarID  | Car Name      | Brand         | Type     | FuelType | Seats | Availability| Price/Day   |\n";
        cout << "+--------+---------------+---------------+----------+----------+-------+-------------+-------------+\n";
        cout << "| " << left << setw(6) << carID
             << " | " << setw(13) << carName
             << " | " << setw(13) << brand
             << " | " << setw(8) << type
             << " | " << setw(8) << fuelType
             << " | " << setw(5) << seats
             << " | " << setw(11) << availability
             << " | " << setw(11) << pricePerDay
             << " |\n";
        cout << "+--------+---------------+---------------+----------+----------+-------+-------------+-------------+\n";
}

//View Add
void temp::viewcar() {
    ifstream file("cars.txt");
    if (!file) {
        cout << "\n\t\t\t\t\tError: Unable to open cars.csv file!\n";
        return;
    }

    string line;

    // Print table header
    cout << "\n+--------+---------------+---------------+----------+----------+-------+-------------+-------------+\n";
    cout << "| CarID  | Car Name      | Brand         | Type     | FuelType | Seats | Availability| Price/Day   |\n";
    cout << "+--------+---------------+---------------+----------+----------+-------+-------------+-------------+\n";

    // Read every line from the file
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

        cout << "| " << left << setw(6) << carID
             << " | " << setw(13) << carName
             << " | " << setw(13) << brand
             << " | " << setw(8) << type
             << " | " << setw(8) << fuelType
             << " | " << setw(5) << seats
             << " | " << setw(11) << availability
             << " | " << setw(11) << pricePerDay
             << " |\n";
    }

    // Bottom border of the table
    cout << "+--------+---------------+---------------+----------+----------+-------+-------------+-------------+\n";

    file.close();
}


//Search Car by ID or Model
void temp::searchcar() {
    ifstream file("cars.csv");
    if (!file) {
        cout << "\n\t\t\t\t\tError: Unable to open cars.csv file!\n";
        return;
    }

    string keyword;
    cout << "\n\t\t\t\t\tEnter Car ID or Car Name to search: ";
    cin >> keyword;

    string line;
    bool found = false;

    // Print table header
    cout << "\n+--------+---------------+---------------+----------+----------+-------+-------------+-------------+\n";
    cout << "| CarID  | Car Name      | Brand         | Type     | FuelType | Seats | Availability| Price/Day   |\n";
    cout << "+--------+---------------+---------------+----------+----------+-------+-------------+-------------+\n";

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
            cout << "| " << left << setw(6) << carID
                 << " | " << setw(13) << carName
                 << " | " << setw(13) << brand
                 << " | " << setw(8) << type
                 << " | " << setw(8) << fuelType
                 << " | " << setw(5) << seats
                 << " | " << setw(11) << availability
                 << " | " << setw(11) << pricePerDay
                 << " |\n";
            found = true;
        }
    }

    cout << "+--------+---------------+---------------+----------+----------+-------+-------------+-------------+\n";

    if (!found) {
        cout << "\n\t\t\t\t\tNo car found with ID/Name: " << keyword << "\n";
    }

    file.close();
}

//Update car
void temp::updatecar() {
    string carID;
    cout << "\n\t\t\tEnter CarID to update: ";
    cin >> carID;

    ifstream fin("cars.csv");
    if (!fin) {
        cout << "\n\t\t\tError: Unable to open cars.csv file!\n";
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
            cout << "\n\t\t\tCar Found! Enter new details \n";
            cout << "\t\t\tEnter New Car Name: ";
            cin >> carName;
            cout << "\t\t\tEnter New Brand: ";
            cin >> brand;
            cout << "\t\t\tEnter New Type: ";
            cin >> type;
            cout << "\t\t\tEnter New Fuel Type: ";
            cin >> fuelType;
            cout << "\t\t\tEnter New Seats: ";
            cin >> seats;
            cout << "\t\t\tEnter New Availability: ";
            cin >> availability;
            cout << "\t\t\tEnter New Price/Day: ";
            cin >> price;

            // Replace with updated row
            line = id + "," + carName + "," + brand + "," + type + "," + fuelType + "," + seats + "," + availability + "," + price;
        }

        rows.push_back(line);
    }
    fin.close();

    if (!found) {
        cout << "\n\t\t\tCarID not found!\n";
        return;
    }

    // Rewrite file with updated data
    ofstream fout("cars.csv", ios::out | ios::trunc);
    for (int i = 0; i < rows.size(); i++) {   // ? normal loop
        fout << rows[i] << "\n";
    }
    fout.close();

    cout << "\n\t\t\t? Car updated successfully!\n";

    // Show table after update
    cout << "\n+--------+---------------+---------------+----------+----------+-------+-------------+-------------+\n";
    cout << "| CarID  | Car Name      | Brand         | Type     | FuelType | Seats | Availability| Price/Day   |\n";
    cout << "+--------+---------------+---------------+----------+----------+-------+-------------+-------------+\n";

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

        cout << "| " << left << setw(6) << id
             << " | " << setw(13) << carName
             << " | " << setw(13) << brand
             << " | " << setw(8) << type
             << " | " << setw(8) << fuelType
             << " | " << setw(5) << seats
             << " | " << setw(11) << availability
             << " | " << setw(11) << price
             << " |\n";
    }

    cout << "+--------+---------------+---------------+----------+----------+-------+-------------+-------------+\n";
}


// Delete Car
void temp::deletecar() {
    string carID;
    cout << "\n\t\t\tEnter CarID to delete: ";
    cin >> carID;

    ifstream fin("cars.csv");
    if (!fin) {
        cout << "\n\t\t\tError: Unable to open cars.csv file!\n";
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

            // Show deleted car details in table format
            cout << "\nDeleted Car Details:\n";
            cout << "+--------+---------------+---------------+----------+----------+-------+-------------+-------------+\n";
            cout << "| CarID  | Car Name      | Brand         | Type     | FuelType | Seats | Availability| Price/Day   |\n";
            cout << "+--------+---------------+---------------+----------+----------+-------+-------------+-------------+\n";
            cout << "| " << left << setw(6) << id
                 << " | " << setw(13) << carName
                 << " | " << setw(13) << brand
                 << " | " << setw(8) << type
                 << " | " << setw(8) << fuelType
                 << " | " << setw(5) << seats
                 << " | " << setw(11) << availability
                 << " | " << setw(11) << price
                 << " |\n";
            cout << "+--------+---------------+---------------+----------+----------+-------+-------------+-------------+\n";

            continue; // Skip writing this row (delete it)
        }
        rows.push_back(line);
    }
    fin.close();

    if (!found) {
        cout << "\n\t\t\tCarID not found!\n";
        return;
    }

    // Rewrite file without deleted car
    ofstream fout("cars.csv", ios::out | ios::trunc);
    for (int i = 0; i < rows.size(); i++) {
        fout << rows[i] << "\n";
    }
    fout.close();

    cout << "\n\t\t\tRemaining Cars After Deletion:\n";
    cout << "+--------+---------------+---------------+----------+----------+-------+-------------+-------------+\n";
    cout << "| CarID  | Car Name      | Brand         | Type     | FuelType | Seats | Availability| Price/Day   |\n";
    cout << "+--------+---------------+---------------+----------+----------+-------+-------------+-------------+\n";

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

        cout << "| " << left << setw(6) << id
             << " | " << setw(13) << carName
             << " | " << setw(13) << brand
             << " | " << setw(8) << type
             << " | " << setw(8) << fuelType
             << " | " << setw(5) << seats
             << " | " << setw(11) << availability
             << " | " << setw(11) << price
             << " |\n";
    }
    cout << "+--------+---------------+---------------+----------+----------+-------+-------------+-------------+\n";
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
	    cout << "\n\t\t\t\t\t|  3. Update user details                             |";
	    cout << "\n\t\t\t\t\t|  4. Search for a user                               |";
	    cout << "\n\t\t\t\t\t|  5. Back to Manager Module                          |";
	    cout << "\n\t\t\t\t\t+-----------------------------------------------------+";
	    cout << "\n\t\t\t\t\t++";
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
        		obj.adminupdateuser();
        		break;
        		
        	case 4:
        		obj.adminsearchuser();
        		break;
        		
        	case 5:
				obj.adminmodule();
        		break;
        		
        	default:
        		cout << "\n\t\t\t\t\tInvalid Choice. Try again!\n";
		}
	}while(choice!=5);
	
}

// Admin View All Users
void temp::adminviewuser() {
    ifstream file("userloginData.csv");
    if (!file) {
        cout << "\n\t\t\tError: Unable to open userloginData.csv file!\n";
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
        
            cout << "\t\t\t\t| " << left << setw(13) << uname
                 << " | " << setw(28) << mail
                 << " | " << setw(13) << pass<< " |\n";
        
	}

    cout << "\t\t\t\t+---------------+------------------------------+---------------+\n";

    file.close();
}

//admin delete user
void temp :: admindeleteuser() {
    string unameToDelete;
    ifstream file("userloginData.csv");
    string uname, mail, pass;

    
    cout << "\n\t\t\t\t\t+---------------+------------------------------+---------------+\n";
    cout << "\t\t\t\t\t| Username      | Email                        | Password      |\n";
    cout << "\t\t\t\t\t+---------------+------------------------------+---------------+\n";

    while (getline(file, uname, ',') &&
           getline(file, mail, ',') &&
           getline(file, pass, '\n')) 
    {
        
            cout << "\t\t\t\t\t| " << left << setw(13) << uname
                 << " | " << setw(28) << mail
                 << " | " << setw(13) << pass<< " |\n";
        
	}
	
	cout << "\t\t\t\t\t+---------------+------------------------------+---------------+\n";
	
	
    cout << "\n\t\t\t\t\tEnter Username to delete: ";
    cin >> unameToDelete;

    ifstream fin("userloginData.csv");
    if (!fin) {
        cout << "\n\t\t\t\t\tUser file not found!\n";
        return;
    }

    ofstream fout("temp.csv");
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

    remove("userloginData.csv");
    rename("temp.csv", "userloginData.csv");

    if (!found) {
        cout << "\n\t\t\t\t\tUser not found!\n";
    }
}


//Admin Update User Details
void temp :: adminupdateuser() {
	ifstream file("userloginData.csv");
    string uname, mail, pass;

    
    cout << "\n\t\t\t\t\t+---------------+------------------------------+---------------+\n";
    cout << "\t\t\t\t\t| Username      | Email                        | Password      |\n";
    cout << "\t\t\t\t\t+---------------+------------------------------+---------------+\n";

    while (getline(file, uname, ',') &&
           getline(file, mail, ',') &&
           getline(file, pass, '\n')) 
    {
        
            cout << "\t\t\t\t\t| " << left << setw(13) << uname
                 << " | " << setw(28) << mail
                 << " | " << setw(13) << pass<< " |\n";
        
	}
	
	cout << "\t\t\t\t\t+---------------+------------------------------+---------------+\n";
	
    string unameToUpdate;
    cout << "\n\t\t\t\t\tEnter Username to update: ";
    cin >> unameToUpdate;

    ifstream fin("userloginData.csv");
    if (!fin) {
        cout << "\n\t\t\t\t\tUser file not found!\n";
        return;
    }

    ofstream fout("temp.csv");
    bool found = false;


    while (getline(fin, uname, ',') &&
           getline(fin, mail, ',') &&
           getline(fin, pass, '\n')) 
    {
        if (uname == unameToUpdate) {
            found = true;

            string newUname, newMail, newPass;
            cout << "\n\t\t\t\t\t--- Enter New Details ---\n";
            cout << "\t\t\t\t\tNew Username (or same): ";
            cin >> newUname;
            cout << "\t\t\t\t\tNew Email (or same): ";
            cin >> newMail;
            cout << "\t\t\t\t\tNew Password (or same): ";
            cin >> newPass;

            // Write updated user
            fout << newUname << "," << newMail << "," << newPass << "\n";

            cout << "\n\t\t\t\t\tUser Updated Successfully!\n";

            // Show updated record in table format
            cout << "+---------------+-------------------------+---------------+\n";
            cout << "| Username      | Email                   | Password      |\n";
            cout << "+---------------+-------------------------+---------------+\n";
            cout << "| " << left << setw(13) << newUname
                 << " | " << setw(23) << newMail
                 << " | " << setw(13) << newPass << " |\n";
            cout << "+---------------+-------------------------+---------------+\n";
        } else {
            fout << uname << "," << mail << "," << pass << "\n";
        }
    }

    fin.close();
    fout.close();

    remove("userloginData.csv");
    rename("temp.csv", "userloginData.csv");

    if (!found) {
        cout << "\n\t\t\t\t\tUser not found!\n";
    }
}

// Admin Search User
void temp :: adminsearchuser() {
	ifstream file("userloginData.csv");
    string uname, mail, pass;

    
    cout << "\n\t\t\t\t\t+---------------+------------------------------+---------------+\n";
    cout << "\t\t\t\t\t| Username      | Email                        | Password      |\n";
    cout << "\t\t\t\t\t+---------------+------------------------------+---------------+\n";

    while (getline(file, uname, ',') &&
           getline(file, mail, ',') &&
           getline(file, pass, '\n')) 
    {
        
            cout << "\t\t\t\t\t| " << left << setw(13) << uname
                 << " | " << setw(28) << mail
                 << " | " << setw(13) << pass<< " |\n";
        
	}
	
	cout << "\t\t\t\t\t+---------------+------------------------------+---------------+\n";
	
	
    string searchUser;
    cout << "\n\t\t\t\t\tEnter Username or Email to search: ";
    cin >> searchUser;

    ifstream fin("userloginData.csv");
    if (!fin) {
        cout << "\n\t\t\t\t\tUser file not found!\n";
        return;
    }

    
    bool found = false;

    cout << "\n\t\t\t\t\t==================== Search Result ====================\n";
    cout << "+---------------+-------------------------+---------------+\n";
    cout << "| Username      | Email                   | Password      |\n";
    cout << "+---------------+-------------------------+---------------+\n";

    while (getline(fin, uname, ',') &&
           getline(fin, mail, ',') &&
           getline(fin, pass, '\n')) {
        if (uname == searchUser || mail == searchUser) {
            cout << "| " << left << setw(13) << uname
                 << " | " << setw(23) << mail
                 << " | " << setw(13) << pass << " |\n";
            found = true;
        }
    }

    if (!found)
        cout << "|                   No user found matching input                     |\n";

    cout << "+---------------+-------------------------+---------------+\n";
	
	file.close();
    fin.close();
}

//User module
void temp :: usermodule() {
    int choice;
    do {
        cout << "\n\t\t\t\t\t+====================================================+";
	    cout << "\n\t\t\t\t\t|                  USER  MODULE                      |";
	    cout << "\n\t\t\t\t\t+====================================================+";
	    cout << "\n\t\t\t\t\t|  1. View Available Cars                            |";
	    cout << "\n\t\t\t\t\t|  2. Rent a Car                                     |";
	    cout << "\n\t\t\t\t\t|  3. View Car Booking                               |";
	    cout << "\n\t\t\t\t\t|  4. Cancel Car Booking                             |";
	    cout << "\n\t\t\t\t\t|  5. Logout                                         |";
	    cout << "\n\t\t\t\t\t+----------------------------------------------------+";
	    cout << "\n\t\t\t\t\t++";
	    cout << "\n\t\t\t\t\tWhat would you like to do? Enter option [1-5]: ";
	    cin >> choice;

        switch(choice) {
            case 1:
//            	cout << "Showing all the available car";
                obj.viewcar();
                break;

            case 2:
                obj.rentcar();
                break;

            case 3:
                
                
                break;

            case 4:
                
                
                break;

            case 5:
                cout << "\n\t\t\t\t\tLogging out from User Module...\n";
                break;

            default:
                cout << "\n\t\t\t\t\tInvalid choice, please try again.";
        }
    } while(choice != 5);
}

//View Available Car
void temp::showAvailableCars() {
    ifstream file("cars.csv");
    if (!file) {
        cout << "\t\t\tError: Cars data file not found!\n";
        return;
    }

    string line;

    // Print table header
    cout << "+--------+---------------+---------------+----------+----------+-------+-------------+-------------+\n";
    cout << "| CarID  | Car Name      | Brand         | Type     | FuelType | Seats | Availability| Price/Day   |\n";
    cout << "+--------+---------------+---------------+----------+----------+-------+-------------+-------------+\n";

    // Skip CSV header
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

        cout << "| " << left << setw(6) << carID
             << " | " << setw(13) << carName
             << " | " << setw(13) << brand
             << " | " << setw(8) << type
             << " | " << setw(8) << fuelType
             << " | " << setw(5) << seats
             << " | " << setw(11) << availability
             << " | " << setw(11) << pricePerDay
             << " |\n";
    }

    // Bottom border
    cout << "+--------+---------------+---------------+----------+----------+-------+-------------+-------------+\n";

    file.close();
}

//Rent a car
void temp::rentcar() {
    ifstream file("cars.csv");
    if (!file) {
        cout << "\n\t\t\t\t\t Error: cars.csv file not found!\n";
        return;
    }

    string line;
    getline(file, line); // Skip CSV header

    cout << "\n=== Available Cars ===\n";
    while (getline(file, line)) {
        stringstream ss(line);
        string carID, carName, brand, type, fuelType, seats, availability, price;
        getline(ss, carID, ',');
        getline(ss, carName, ',');
        getline(ss, brand, ',');
        getline(ss, type, ',');
        getline(ss, fuelType, ',');
        getline(ss, seats, ',');
        getline(ss, availability, ',');
        getline(ss, price, '\n');

        if (availability == "Available") {
            cout << carID << " - " << carName << " (" << brand << ") - Rs." << price << "/day\n";
        }
    }
    file.close();

    string selectedCar;
    int days;
    cout << "\nEnter CarID to rent: ";
    cin >> selectedCar;
    cout << "Enter number of days: ";
    cin >> days;

    ifstream file2("cars.csv");
    getline(file2, line); // Skip header
    bool found = false;
    while (getline(file2, line)) {
        stringstream ss(line);
        string carID, carName, brand, type, fuelType, seats, availability, price;
        getline(ss, carID, ',');
        getline(ss, carName, ',');
        getline(ss, brand, ',');
        getline(ss, type, ',');
        getline(ss, fuelType, ',');
        getline(ss, seats, ',');
        getline(ss, availability, ',');
        getline(ss, price, '\n');

        if (carID == selectedCar) {
            found = true;
            if (availability != "Available") {
                cout << "\n? This car is already rented!\n";
                break;
            }
            
            int totalCost = atoi(price.c_str()) * days;//atoi stands for ASCII to Integer.
            cout << "\n? Car Rented Successfully!\n";
            cout << "Car: " << carName << " (" << brand << ")\n";
            cout << "Days: " << days << "\n";
            cout << "Total Price: Rs. " << totalCost << "\n";
            break;
        }
    }
    if (!found) {
        cout << "\n? CarID not found!\n";
    }

    file2.close();
}

//main menu
int main(){
	int mainchoice;
	do{
		cout << "\n\t\t\t\t\t+===============================================+";
		cout << "\n\t\t\t\t\t|                 MAIN MENU                     |";
		cout << "\n\t\t\t\t\t+===============================================+";
		cout << "\n\t\t\t\t\t|  1. Admin                                     |";
		cout << "\n\t\t\t\t\t|  2. User                                      |";
		cout << "\n\t\t\t\t\t|  3. Exit                                      |";
		cout << "\n\t\t\t\t\t+===============================================+";
		cout << "\n\t\t\t\t\tSelect Your Role : ";
		cin >> mainchoice;
		
		switch(mainchoice){
			case 1:
				obj.adminlogin();
				break;
				
			case 2:
				obj.usermenu();
				break;
				
			case 3:
				cout << "\t\t\t\t\tExciting Goodbye!! Visit again!!";
				break;
				
			default:
				cout << "Invalid Choice...!";
				break;
		}
		
	}while(mainchoice!=3);
	
	return 0;
}
