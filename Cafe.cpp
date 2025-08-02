#include<bits/stdc++.h>
using namespace std;

struct Manager{
    string name, password;
};

struct Customer{
    string cname, caddress, cpassword, cemail;
    long long int cphone;
};

//Functions declaration.
void Menu();
void Admin();
void customer();
void Complains();
void Additem();
void order( string customername);
void Deleteaccount();
void Payment(int Total_Bill);
void Receipt(string items[], int quantities[], int prices[], int count, int Total_Bill, string& customername);

int main(){

    Menu();

    return 0;
}

//Manager functionalities.
void Admin() {
    ifstream manager("manager.txt");
    if (!manager) {
        cout << "\033[91mError opening manager file.\033[0m\n";
        return;
    }

    // Read the manager's credentials from the file
    string storedName, storedPassword;
    manager >> storedName;
    manager >> storedPassword;
    manager.close();

    Manager man;

    cout << "\033[1;32mManager Portal\033[0m\n";
    cout << "\033[1;32mEnter your username: \033[0m";
    cin.ignore();
    getline(cin, man.name);

    cout << "\033[1;32mEnter your ID:\033[30m ";
    cin >> man.password;
    cout << "\033[0m";

    // Validate the credentials
    if (man.name == storedName && man.password == storedPassword) {
        int choice, quantity, price, total;
        string item, date, comp;

        do {
            cout << "\n\033[1;33mWelcome Back, " << man.name << "!\033[0m\n";
            cout << "\033[1;36m1. See stocks.\n";
            cout << "2. See revenue.\n";
            cout << "3. See order complaints.\n";
            cout << "4. See customer's information.\n";
            cout << "5. Back to main menu.\n";
            cout << "6. Update your password.\n";
            cout << "7. Add an item.\n";
            cout << "8. Exit.\033[0m\n";
            cout << "\033[1;32mEnter your choice: \033[0m";
            cin >> choice;

            switch (choice) {
                case 1: {
                    cout << "\033[1;36mStocks:\033[0m\n";
                    ifstream stock("stock.txt");
                    if (!stock) {
                        cout << "\033[91mError opening stock file.\033[0m\n";
                        break;
                    }
                    while (stock >> item >> quantity) {
                        cout << "\033[1;35mItem: \033[0m" << item << " | \033[1;35mQuantity: \033[0m" << quantity << "\n";
                    }
                    stock.close();
                    break;
                }
                case 2: {
                    cout << "\033[1;36mRevenue:\033[0m\n";
                    ifstream revenue("revenue.txt");
                    if (!revenue) {
                        cout << "\033[91mError opening revenue file.\033[0m\n";
                        break;
                    }
                    else{
                    string line;

                    while (getline(revenue,line)) {

                        stringstream ss(line);
                        string Item, Price, Quantity, Total;
                        ss >> Item >> Price >> Quantity >> Total;
                        cout << "\033[1;35mItem: \033[0m" << Item << " | \033[1;35mQuantity: \033[0m" << Quantity
                             << " | \033[1;35mPrice: \033[0m" << Price << " | \033[1;35mTotal: \033[0m" << Total << endl;
                    }
                    revenue.close();
                    break;
                    }
                }
                case 3: {
                    cout << "\033[1;36mComplaints:\033[0m\n";
                    ifstream complain("complains.txt");
                    if (!complain) {
                        cout << "\033[91mError opening complaints file.\033[0m\n";
                        break;
                    }
                    string complaint;
                    while (getline(complain, complaint)) {
                        cout << complaint << "\n";
                    }
                    complain.close();
                    break;
                }
                case 4: {
                    Customer c;
                    cout << "\033[1;36mCustomer's Information:\033[0m\n";
                    ifstream customer("customer.txt");
                    
                    if (!customer) {
                        cout << "\033[91mError opening file.\033[0m\n";
                        return;
                    } else {
                        string line;
                        while (getline(customer, line)) {
                    
                            stringstream ss(line);
                            ss >> c.cname >> c.cphone >> c.caddress >> c.cemail;
                    
                            if (!ss.fail()) {
                                cout << "\033[1;32mName: \033[0m" << c.cname 
                                     << "\033[1;32m\nPhone: \033[0m" << c.cphone 
                                     << "\033[1;32m\nAddress: \033[0m" << c.caddress 
                                     << "\033[1;32m\nEmail: \033[0m" << c.cemail << endl;
                                cout << endl;
                            } else {
                                cout << line << endl;
                            }
                        }
                    }
                    customer.close();
                    break;
                }
                case 5:
                    Menu();
                    return;
                case 6:{
                    cout << "\033[1;32mEnter your new password: \033[30m";
                    string newpass;
                    cin >> newpass;
                    cout << "\033[1;32mConfirm your new password: \033[30m";
                    string confirm;
                    cin >> confirm;
                    cout << "\033[0m";

                    if (newpass == confirm) {
                        ofstream update("manager.txt");

                        if (!update) {
                            cout << "\033[91mError opening file.\033[0m\n";
                            return;
                        }
                        else{
                            update << man.name << " " << newpass;
                            cout << "\033[1;32mUpdated successfully!\033[0m\n";
                            update.close();
                            Admin();
                        }
                    }
                    else{
                        cout << "\033[91mPassword not matched!Login again to change your password.\033[0m";
                    }
                    

                    break;
                }
                case 7:
                    Additem();
                    break;
                case 8:
                    cout <<"\033[1;34mThanks for visiting!\033[0m\n";
                    return;
                default:
                    cout <<"\033[1;91mInvalid choice. Try again.\033[0m\n";
            }
        } while (choice != 6);
    } else {
        cout << "\033[91mInvalid name or password. Try again.\033[0m\n";
        Admin();
    }
}

//Customer functionalities.
void customer() {
    int choice;
    bool check = false;
    do{
    cout << "\n\033[1;34mCustomer Portal\033[0m\n";
    cout << "\033[1;36m1. Register\n";
    cout << "2. Login\n";
    cout << "3. Back to Main Menu\n";
    cout << "4. Exit\033[0m\n";
    cout << "\033[1;32mEnter your choice: \033[0m";
    cin >> choice;
    

    switch (choice) {
    case 1: {
        ofstream customeraccount("customeraccounts.txt", ios::app);
        ofstream customerdetails("customer.txt", ios::app);

        Customer c;

        cin.ignore();
        cout << "\033[1;32mEnter your name: \033[0m";
        getline(cin, c.cname);

        cout << "\033[1;32mEnter your phone number: \033[0m";
        cin >> c.cphone;
        cin.ignore();

        cout << "\033[1;32mEnter your address: \033[0m";
        getline(cin, c.caddress);

        cout << "\033[1;32mEnter your email: \033[0m";
        getline(cin, c.cemail);

        cout << "\033[1;32mSet a password[digits]: \033[30m";
        cin >> c.cpassword;
        cout << "\033[0m";

        customerdetails << endl << c.cname << "  " << c.cphone << "  " << c.caddress << "  " << c.cemail;
        c.cname.erase(remove(c.cname.begin(), c.cname.end(), ' '), c.cname.end());
        customeraccount << endl << c.cname << "  " << c.cpassword;
        cout << "\033[1;32mRegistration successful!\033[0m\n";

        customeraccount.close();
        customerdetails.close();

        customer();

        break;
    }

    case 2: {
        ifstream customeraccount("customeraccounts.txt");
        if (!customeraccount) {
            cout << "\033[91mError opening file.\033[0m\n";
            return;
        }
        
        Customer c;
        string name, password;
        bool found = false; 

        cin.ignore(); // Clear the input buffer.
        cout << "\033[1;32mEnter your username: \033[0m";
        getline(cin, name);
        cout << "\033[1;32mEnter your password: \033[30m";
        getline(cin, password); 
        cout << "\033[0m";

        while (customeraccount >> c.cname >> c.cpassword) {
        
            // Check for matching username and password.
            if (name == c.cname && password == c.cpassword) {
                found = true;
                check = true;
                cout << "\033[1;32mLogin successful!\033[0m\n";
                cout << "\033[1;34mWelcome, " << c.cname << "!\033[0m\n";
                cout << "\033[1;36m1. Order items.\n";
                cout << "2. Delete Account.\n";
                cout << "3. Have a complain?\n";
                cout << "4. Back to main menu.\n";
                cout << "5.Exit\033[0m\n";
                cout << "\033[1;32mEnter your choice: \033[0m";
                int choice;
                cin >> choice;

                switch (choice) {
                    case 1:{
                        
                        order( c.cname);
                        break;
                    }
                    case 2:
                        Deleteaccount();
                        break;
                    case 3:
                        Complains();
                        break;
                    case 4:
                        Menu();
                        break;
                    case 5:{
                        cout << "\033[36mThanks for visiting...\033[0m\n";
                        return;
                        break;
                    }
                    default:
                    cout << "\033[91mInvalid Option!\033[0m";
                }    
                        
            }
        }

        if(!found){
            cout << "\033[91mInvalid username or password.\033[0m\n";
        }

        customeraccount.close();
        break;
    }
    case 3:
        Menu();
        break;
    case 4:{
        cout << "\033[34mThankyou For Visiting...\033[0m";
        return;
        break;
    }
    default:
        cout << "\033[91mInvalid choice. TRY AGAIN.\033[0m\n";
        customer();
    }
    }while(!check || choice == 4);
    
}

//This function allows the manager to add an item to the menu.
void Additem(){
    string item;
    int price;

    cout << "\033[1;36mEnter name of item you want to add. \033[0m" << endl;
    cin.ignore();
    getline(cin,item);

    cout << "\033[1;36mEnter the price of the item. \033[0m" << endl;
    cin >> price;

    ofstream add("price.txt", ios::app);
    if (!add) {
        cout << "Error!" << endl;
        return;
    }

    add << "\n" << item << ", " << price << "\n" << endl;

    cout << "\033[1;35mItem successfully added to menu. \033[0m" << endl;

    add.close();
}

//This function allows the customer to order items from the menu.
void order( string customername) {
    ifstream menu("price.txt");
    if (!menu) {
        cout << "\033[91mError opening menu file!\033[0m" << endl;
        return;
    }

    // Load menu into arrays
    string menuItems[100];
    int menuPrices[100];
    int menuCount = 0;

    string line;
    while (getline(menu, line)) {
        istringstream iss(line);
        string item;
        int price;
        getline(iss, item, ',');
        iss >> price;

        menuItems[menuCount] = item;
        menuPrices[menuCount] = price;
        menuCount++;
    }
    menu.close();

    // Display the menu
    cout << "\n\033[1;36mAvailable Menu:\033[0m\n";
    for (int i = 0; i < menuCount; i++) {
        cout << "\033[1;35mItem: \033[0m" << menuItems[i]
             << " | \033[1;35mPrice: \033[0m" << menuPrices[i] << endl;
    }

    // Ordering process
    string items[100];
    int quantities[100];
    int prices[100];
    int count = 0;
    int Total_Bill = 0;
    char choice;

    do {
        cout << "\n\033[1;32mEnter the name of the product you want to order: \033[0m";
        cin.ignore(); // Clear the input buffer
        getline(cin, items[count]);

        cout << "\033[1;32mEnter your desired quantity: \033[0m";
        cin >> quantities[count];

        // Search for the item in the menu
        bool found = false;
        for (int i = 0; i < menuCount; i++) {
            if (menuItems[i] == items[count]) {
                prices[count] = menuPrices[i];
                Total_Bill += prices[count] * quantities[count];
                found = true;
                break;
            }

        }

        if (!found) {
            cout << "\033[91mItem not found in the menu.\033[0m" << endl;
            count--;
            break;
        } else {
            cout << "\033[1;32mItem added to your order.\033[0m" << endl;
            count++;
        }

        cout << "\033[1;36mPress Y if you want to order anything else. Press N to checkout: \033[0m";
        cin >> choice;
    } while (choice == 'Y' || choice == 'y');

    // Display the final bill
    cout << "\n\033[1;36mYour Order Summary:\033[0m\n";
    for (int i = 0; i < count; i++) {
        cout << "\033[1;35mItem: \033[0m" << items[i]
             << " | \033[1;35mQuantity: \033[0m" << quantities[i]
             << " | \033[1;35mPrice: \033[0m" << prices[i]
             << " | \033[1;35mSubtotal: \033[0m" << (prices[i] * quantities[i]) << endl;
    }
    cout << "\n\033[1;32mTotal Bill: \033[0m" << Total_Bill << endl;

    Payment(Total_Bill); 

    Receipt(items, quantities, prices, count, Total_Bill, customername);
    
}

//This function allows the customer to delete their account.
void Deleteaccount() {
    string username, password;
    cout << "Enter username:" << endl;
    cin >> username;
    cout << "Enter password:" << endl;
    cin >> password;

    ifstream del("customeraccounts.txt");
    ofstream rewrite("temp.txt");
    bool accountDeleted = false;

    if (!del || !rewrite) {
        cout << "Error opening file!" << endl;
        return;
    }

    string file_user, file_password;

    while (del >> file_user >> file_password) {
        if (file_user == username && file_password == password) {
            accountDeleted = true;
        } else {
            rewrite << file_user << " " << file_password << endl;
        }
    }

    del.close();
    rewrite.close();

    if (accountDeleted) {
        // Overwrite the original file with the updated content
        ifstream tempFile("temp.txt");
        ofstream originalFile("customeraccounts.txt");

        if (!tempFile || !originalFile) {
            cout << "Error opening file!" << endl;
            return;
        }

        originalFile << tempFile.rdbuf();

        tempFile.close();
        originalFile.close();

        // Remove the temporary file
        remove("temp.txt");

        cout << "Account deleted successfully!" << endl;
    } else {
        cout << "Account not found!" << endl;
        remove("temp.txt");
    }
}

//This function allows the customer to register their complaints.
void Complains() {
    ofstream comp("complains.txt" , ios::app);        //Writing to file.
    string x , y;
    cout << "\033[1;36mEnter your name: \033[0m" << endl;
    cin.ignore();
    getline(cin,y);
    cout << "\033[1;36mEnter your complain: \033[0m" << endl;
    cin.ignore();
    getline(cin,x);
    

    comp << y << ":\n" << x << endl;
    comp.close();
    
    cout << "\033[1;32mYour complaint has been registered successfully.\n We will get back to you soon.\033[0m" << endl;
}

//This function generates the receipt for the customer.
void Receipt(string items[], int quantities[], int prices[], int count, int Total_Bill, string& customername) {
    cout << "\033[1;32m                 Receipt                           " << endl;
    cout << "Customer Name:                              \033[91m" << customername << "\033[0m" << endl;
    cout << "-------------------------------------------------------------" << endl;
    cout << "\033[1;32mItems\t\tQuantity\t\tPrice\t\tTotal\033[0m" << endl;
    cout << "-------------------------------------------------------------" << endl;

    for (int i = 0; i < count; i++) {   //Detail of each item ordered.
        cout << "\033[1;36m" << items[i] << "\t\t" << quantities[i] << "\t\t" << prices[i] << "\t\t" << (prices[i] * quantities[i]) << "\033[0m" << endl;
    }

    cout << "-------------------------------------------------------------" << endl;   //Print total bill.
    cout << "\033[1;32mTotal Bill : " << "\t\t" << Total_Bill << endl;
    cout << "Discount: " << "\t\t" << 0 << endl;
    Total_Bill = Total_Bill - 0;
    cout << "SubTotal: " << "\t\t" << Total_Bill << endl;
    cout << "\033[0m" << "\033[1;32mThankyou for shopping with us.\033[0m\n" << endl;
    ofstream revenue("revenue.txt",ios::app);

    for(int i = 0; i < count; i++){
        revenue << endl << items[i] << " " << quantities[i] << " " << prices[i] << " " << (prices[i] * quantities[i]);
    }
    revenue.close();
}

//This function allows the customer to make payment.
void Payment(int Total_Bill) {
    int payment, account, pin;
    cout << "\033[1;32mEnter your payment method: \033[0m" << endl;
    cout << "\033[35m1. Cash" << endl;
    cout << "2. Card\033[0m" << endl;
    cin >> payment;

    if (payment == 1) {       //Cash process.
        cout << "\033[1;36mYour total bill is " << Total_Bill << " only." << endl;
        cout << "Payment successful.\033[0m" << endl;
        cout << "\033[36mThank You!\033[0m" << endl;
    }
    else if (payment == 2) {        //Card process.
        cout << "\033[1;36mYour total bill is \033[91m" << Total_Bill << " \033[1;36monly.\033[0m" << endl;
        cout << "\033[1;32mEnter your account number. (10 digits): ";
        cin >> account;
        cout << "Enter your PIN. (4 digits): ";
        cin >> pin;
        cout << "Payment successful.\033[36m" << endl;
        cout << "Thank You!\033[0m" << endl;
    }
    else {
        cout << "\033[91mInvalid Option!\033[0m" << endl;
    }
}

//This function displays the main menu and allows the user to choose between manager and customer functionalities.
void Menu(){
    int n;

    cout<<"\033[1;34m............ Java House Cafe............\n";
    cout << "Welcome to the Java House Cafe Management System!\033[0m\n";
    cout<<"\033[1;36mEnter 1 if you are a manager:\n";
    cout<<"Enter 2 if you are a customer:\n";
    cout<<"Enter 3 if you want to exit:\033[0m\n";
    cout<< "\033[1;32mEnter your choice: \033[0m";
    cin>>n;

    switch(n){
        case 1:
            Admin();
            break;

        case 2:
            customer();
            break;

        case 3:{
            cout<< "\033[34mThanks for visiting our Store...\033[0m";
            return;
            break;
        } 
        default:{
            cout<<"\033[31mWrong input no! Try Again.\033[0m\n";
            Menu();
        }
    }
}