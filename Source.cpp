#include <iostream>
#include<iomanip>
#include <fstream>
#include <string>
#include <cstdlib>
#include<ctime>
#include <cmath>
using namespace std;
int line, branch, position;
char ch;
char choice; // some global variables
int kitkat_pos;
string filename, operation, stationName;
struct Date {
    int day;
    int month;
    int year;
};
Date date = { 1,1,2025 };//default
struct sub_info
{
    int sub_cost[40] = { 0,0,0,0,150,200,250,300,310,365,425,600,3500,4000,4500,5000,220,290,415,470 };
    int sub_duration[10] = { 0,3,1,12,1 };
    int sub_trips[10] = { 0,180,60,730,60 };
    string sub_type_name[10] = { "smart_wallet" ,"scholar" ,"general_monthly" ,"general_yearly" ,"elderly_people" };
} sub; //sub details, mathyou part
struct user_sub {
    int real_balance = 0, tripsleft = 0;
    int zone_sub = 2;
    int act_day = 1, act_month = 1, act_year = 2025;
    int expiration_year = 2025, expiration_month = 1, expiration_day = 1;
}user1; //some of 1 user data


struct User {
    int ID;
    string name; //reducing
    string password;
    string subscribtiontype;
    string role;//Admins OR Users
    int balance;
    user_sub user1;
};
struct Ride
{
    string entrystation; //reducing
    string exitstation;
    Date ridedate;
    int fare = 0;
    int TotalStations = 0;
    int zone = 0;
    User currentuser;
    string alter;
    bool isalter = 0;

};


string line1[50], line2[50], line3_1[50], line3_2[50];
int count1, count2, count3_1, count3_2;
int prices[4];



int number_of_types = 5;
#define maxrides 1000
#define maxusers 1000
Ride rides[maxrides];
User admin;

User commuters[maxusers];
int ridecount = 0;
int commuterscount = 0;

int getValidInt(int min, int max);
Date getCurrentDate();
void load_subscription_types();
void save_subscription_types();
void load_users_from_file();
void save_users_to_file();
int find_user(const string& name, const string& password);
int find_user_for_admin(int id);
void create_account();
void log_out();
User log_in();
void update_profile(string name, string password, int user_index, string& sub_type, int& balance, int& real_balance, int& tripsleft, int& zone_sub, int current_year, int current_month, int current_day, int& act_year, int& act_month, int& act_day, int& expiration_year, int& expiration_month, int& expiration_day, int insert_id, string sub_type_name[10], int sub_duration[10], int sub_cost[40], int sub_trips[10]);
void admin_feature();
void checking_for_admin();
// up there for Khaled except update profile and getCurrentdate
void checkbalance(const User& user) {
    cout << "\n\n[Smart Wallet Balance] Current balance: " << user.balance << " LE\n";
cout <<"[Balance] Current balance: " << user.user1.real_balance << " LE\n";
}
void addFunds(User& user, int amount)
{
    while (true)
    {
        if (amount <= 0) {
            cout << "[Error] The amount must be greater than 0, try agian\n";
            cin >> amount;
        }
        else if (fmod(amount, 10) != 0) {
            cout << "[Error] The amount must be a multiple of 10. Please enter a valid amount, try agian\n";
            cin >> amount;
        }
        else if (user.balance + amount > 400) {
            cout << "[Error] The balance cannot exceed 400 LE. Your current balance is " << user.balance << " LE. Try again\n";
            cin >> amount;
        }
        else if (user.user1.real_balance < amount)
        {
            cout << "[Error] you don't have enough money , try again \n";
            cin >> amount;
        }
        else
        {
            user.balance += amount;
            user.user1.real_balance -= amount;
            cout << "[Success] Added " << amount << " LE to your Smart Wallet. New Smart Wallet balance: " << user.balance << " LE.\n" << "your balance :" << user.user1.real_balance;
            checkbalance(user);
            break;
        }
    }
}
bool cantStartTrip(const User& user, int fare) {
    if (user.subscribtiontype != "smart_wallet") {
        cout << "[Error] You are not using Smart Wallet.\n";
        return false;
    }
    else if (user.balance < fare) {
        cout << "[Error] Insufficient balance. Required: " << fare << " LE, Available: " << user.balance << " LE.\n";
        return false;
    }
    return true;
}
void deductFare(User& user, int fare) {
    if (cantStartTrip(user, fare)) {
        user.balance -= fare;
        cout << "[Ride Started] Fare of " << fare << " LE deducted. New balance: " << user.balance << " LE.\n";
        checkbalance(user);
    }
}
//up there , these 4 functions are kareem code

void renew_sub(string& sub_type, int& balance, int& tripsleft, int& zone_sub, int current_year, int current_month, int current_day, int& act_year, int& act_month, int& act_day, int& expiration_year, int& expiration_month, int& expiration_day, string sub_type_name[10], int sub_duration[10], int sub_cost[40], int sub_trips[10])
{
    int s = 0;
    for (int i = 0; i < 9; i++)
    {
        if (sub_type == sub_type_name[i])
        {
            s = i;
            break;
        }
    }
    int k = s * 4;
    if (balance - sub_cost[k + zone_sub - 1] >= 0)
    {
        act_day = date.day;
        act_month = date.month;
        act_year = date.year;
        expiration_month = date.month + sub_duration[k / 4];
        expiration_year = date.year;
        expiration_day = date.day;
        if (expiration_month > 12)
        {
            expiration_month = expiration_month - 12;
            expiration_year++;
        }
        if (expiration_month == 2)
        {
            if (expiration_year % 4 == 0 && expiration_day > 29)
            {
                expiration_day = 29;
            }
            else if (expiration_year % 4 != 0 && expiration_day > 28)
            {
                expiration_day = 28;
            }
        }
        else if (expiration_month == 4 || expiration_month == 6 || expiration_month == 9 || expiration_month == 11)
        {
            if (expiration_day == 31)
            {
                expiration_day = 30;
            }
        }
        cout << "~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n";
        cout << "your subscribtion got renewed at " << current_day << "/" << current_month << "/" << current_year << endl;
        cout << "your subscribtion will expire at " << expiration_day << "/" << expiration_month << "/" << expiration_year << endl;
        balance = balance - sub_cost[k + zone_sub - 1];
        cout << "you now have " << balance << " in your balance \n";
        tripsleft = sub_trips[k / 4];
        cout << "you now have " << tripsleft << " trips\n";
        cout << "~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n";


    }
    else
    {
        cout << "your subscribtion expired and you don't have money to renew it \n";
        tripsleft = 0;
    }
}
void forced_sub(User& user, string& sub_type, int& balance, int& real_balance, int& tripsleft, int& zone_sub, int current_year, int current_month, int current_day, int& act_year, int& act_month, int& act_day, int& expiration_year, int& expiration_month, int& expiration_day, string sub_type_name[10], int sub_duration[10], int sub_cost[40], int sub_trips[10])
{
    int sub_index = 0, sub_cost_indext = 0, max = 0;
    bool subbed = false;
    cout << endl << "choose your subscribtion : \n";
    for (int i = 0; i < 10; i++)
    {
        if (sub_type_name[i] == "")
        {
            max = i;
            break;
        }
        cout << i + 1 << ". " << sub.sub_type_name[i] << "\n";
    }
    cout << max + 1 << ". For changing balance\n";
    while (true) {
        cout << "=========================================================\n";
        cout << "Enter your choice: ";
        sub_index= getValidInt(1,max+1);
        sub_index = sub_index - 1;
        if (sub_index >= 0 && sub_index <= max)
        {
            sub_cost_indext = 4 * sub_index;
            if (sub_index == 0)
            {
                int x;
                cout << "enter the amount of money you want in your balance : ";
                while (true) {
                    cin >> x;
                    if (x <= real_balance)
                    {
                        addFunds(user, x);
                        subbed = true;
                    }
                    else
                    {
                        cout << "error , you don't have enough money\n";
                    }
                    tripsleft = 0;
                    zone_sub = 0;
                    act_day = current_day;
                    act_month = current_month;
                    act_year = current_year;
                    expiration_day = current_day;
                    expiration_month = current_month;
                    expiration_year = current_year + 1000;
                    sub_type = sub_type_name[sub_index];
                    if (subbed)
                    {
                        break;
                    }
                }

            }
            else if (sub_index == max)
            {
                cout << "enter the amount of money you want in your balance (positive and bigger than 10) : ";
                while (true) {
                    if (real_balance < 10)
                    {
                        cout << "error , enter a number which is 10 or bigger than 10 \n";
                        cin >> real_balance;
                    }
                    else
                    {
                        break;
                    }
                }
                cout << "you now have " << real_balance << " in your balance\n";
            }
            else if (sub_index != 0)
            {
                cout << "choose you zone, " << "1 for first zone " << sub_cost[sub_cost_indext] << ", 2 for second zone " << sub_cost[sub_cost_indext + 1] << ", 3 for third zone " << sub_cost[sub_cost_indext + 2] << ", 4 for fourth zone " << sub_cost[sub_cost_indext + 3] << " : ";
                cin >> zone_sub;
                while (true)
                    if (zone_sub < 4 && zone_sub > 0)
                    {
                        if (real_balance - sub_cost[sub_cost_indext + zone_sub - 1] >= 0)
                        {
                            real_balance = real_balance - sub_cost[sub_cost_indext + zone_sub - 1];
                            cout << "you now have " << real_balance << " in your balance \n";
                            tripsleft = sub_trips[sub_cost_indext / 4];
                            cout << "you now have " << tripsleft << " trips";
                            act_day = current_day;
                            act_month = current_month;
                            act_year = current_year;
                            expiration_month = current_month + sub_duration[sub_cost_indext / 4];
                            expiration_year = current_year;
                            expiration_day = current_day;
                            if (expiration_month > 12)
                            {
                                expiration_month = expiration_month - 12;
                                expiration_year++;
                            }
                            if (expiration_month == 2)
                            {
                                if (expiration_year % 4 == 0 && expiration_day > 29)
                                {
                                    expiration_day = 29;
                                }
                                else if (expiration_year % 4 != 0 && expiration_day > 28)
                                {
                                    expiration_day = 28;
                                }
                            }
                            else if (expiration_month == 4 || expiration_month == 6 || expiration_month == 9 || expiration_month == 11)
                            {
                                if (expiration_day == 31)
                                {
                                    expiration_day = 30;
                                }
                            }
                            balance = 0;
                            cout << "\n****************************\n";
                            cout << "you subscribed at " << current_day << "/" << current_month << "/" << current_year << endl;
                            cout << "your subscribtion will expire at " << expiration_day << "/" << expiration_month << "/" << expiration_year << endl;
                            cout << "****************************\n";
                            subbed = true;
                            break;
                        }
                        else
                        {
                            cout << "you don't have enough balance" << endl;
                            break;
                        }
                    }
                    else
                    {
                        cout << "error , enter the right zone \n";
                        cin >> zone_sub;
                    }
            }
            sub_type = sub_type_name[sub_index];
        }
        else
        {
            cout << "error, invalid option \n";
        }
        if (subbed)
        {
            break;
        }
    }
    sub_type = sub_type_name[sub_index];
}
void checksub(User& user, string& sub_type, int& balance, int& real_balance, int& tripsleft, int& zone_sub, int current_year, int current_month, int current_day, int& act_year, int& act_month, int& act_day, int& expiration_year, int& expiration_month, int& expiration_day, int insert_id, string sub_type_name[10], int sub_duration[10], int sub_cost[40], int sub_trips[10])
{

    if (current_year >= expiration_year && current_month >= expiration_month && current_day >= expiration_day && sub_type != "smart_wallet")
    {
        int z = find_user_for_admin(insert_id);
        renew_sub(commuters[z].subscribtiontype, commuters[z].user1.real_balance, commuters[z].user1.tripsleft, commuters[z].user1.zone_sub, date.year, date.month, date.day, commuters[z].user1.act_year, commuters[z].user1.act_month, commuters[z].user1.act_day, commuters[z].user1.expiration_year, commuters[z].user1.expiration_month, commuters[z].user1.expiration_day, sub_type_name, sub_duration, sub_cost, sub_trips);
    }
    else if (tripsleft == 0 && sub_type != "smart_wallet")
    {
        cout << "your trips has ended, please subscribe again\n";
        forced_sub(user, sub_type, balance, real_balance, tripsleft, zone_sub, current_year, current_month, current_day, act_year, act_month, act_day, expiration_year, expiration_month, expiration_day, sub_type_name, sub_duration, sub_cost, sub_trips);
    }
    else
    {
        int num1, num2;
        cout << "your current subscribtion type is ";
        if (sub_type == "smart_wallet")
        {
            cout << "smart wallet\n";
            checkbalance(user);

        }
        else
        {

            cout << sub_type;
            cout << " you subscribed at " << act_day << "/" << act_month << "/" << act_year;
            cout << " and it will end at " << expiration_day << "/" << expiration_month << "/" << expiration_year << endl;
            cout << "you currently have " << tripsleft << " trips left \n ";
        }
    }

}
void subconsumbtion(User& user, int& zone_sub, int& tripsleft, int& zone, string& sub_type, int& balance, string sub_type_name[10], int ticket_cost)
{
    if (sub_type == "smart_wallet")
    {
        deductFare(user, ticket_cost);
    }
    else
    {
        if (zone <= zone_sub)
        {
            if (tripsleft != 0)
            {
                tripsleft--;
                cout << "you now have " << tripsleft << " tripsleft \n";
            }
        }
        else
        {
            cout << "your subscribtion doesn't support this zone \n";
        }
    }

}
void output_sub_data(string sub_type_name[10], int sub_duration[10], int sub_cost[40], int sub_trips[10])
{
    ofstream out_file;

    out_file.open("sub_duration.txt");
    for (int i = 0; i < 10; i++)
    {
        out_file << sub_duration[i] << endl;
    }
    out_file.close();

    out_file.open("sub_trips.txt");
    for (int i = 0; i < 10; i++)
    {
        out_file << sub_trips[i] << endl;
    }
    out_file.close();

    out_file.open("sub_cost.txt");
    for (int i = 0; i < 40; i++)
    {
        out_file << sub_cost[i] << endl;
    }
    out_file.close();

    out_file.open("sub_type_name.txt");
    for (int i = 0; i < 10; i++)
    {
        out_file << sub_type_name[i] << endl;
    }
    out_file.close();
}
void input_sub_data(string sub_type_name[10], int sub_duration[10], int sub_cost[40], int sub_trips[10])
{
    int x;
    string y;
    ifstream in_file;
    in_file.open("sub_duration.txt");
    for (int i = 0; i < 10; i++)
    {
        in_file >> x;
        if (x == 0 && i > 0)
        {
            break;
        }
        else
        {
            sub_duration[i] = x;
        }
    }
    in_file.close();

    in_file.open("sub_trips.txt");
    for (int i = 0; i < 10; i++)
    {
        in_file >> x;
        if (x == 0 && i > 0)
        {
            break;
        }
        else
        {
            sub_trips[i] = x;
        }
    }
    in_file.close();

    in_file.open("sub_cost.txt");
    for (int i = 0; i < 40; i++)
    {
        in_file >> x;
        if (x == 0 && i > 3)
        {
            break;
        }
        else
        {
            sub_cost[i] = x;
        }
    }
    in_file.close();

    in_file.open("sub_type_name.txt");
    for (int i = 0; i < 10; i++)
    {
        getline(in_file, y);
        if (y == "" && i > 0)
        {
            break;
        }
        else
        {
            sub_type_name[i] = y;
        }
    }
    in_file.close();
}

void loadpricesfromfile();
void readPrices(int p[]);
void editPrice();
void savepricestofile();

void addStation(const string& fileName, const string& newStation, int position);
void removeStation(const string& filename, int position);
void add();
void remove();
void edit();
void savelinestofile();
void printRow(const char label[], int count, int total)
{
    double percent = (total == 0) ? 0 : (100.0 * count / total);
    cout << "| " << setw(25) << left << label
        << " | " << setw(6) << right << count
        << " | " << setw(7) << fixed << setprecision(3) << percent << "% |" << endl;
}
void getsubscriptionstats() {
    int scholar = 0, generalmonthly = 0, generalyearly = 0, elderypeople = 0, smartwallet = 0, othertypes = 0;
    for (int i = 0; i < commuterscount; i++) {
        if (commuters[i].subscribtiontype == "smart_wallet")
            smartwallet++;
        else if (commuters[i].subscribtiontype == "scholar")
            scholar++;
        else if (commuters[i].subscribtiontype == "general_monthly")
            generalmonthly++;
        else if (commuters[i].subscribtiontype == "general_yearly")
            generalyearly++;
        else if (commuters[i].subscribtiontype == "elderly_people")
            elderypeople++;
        else
            othertypes++;
    }

    int total = scholar + generalmonthly + generalyearly + smartwallet + elderypeople + othertypes;

    cout << "\n+---------------------------+--------+----------+" << endl;
    cout << "| Subscription Type         | Users  | Percent  |" << endl;
    cout << "+---------------------------+--------+----------+" << endl;




    printRow("Scholar Pass", scholar, total);
    printRow("General Monthly Pass", generalmonthly, total);
    printRow("General Yearly Pass", generalyearly, total);
    printRow("Smart Wallet", smartwallet, total);
    printRow("Elderly People", elderypeople, total);
    printRow("Other Types", othertypes, total);

    cout << "+---------------------------+--------+----------+" << endl;
    cout << "| " << setw(25) << left << "Total"
        << " | " << setw(6) << right << total
        << " | " << setw(7) << "100.000% |" << endl;
    cout << "+---------------------------+--------+----------+" << endl;

}
void generatezonereport()
{
    int zone1 = 0, zone2 = 0, zone3 = 0, zone4 = 0;

    for (int i = 0; i < ridecount; i++) {
        if (rides[i].TotalStations >= 1 && rides[i].TotalStations <= 9)
            zone1++;
        else if (rides[i].TotalStations >= 10 && rides[i].TotalStations <= 16)
            zone2++;
        else if (rides[i].TotalStations >= 17 && rides[i].TotalStations <= 23)
            zone3++;
        else if (rides[i].TotalStations >= 24)
            zone4++;
    }

    int totalRides = zone1 + zone2 + zone3 + zone4;

    // Print table header
    cout << "\n+---------------------------+--------+----------+" << endl;
    cout << "| Zone                      |  Count |  Percent |" << endl;
    cout << "+---------------------------+--------+----------+" << endl;

    // Print data rows
    printRow("Zone 1 (1-9 stations)", zone1, totalRides);
    printRow("Zone 2 (10-16 stations)", zone2, totalRides);
    printRow("Zone 3 (17-23 stations)", zone3, totalRides);
    printRow("Zone 4 (24+ stations)", zone4, totalRides);

    // Footer and total
    cout << "+---------------------------+--------+----------+" << endl;
    cout << "| Total Rides               | " << setw(6) << right << totalRides << " | 100.000% |" << endl;
    cout << "+---------------------------+--------+----------+" << endl;
}
void gettopusersbyrides() {
    int ids[maxusers];
    int counts[maxusers];

    for (int i = 0; i < commuterscount; i++) {
        ids[i] = commuters[i].ID;
        counts[i] = 0;
    }

    for (int i = 0; i < ridecount; i++) {
        int id = rides[i].currentuser.ID;
        for (int j = 0; j < commuterscount; j++) {
            if (ids[j] == id) {
                counts[j]++;
                break;
            }
        }
    }

    for (int i = 0; i < commuterscount - 1; i++) {
        for (int j = 0; j < commuterscount - i - 1; j++) {
            if (counts[j] < counts[j + 1]) {
                int tempCount = counts[j];
                counts[j] = counts[j + 1];
                counts[j + 1] = tempCount;

                int tempID = ids[j];
                ids[j] = ids[j + 1];
                ids[j + 1] = tempID;
            }
        }
    }

    cout << "+------+----------+-----------------------------+--------+" << endl;
    cout << "| No.  | ID       | Name                        | Rides  |" << endl;
    cout << "+------+----------+-----------------------------+--------+" << endl;

    for (int i = 0; i < 5 && i < commuterscount; i++) {
        int nameIndex = -1;
        for (int j = 0; j < commuterscount; j++) {
            if (commuters[j].ID == ids[i]) {
                nameIndex = j;
                break;
            }
        }

        cout << "| " << setw(4) << right << (i + 1) << " | "
            << setw(8) << right << ids[i] << " | "
            << setw(27) << left << commuters[nameIndex].name << " | "
            << setw(6) << right << counts[i] << " |" << endl;
    }

    cout << "+------+----------+-----------------------------+--------+" << endl;
}
void show_all_reports()
{
    cout << "\n===============Subscribtion report===============\n\n";
    getsubscriptionstats();
    cout << "\n===================zone report===================\n\n";
    generatezonereport();
    cout << "\n==================users report===================\n\n";
    gettopusersbyrides();
}
void special_admin_capabilities()
{
    int ad_choice;
    cout << "\n====================Admin Special Capabilites(reports)====================\n";
    cout << "1. Subscribtion report\n2. Zone reports\n3. users report (top usage)\n4. All of the above\n";
    cout << "===============================\nEnter your choice : ";
    cin >> ad_choice;
    if (ad_choice == 1)
        getsubscriptionstats();
    else if (ad_choice == 2)
        generatezonereport();
    else if (ad_choice == 3)
        gettopusersbyrides();
    else if (ad_choice == 4)
        show_all_reports();
    else
    {
        cout << "invalid option\n";
        admin_feature();
    }

}
void search(string FirstLine[], int fcount, string LastLine[], int lcount, int& sstation1, int& sstation2, string sta);
int search(string line[], int count, string sta);
void loadlinesfromfile();
Ride TotalStations();
void loadRidesFromFile();
void addRideToMemmory(User u, Ride r, Date d);
void RideHistory(User u);
void SystemRideLogs();
void saveUsersRidesToFile();

int main()

{
    commuterscount = 0;
    int z = 0, insert_id = 0;

    date = getCurrentDate();

    admin.name = "Admin";
    admin.password = "Admin@2025";
    cout << "\t\t\t\t\t\t Welcome to Cairo ride Transportation application\n\t\t\t\t\t\t\t we hope you have a good time \n\n";
    input_sub_data(sub.sub_type_name, sub.sub_duration, sub.sub_cost, sub.sub_trips);
    loadpricesfromfile();
    loadlinesfromfile();
    loadRidesFromFile();
    load_users_from_file();
    load_subscription_types();
    int role_choice;
    int user_option;

    cout << "Choose role\n1. User\n2. Admin\n";
    while (!(cin >> role_choice))
    {
        cout << "Invalid input\nChoose role\n1. User\n2. Admin\n";
        cin.clear();
        cin.ignore(1000, '\n');
    }
    if (role_choice == 1)
    {
        cout << "Choose option:\n1. Create Account\n2. Log In\n";
        cin >> user_option;
        if (cin.fail())
        {
            cin.clear();
            cin.ignore();
            cout << "Invalid Value.Try again!\n";
        }
        else if (user_option == 1)
        {
            create_account();
            log_in();

        }
        else if (user_option == 2)
        {
            log_in();
        }

    }

    else if (role_choice == 2)
        checking_for_admin();
    else
    {
        cout << "invalid input \n";
        log_out();
    }


    return 0;
}

Date getCurrentDate() {
    time_t now;
    struct tm nowLocal;
    now = time(NULL);
    localtime_s(&nowLocal, &now);
    Date d;
    d.day = nowLocal.tm_mday;
    d.month = nowLocal.tm_mon + 1;
    d.year = nowLocal.tm_year + 1900;
    return d;
}

void load_subscription_types() {
    ifstream inFile("subscription_types.txt");
    if (!inFile.is_open()) {
        return;
    }
    number_of_types = 0;
    while (getline(inFile, sub.sub_type_name[number_of_types]) && number_of_types < 10) {
        number_of_types++;
    }
    inFile.close();
}
void save_subscription_types() {
    ofstream outFile("subscription_types.txt");
    for (int i = 0; i < number_of_types; i++) {
        outFile << sub.sub_type_name[i] << "\n";
    }
    outFile.close();
}
void load_users_from_file() {
    ifstream inFile("users_data2.txt");
    if (!inFile.is_open()) {
        return;
    }
    commuterscount = 0;
    string line;
    while (getline(inFile, line) && commuterscount < maxusers) {
        User new_user;
        getline(inFile, new_user.name);
        getline(inFile, line);
        inFile >> new_user.ID;
        inFile.ignore();
        getline(inFile, line);
        getline(inFile, new_user.subscribtiontype);
        getline(inFile, line);
        getline(inFile, new_user.password);
        getline(inFile, line);
        inFile >> new_user.balance;
        inFile >> new_user.user1.real_balance >> new_user.user1.tripsleft >> new_user.user1.zone_sub >> new_user.user1.act_day >> new_user.user1.act_month >> new_user.user1.act_year >> new_user.user1.expiration_day >> new_user.user1.expiration_month >> new_user.user1.expiration_year;
        inFile.ignore();
        commuters[commuterscount++] = new_user;
    }

    inFile.close();
}
void save_users_to_file()
{
    ofstream outFile("users_data2.txt");
    for (int i = 0; i < commuterscount; i++)
    {
        outFile << "Name:\n" << commuters[i].name << "\n";
        outFile << "ID:\n" << commuters[i].ID << "\n";
        outFile << "Type:\n" << commuters[i].subscribtiontype << "\n";
        outFile << "Password:\n" << commuters[i].password << "\n";
        outFile << "Balance:\n" << commuters[i].balance << "\n";
        outFile << commuters[i].user1.real_balance << endl << commuters[i].user1.tripsleft << endl << commuters[i].user1.zone_sub << endl << commuters[i].user1.act_day << endl << commuters[i].user1.act_month << endl << commuters[i].user1.act_year << endl << commuters[i].user1.expiration_day << endl << commuters[i].user1.expiration_month << endl << commuters[i].user1.expiration_year << endl;
    }
    outFile.close();
}
void RideHistory(User u) {

    cout << "*\n\n";
    bool found = 0;

    cout << "User informations" << endl;
    cout << "Name:           " << u.name << endl;
    cout << "ID:             " << u.ID << endl;
    cout << "Current Type:   " << u.subscribtiontype << endl;

    cout << "+---------------------+---------------------+---------------------+---------------------+---------------------+---------------------+" << endl;
    cout << "| Date                | Entry Station       | No of Stations      | Exit Station        | Fare / Rem. Rides   | Subscription        |" << endl;
    cout << "+---------------------+---------------------+---------------------+---------------------+---------------------+---------------------+" << endl;

    for (int i = 0; i < ridecount; i++)
    {
        if (rides[i].currentuser.ID == u.ID)
        {
            found = 1;
            string dateStr = to_string(rides[i].ridedate.day) + "/" +
                to_string(rides[i].ridedate.month) + "/" +
                to_string(rides[i].ridedate.year);

            cout << "| " << left << setw(20) << dateStr
                << "| " << left << setw(20) << rides[i].entrystation
                << "| " << left << setw(20) << rides[i].TotalStations
                << "| " << left << setw(20) << rides[i].exitstation
                << "| " << left << setw(20) << rides[i].fare
                << "| " << left << setw(20) << rides[i].currentuser.subscribtiontype
                << "|" << endl;

            cout << "+---------------------+---------------------+---------------------+---------------------+---------------------+---------------------+\n";
        }
    }

    if (found == 0) {
        cout << "\n\n\t\t\t\t\tthere is no rides have been done yet!!\n";
        cout << "\t\t\t\t\t\t\tTry next Time!!\n\n";
    }
}
int find_user(string name, string password, int id)
{
    for (int i = 0; i < commuterscount; i++)
    {
        if (commuters[i].name == name && commuters[i].password == password && commuters[i].ID)
        {
            return i;
        }
    }
    return -1;
}
int find_user_for_admin(int id)
{
    for (int i = 0; i < commuterscount; i++)
    {
        if (commuters[i].ID == id)
            return i;
    }
    return -1;
}

void create_account()
{
    User new_user;
    if (commuterscount >= maxusers)
    {
        cout << "Cannot create more users. Limit reached.\n";
        return;
    }
    int z;
    cout << "Enter your name:\n> ";
    cin.ignore();
    getline(cin, new_user.name);
    cout << "Enter your password:\n> ";
    getline(cin, new_user.password);
    cout << "Enter the amount of money you have (positive only and 10 at least) : \n";
    new_user.user1.real_balance = 0;
    new_user.balance = 0;
    new_user.ID = 1 + commuterscount;
    cin >> new_user.user1.real_balance;
    while (true) {
        if (new_user.user1.real_balance < 10)
        {
            cout << "error , enter a number which is 10 or bigger than 10 \n";
            cin >> new_user.user1.real_balance;
        }
        else
        {
            break;
        }
    }
    commuters[commuterscount++] = new_user;
    z = find_user_for_admin(new_user.ID);
    forced_sub(commuters[z], commuters[z].subscribtiontype, commuters[z].balance, commuters[z].user1.real_balance, commuters[z].user1.tripsleft, commuters[z].user1.zone_sub, date.year, date.month, date.day, commuters[z].user1.act_year, commuters[z].user1.act_month, commuters[z].user1.act_day, commuters[z].user1.expiration_year, commuters[z].user1.expiration_month, commuters[z].user1.expiration_day, sub.sub_type_name, sub.sub_duration, sub.sub_cost, sub.sub_trips);
    save_users_to_file();
    cout << "Account created successfully.\nAnd your ID number is: " << new_user.ID << "\n";
}
void log_out()
{
    cout << "Logget out successfully.\n";

    int role_choice;
    int user_option;
    while (true)
    {
        cout << "Choose role\n1. User\n2. Admin\n3. exit\n";
        while (!(cin >> role_choice))
        {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Invalid Value.Enter again!\n";
        }
        if (role_choice == 1)
        {
            cout << "Choose option:\n1. Create Account\n2. Log In\n";
            while (!(cin >> user_option))
            {
                cin.clear();
                cin.ignore(1000, '\n');
                cout << "Invalid Value.Enter again!\n";
            }
            if (user_option == 1)
            {
                create_account();
                cout << "\n======================= Information Verification =======================\n";
                log_in();

            }
            else if (user_option == 2)
            {
                log_in();
            }
            else
            {
                cout << "Invalid role.\n";
            }
        }
        else if (role_choice == 2)
        {
            checking_for_admin();
        }
        else if (role_choice == 3)
        {
            cout << "Exiting .....\n";
            savepricestofile();
            savelinestofile();
            saveUsersRidesToFile();
            saveUsersRidesToFile();
            save_subscription_types();
            save_users_to_file();
            cout << "Saving Files Done! \n";
            quick_exit(0);
        }
        else
        {
            cout << "Invalid option.\n";
        }
    }
}
void loadRidesFromFile() {
    string filename = "RecordsOfRides.txt";
    ifstream input;
    input.open(filename);
    if (input.is_open()) {
        while (input >> rides[ridecount].currentuser.ID) {
            if (ridecount <= maxrides)
            {
                input.ignore();
                getline(input, rides[ridecount].currentuser.name);
                input >> rides[ridecount].ridedate.day
                    >> rides[ridecount].ridedate.month
                    >> rides[ridecount].ridedate.year;
                input.ignore();

                getline(input, rides[ridecount].entrystation);
                input >> rides[ridecount].TotalStations; input.ignore();
                getline(input, rides[ridecount].exitstation);

                input >> rides[ridecount].fare;
                input.ignore();
                input >> rides[ridecount].currentuser.subscribtiontype;
                input.ignore();
                input.ignore();


                ridecount++;
            }
            else {
                cout << "sorry !! we reach the maximum number of rides we can't do more\n";

            }
        }

        input.close();
    }
    else {
        cout << "Error opening file.\n";
    }
}
void addRideToMemmory(User u, Ride r, Date d) {

    if (u.subscribtiontype == "smart_wallet") {
        if (u.balance >= r.fare)
        {
            if (ridecount < maxrides) {
                rides[ridecount].currentuser.name = u.name;
                rides[ridecount].currentuser.ID = u.ID;
                rides[ridecount].currentuser.subscribtiontype = u.subscribtiontype;
                rides[ridecount].entrystation = r.entrystation;
                rides[ridecount].exitstation = r.exitstation;
                rides[ridecount].ridedate = d;
                rides[ridecount].fare = r.fare;
                rides[ridecount].TotalStations = r.TotalStations;
                ridecount++;
            }
            else {
                cout << "sorry !! we reach the maximum number of rides\n";
            }
        }
        else {
            cout << "Sorry !! but your balance is less than the ride fare\n";
        }
    }
    else {
        if (r.zone <= u.user1.zone_sub) {
            if (u.user1.tripsleft > 0) {
                if (ridecount < maxrides) {
                    rides[ridecount].currentuser.name = u.name;
                    rides[ridecount].currentuser.ID = u.ID;
                    rides[ridecount].currentuser.subscribtiontype = u.subscribtiontype;
                    rides[ridecount].entrystation = r.entrystation;
                    rides[ridecount].exitstation = r.exitstation;
                    rides[ridecount].ridedate = d;
                    rides[ridecount].fare = u.user1.tripsleft;
                    rides[ridecount].TotalStations = r.TotalStations;
                    ridecount++;
                }
                else {
                    cout << "sorry !! we reach the maximum number of rides\n";
                }
            }
            else {
                cout << "Sorry !! there is no reminder rides\n\t please charge then retry\n";
            }
        }
        else {
            cout << "Sorry!! this Zone isn't coverd...\n";
        }

    }

}
void saveUsersRidesToFile() {
    string filename = "RecordsOfRides.txt";
    ofstream output;
    output.open(filename);

    if (output.is_open()) {

        for (int i = 0; i < ridecount; i++) {
            output << rides[i].currentuser.ID << "\n";
            output << rides[i].currentuser.name << "\n";
            output << rides[i].ridedate.day << " "
                << rides[i].ridedate.month << " "
                << rides[i].ridedate.year << "\n";
            output << rides[i].entrystation << "\n";
            output << rides[i].TotalStations << "\n";
            output << rides[i].exitstation << "\n";
            output << rides[i].fare << "\n";
            output << rides[i].currentuser.subscribtiontype << "\n\n";
        }
        output.close();
    }
    else {
        cout << "Error opening file to save users rides.\n";
    }
}
void SystemRideLogs() {
    cout << "-------------------------------------------------------------------------------------------------------------------\n";
    cout << "History of all commuters users:\n";
    for (int i = 0; i < commuterscount; i++) {
        RideHistory(commuters[i]);
    }
    cout << "-------------------------------------------------------------------------------------------------------------------\n";
}

User log_in()
{
    int z, insert_id, amount, id;
    string name, password;

    cout << "\n========================= LOGIN =========================\n";
    cout << "Enter your name:\n> ";
    cin.ignore();
    getline(cin, name);

    cout << "Enter your password:\n> ";
    getline(cin, password);
    cout << "enter your ID\n>";
    id = getValidInt(1, commuterscount);
    int index = find_user(name, password, id);
    if (index != -1)
    {
        int user_choose;
        cout << "\n=========================================================\n";
        cout << "Login successful. Welcome!\n";
        cout << "User: " << commuters[index].name << "\n";
        cout << "===========================================================\n";
        cout << "subscription type : " << commuters[index].subscribtiontype << endl;
        checksub(
            commuters[index],
            commuters[index].subscribtiontype,
            commuters[index].balance,
            commuters[index].user1.real_balance,
            commuters[index].user1.tripsleft,
            commuters[index].user1.zone_sub,
            date.year, date.month, date.day,
            commuters[index].user1.act_year,
            commuters[index].user1.act_month,
            commuters[index].user1.act_day,
            commuters[index].user1.expiration_year,
            commuters[index].user1.expiration_month,
            commuters[index].user1.expiration_day,
            index + 1,
            sub.sub_type_name,
            sub.sub_duration,
            sub.sub_cost,
            sub.sub_trips
        );

        while (true)
        {
            cout << "\n======================= MAIN MENU =======================\n";
            cout << "Click:\n";
            cout << "1 --> Add Ride\n";
            cout << "2 --> Update Profile\n";
            cout << "3 --> View My Ride History\n";
            cout << "4 --> Log Out\n";
            cout << "5 --> Exit\n";
            if (commuters[index].subscribtiontype == "smart_wallet")
            {
                cout << "6 --> Check balance\n";
            }
            cout << "=========================================================\n";
            cout << "Enter your choice: ";
            cin >> user_choose;

            if (user_choose == 1)
            {
                Ride result = TotalStations();
                if (result.TotalStations == 0) {
                    cout << "Please try again.\n";
                    continue;
                }
                cout << "\n==================== RIDE SUMMARY ======================\n";
                cout << "Route: " << result.entrystation << " --> ";
                if (result.isalter)
                {
                    cout << result.alter << " --> ";
                }
                cout << result.exitstation << "\n";
                cout << "---------------------------------------------------------\n";
                cout << "Total Stations: " << result.TotalStations << "\n";
                cout << "Zone:           " << result.zone << "\n";
                cout << "Price:          " << result.fare << " EGP\n";
                cout << "=========================================================\n";
                subconsumbtion(
                    commuters[index],
                    commuters[index].user1.zone_sub,
                    commuters[index].user1.tripsleft,
                    result.zone,
                    commuters[index].subscribtiontype,
                    commuters[index].balance,
                    sub.sub_type_name,
                    result.fare
                );

                addRideToMemmory(commuters[index], result, date);
                //save_users_to_file();
            }
            else if (user_choose == 2)
            {
                update_profile(
                    name, password, index,
                    commuters[index].subscribtiontype,
                    commuters[index].balance,
                    commuters[index].user1.real_balance,
                    commuters[index].user1.tripsleft,
                    commuters[index].user1.zone_sub,
                    date.year, date.month, date.day,
                    commuters[index].user1.act_year,
                    commuters[index].user1.act_month,
                    commuters[index].user1.act_day,
                    commuters[index].user1.expiration_year,
                    commuters[index].user1.expiration_month,
                    commuters[index].user1.expiration_day,
                    index + 1,
                    sub.sub_type_name,
                    sub.sub_duration,
                    sub.sub_cost,
                    sub.sub_trips
                );
            }
            else if (user_choose == 3)
            {
                RideHistory(commuters[index]);
            }
            else if (user_choose == 4)
            {
                log_out();
            }
            else if (user_choose == 5)
            {
                cout << "Exiting .....\n";
                output_sub_data(sub.sub_type_name, sub.sub_duration, sub.sub_cost, sub.sub_trips);
                savepricestofile();
                savelinestofile();
                saveUsersRidesToFile();
                saveUsersRidesToFile();
                save_subscription_types();
                save_users_to_file();
                cout << "Saving Files Done! \n";
                quick_exit(0);
            }
            if (user_choose == 6 && commuters[index].subscribtiontype == "smart_wallet")
            {
                cout << endl;
                checkbalance(commuters[index]);
            }
            else
            {
                cout << "Invalid choice. Try again.\n";
            }
        }
        return commuters[index];
    }
    else
    {
        cout << "\nInvalid name or password.\n";
        User empty_user;
        return empty_user;
    }
}
void update_profile(string name, string password, int user_index, string& subscribtiontype, int& balance, int& real_balance, int& tripsleft, int& zone_sub, int current_year, int current_month, int current_day, int& act_year, int& act_month, int& act_day, int& expiration_year, int& expiration_month, int& expiration_day, int insert_id, string sub_type_name[10], int sub_duration[10], int sub_cost[40], int sub_trips[10]) {
    int z = find_user_for_admin(insert_id);
    cout << "What do you want to update?\n"
        << "1. for name\n"
        << "2. for password\n"
        << "3. change subscription\n";

    if (subscribtiontype == "smart_wallet")
        cout << "4. change smart wallet details\n";

    int choice;
    cin >> choice;

    if (cin.fail()) {
        cin.clear();
        cin.ignore();
        cout << "Invalid Value. Try again!\n";
        return;
    }

    switch (choice) {
    case 1:
        cout << "Enter new name:\n >";
        cin.ignore();
        getline(cin, commuters[user_index].name);
        break;

    case 2:
        cout << "Enter new password:\n> ";
        cin.ignore();
        getline(cin, commuters[user_index].password);
        break;

    case 3: {
        forced_sub(
            commuters[z],
            commuters[z].subscribtiontype,
            commuters[z].balance,
            commuters[z].user1.real_balance,
            commuters[z].user1.tripsleft,
            commuters[z].user1.zone_sub,
            current_year, current_month, current_day,
            commuters[z].user1.act_year,
            commuters[z].user1.act_month,
            commuters[z].user1.act_day,
            commuters[z].user1.expiration_year,
            commuters[z].user1.expiration_month,
            commuters[z].user1.expiration_day,
            sub_type_name, sub_duration, sub_cost, sub_trips
        );
        break;
    }

    case 4:
        if (subscribtiontype == "smart_wallet")
        {
            int num2;
            while (true)
            {
                cout << "1. Add money\n2. Set balance\nAny other key to exit: ";
                cin >> num2;

                if (num2 == 2) {
                    cout << "Enter desired balance: ";
                    while (true) {
                        if (balance < 10)
                        {
                            cout << "error , enter a number which is 10 or bigger than 10 \n";
                            cin >> balance;
                        }
                        else
                        {
                            break;
                        }
                    }
                    cout << "Done. Your current balance is " << balance << "\n";
                }
                else if (num2 == 1) {
                    int amount;
                    cout << "Enter amount to add (must be divisible by 10 and <= 400): ";
                    cin >> amount;
                    if (amount > real_balance)
                    {
                        cout << "error ,you don't have enough money \n";
                    }
                    else
                    {
                        addFunds(commuters[z], amount);
                    }
                }
                else
                {
                    break;
                }
            }
        }
        else {
            cout << "Invalid choice.\n";
        }
        break;

    default:
        cout << "Invalid choice.\n";
        return;
    }

    save_users_to_file();
    cout << "Profile updated successfully.\n";

    char answer;
    cout << "Do you want to log out (y/n)? ";
    cin >> answer;
    if (answer == 'y' || answer == 'Y')
        log_out();
}
void checking_for_admin()
{
    string admin_name, admin_password;
    while (true) {

        cout << "Enter admin name\n>";
        cin >> admin_name;
        cout << "Enter admin password\n> ";
        cin >> admin_password;
        if (admin_name == admin.name && admin_password == admin.password)
        {
            cout << "Welcome Admin! Access granted.\nHow can I help You?\n";
            admin_feature();
            break;
        }
        else
        {
            cout << "Invalid name or password. Try again!\n";
        }
    }
}

void loadpricesfromfile() {
    string filename = "ticket_prices.txt";
    ifstream input;
    input.open(filename);
    if (input.is_open()) {

        for (int i = 0; i < 4; i++) {
            input >> prices[i];

        }

        input.close();
    }
    else {
        cout << "Error opening file to load prices.\n";
    }

}
void readPrices(int p[]) {
    for (int i = 0; i < 4; i++) {
        p[i] = prices[i];
    }
}

void editPrice() {
    int edittedzone, newprice;
    cout << "Enter the zone number you want to modify its ticket price (1-4) : "; cin >> edittedzone;
    if (edittedzone < 1 || edittedzone > 4) {
        cout << "there is no zone with this number\n";
    }
    cout << "old price : " << prices[edittedzone - 1] << endl;
    cout << "New price: "; cin >> newprice;
    prices[edittedzone - 1] = newprice;
}
void savepricestofile() {
    string filename = "ticket_prices.txt";
    ofstream output;
    output.open(filename);
    if (output.is_open()) {
        for (int i = 0; i < 4; i++) {
            output << prices[i] << "\n";
        }

        output.close();
    }
    else {
        cout << "Error opening file.\n";
    }

}
void loadlinesfromfile()
{
    string cstation;
    ifstream stations;

    //line1
    stations.open("lines\\line1.txt");
    if (!stations.is_open()) {
        cerr << "Error opening file!" << endl;

    }
    count1 = 0;
    while (getline(stations, cstation)) {

        line1[count1] = cstation;
        count1++;
    } stations.close();

    //line2
    stations.open("lines\\line2.txt");
    if (!stations.is_open()) {
        cerr << "Error opening file!" << endl;

    }
    count2 = 0;
    while (getline(stations, cstation)) {

        line2[count2] = cstation;
        count2++;
    } stations.close();

    //line3cairo
    stations.open("lines\\line3cairo.txt");
    if (!stations.is_open()) {
        cerr << "Error opening file!" << endl;

    }
    count3_1 = 0;
    while (getline(stations, cstation)) {

        line3_1[count3_1] = cstation;
        count3_1++;
    } stations.close();

    //line3rodelfarag
    stations.open("lines\\line3rodelfarag.txt");
    if (!stations.is_open()) {
        cerr << "Error opening file!" << endl;

    }
    count3_2 = 0;
    while (getline(stations, cstation)) {

        line3_2[count3_2] = cstation;
        count3_2++;
    } stations.close();

}
void addStation(string stations[], const string& newStation, int position, int count)
{

    if (position < 0 || position > count + 1)
    {
        position = count;
    }

    for (int i = count; i > position; i--) //shifting a space for the new station
    {
        stations[i] = stations[i - 1];
    }

    stations[position] = newStation; //adding the station
    count++;

}
void removeStation(string stations[], int position, int count)
{

    if (position < 0 || position > count + 1) {
        cout << "Invalid position.\n";
        admin_feature();
    }

    for (int i = position - 1; i < count - 1; i++) {
        stations[i] = stations[i + 1];
    }
    count--;
}


void add()
{
    cout << "In which line do you want to add station? (1, 2, 3): ";
    line = getValidInt(1, 3);

    if (line == 1)
    {
        cout << "\n\n======================== Current stations in line no. " << line << " ========================\n";

        for (int i = 0; i < count1; i++)
        {
            cout << i + 1 << ". " << line1[i] << endl;
        }
        cout << "\nenter the position of the station : ";
        position = getValidInt(1, count1 + 1);
        position--;
    }
    else if (line == 2) {
        cout << "\n\n======================== Current stations in line no. " << line << " ========================\n";
        for (int i = 0; i < count2; i++)
        {
            cout << i + 1 << ". " << line2[i] << endl;
        }
        cout << "\nenter the position of the station : ";
        position = getValidInt(1, count2 + 1);
        position--;
    }
    else if (line == 3) {
        cout << "Which branch?\n1. Cairo University\n2. Rod El Farag\n";
        branch = getValidInt(1, 2);
        if (branch == 1) {
            cout << "\n\n======================== Current stations in line no. " << line << " ========================\n";
            for (int i = 0; i < count3_1; i++)
            {
                cout << i + 1 << ". " << line3_1[i] << endl;
            }
            cout << "\nenter the position of the station : ";
            position = getValidInt(1, count3_1 + 1);
            position--;
        }
        else if (branch == 2) {
            cout << "\n\n======================== Current stations in line no. " << line << " ========================\n";
            for (int i = 0; i < count3_2; i++)
            {
                cout << i + 1 << ". " << line3_2[i] << endl;
            }
            cout << "\nenter the position of the station : ";
            position = getValidInt(1, count3_2 + 1);
            position--;
        }

    }

    cout << "\nEnter station name:\n> ";

    getline(cin, stationName);
    if (line == 1)
    {
        count1++;
        addStation(line1, stationName, position, count1);
    }
    else if (line == 2)
    {
        count2++;
        addStation(line2, stationName, position, count2);
    }
    else if (line == 3)
    {
        if (branch == 1)
        {
            kitkat_pos = search(line3_1, count3_1, "Kit Kat");
            if (position > kitkat_pos)
            {
                count3_1++;
                addStation(line3_1, stationName, position, count3_1);
            }
            else if (position <= kitkat_pos)
            {
                count3_1++;
                count3_2++;

                addStation(line3_1, stationName, position, count3_1);
                addStation(line3_2, stationName, position, count3_2);
            }
        }
        else if (branch == 2)
        {
            kitkat_pos = search(line3_2, count3_2, "Kit Kat");
            if (position > kitkat_pos)
            {
                count3_2++;
                addStation(line3_2, stationName, position, count3_2);
            }
            else if (position <= kitkat_pos)
            {
                count3_1++;
                count3_2++;
                addStation(line3_1, stationName, position, count3_1);
                addStation(line3_2, stationName, position, count3_2);
            }
        }
    }
    /*   if (branch == 1)
       {
           count3_1++;
           addStation(line3_1, stationName, position, count3_1);
       }
       if (branch == 2)
       {
           count3_2++;
           addStation(line3_2, stationName, position, count3_2);
       }
       */

    cout << "\nStation \"" << stationName << "\" added at position " << position + 1 << ".\n";

    cout << "\n\n======================== Updated stations in line no. " << line << " ========================\n";

    if (line == 1)
    {
        for (int i = 0; i < count1; i++)
        {
            cout << i + 1 << ". " << line1[i] << endl;
        }
    }
    else if (line == 2) {
        for (int i = 0; i < count2; i++)
        {
            cout << i + 1 << ". " << line2[i] << endl;
        }
    }
    else if (line == 3) {

        if (branch == 1) {
            for (int i = 0; i < count3_1; i++)
            {
                cout << i + 1 << ". " << line3_1[i] << endl;
            }
        }
        else if (branch == 2) {
            for (int i = 0; i < count3_2; i++)
            {
                cout << i + 1 << ". " << line3_2[i] << endl;
            }
        }
    }
}
void remove()
{
    cout << "In which line do you want to remove station from? (1, 2, 3): ";
    line = getValidInt(1, 3);
    if (line == 1)
    {
        cout << "\n\n======================== Current stations in line no. " << line << " ========================\n";
        for (int i = 0; i < count1; i++)
        {
            cout << i + 1 << ". " << line1[i] << endl;
        }
        cout << "\nenter the position of the station : ";
        position = getValidInt(1, count1);
        removeStation(line1, position, count1);
        --count1;
    }

    else if (line == 2)
    {
        cout << "\n\n======================== Current stations in line no. " << line << " ========================\n";
        for (int i = 0; i < count2; i++)
        {
            cout << i + 1 << ". " << line2[i] << endl;
        }
        cout << "\nenter the position of the station : ";
        position = getValidInt(1, count2);
        removeStation(line2, position, count2);
        --count2;
    }
    else if (line == 3)
    {

        cout << "Which branch?\n1. Cairo University\n2. Rod El Farag\n";
        branch = getValidInt(1, 2);

        if (branch == 1) {
            cout << "\n\n======================== Current stations in line no. " << line << " ========================\n";
            for (int i = 0; i < count3_1; i++)
            {
                cout << i + 1 << ". " << line3_1[i] << endl;
            }
            cout << "\nenter the position of the station : ";
            position = getValidInt(1, count3_1);
        }
        else if (branch == 2) {
            cout << "\n\n======================== Current stations in line no. " << line << " ========================\n";
            for (int i = 0; i < count3_2; i++)
            {
                cout << i + 1 << ". " << line3_2[i] << endl;
            }
            cout << "\nenter the position of the station : ";
            position = getValidInt(1, count3_2);
        }
    }


    if (line == 3)
    {
        if (branch == 1)
        {
            kitkat_pos = search(line3_1, count3_1, "Kit Kat");
            if (position > kitkat_pos)
            {
                removeStation(line3_1, position, count3_1);
                count3_1--;
            }
            else if (position <= kitkat_pos)
            {
                removeStation(line3_1, position, count3_1);
                removeStation(line3_2, position, count3_2);
                count3_1--;
                count3_2--;

            }
        }
        else if (branch == 2)
        {
            kitkat_pos = search(line3_2, count3_2, "Kit Kat");
            if (position > kitkat_pos)
            {
                removeStation(line3_2, position, count3_2);
                count3_2--;
            }
            else if (position <= kitkat_pos)
            {
                removeStation(line3_1, position, count3_1);
                removeStation(line3_2, position, count3_2);
                count3_1--;
                count3_2--;
            }
        }
    }
    cout << "\nStation removed successfully.\n";

    cout << "\n\n======================== Updated stations in line no. " << line << " ========================\n";
    if (line == 1)
    {
        for (int i = 0; i < count1; i++)
        {
            cout << i + 1 << ". " << line1[i] << endl;
        }
    }
    else if (line == 2) {
        for (int i = 0; i < count2; i++)
        {
            cout << i + 1 << ". " << line2[i] << endl;
        }
    }
    else if (line == 3) {
        if (branch == 1) {
            for (int i = 0; i < count3_1; i++)
            {
                cout << i + 1 << ". " << line3_1[i] << endl;
            }
        }
        else if (branch == 2) {
            for (int i = 0; i < count3_2; i++)
            {
                cout << i + 1 << ". " << line3_2[i] << endl;
            }
        }

    }
}
void edit()
{
    cout << "In which line do you want to edit(1, 2, 3): ";

    line = getValidInt(1, 3);
    if (line == 1)
    {
        cout << "\n\n======================== Current stations in line no. " << line << " ========================\n";
        for (int i = 0; i < count1; i++)
        {
            cout << i + 1 << ". " << line1[i] << endl;
        }
        cout << "\n\nenter the position of the station : ";
        position = getValidInt(1, count1 + 1);
    }
    else if (line == 2) {
        cout << "\n\n======================== Current stations in line no. " << line << " ========================\n";
        for (int i = 0; i < count2; i++)
        {
            cout << i + 1 << ". " << line2[i] << endl;
        }
        cout << "\n\nenter the position of the station : ";
        position = getValidInt(1, count2 + 1);
    }
    else if (line == 3)
    {
        cout << "Which branch?\n1. Cairo University\n2. Rod El Farag\n";

        branch = getValidInt(1, 2);

        if (branch == 1) {

            cout << "\n\n======================== Current stations in line no. " << line << " ========================\n";
            for (int i = 0; i < count3_1; i++)
            {
                cout << i + 1 << ". " << line3_1[i] << endl;
            }
            cout << "\n\nenter the position of the station : ";
            position = getValidInt(1, count3_1 + 1);
        }
        else if (branch == 2) {

            cout << "\n\n======================== Current stations in line no. " << line << " ========================\n";
            for (int i = 0; i < count3_2; i++)
            {
                cout << i + 1 << ". " << line3_2[i] << endl;
            }
            cout << "\n\nenter the position of the station : ";
            position = getValidInt(1, count3_2 + 1);
        }

    }



    if (line == 1)
        removeStation(line1, position, count1);
    else if (line == 2)
        removeStation(line2, position, count2);
    else if (line == 3)
    {
        if (branch == 1)
        {
            kitkat_pos = search(line3_1, count3_1, "Kit Kat");
            if (position > kitkat_pos)
            {
                removeStation(line3_1, position, count3_1);
            }
            else if (position <= kitkat_pos)
            {
                removeStation(line3_1, position, count3_1);
                removeStation(line3_2, position, count3_2);
            }
        }
        else if (branch == 2)
        {
            kitkat_pos = search(line3_2, count3_2, "Kit Kat");
            if (position > kitkat_pos)
            {
                removeStation(line3_2, position, count3_2);
            }
            else if (position <= kitkat_pos)
            {
                removeStation(line3_1, position, count3_1);
                removeStation(line3_2, position, count3_2);
            }
        }
        else
        {
            cout << "invalid branch\n";
            remove();
        }
    }
    position--;
    cout << "\nWhat do you want to change the station name to ?\n> ";
    getline(cin, stationName);
    if (line == 1)
        addStation(line1, stationName, position, count1);
    else if (line == 2)
        addStation(line2, stationName, position, count2);
    else if (line == 3)
    {
        if (branch == 1)
        {
            kitkat_pos = search(line3_1, count3_1, "Kit Kat");
            if (position > kitkat_pos)
            {
                addStation(line3_1, stationName, position, count3_1);
            }
            else if (position <= kitkat_pos)
            {
                addStation(line3_1, stationName, position, count3_1);
                addStation(line3_2, stationName, position, count3_2);
            }
        }
        else if (branch == 2)
        {
            kitkat_pos = search(line3_2, count3_2, "Kit Kat");
            if (position > kitkat_pos)
            {
                addStation(line3_2, stationName, position, count3_2);
            }
            else if (position <= kitkat_pos)
            {
                addStation(line3_1, stationName, position, count3_1);
                addStation(line3_2, stationName, position, count3_2);
            }
        }

        cout << "\nthe name of the station in the position: " << position << " has become :" << stationName;

        cout << "\n\n======================== Updated stations in line no. " << line << " ========================\n";

        if (line == 1)
        {
            for (int i = 0; i < count1; i++)
            {
                cout << i + 1 << ". " << line1[i] << endl;
            }
        }
        else if (line == 2) {
            for (int i = 0; i < count2; i++)
            {
                cout << i + 1 << ". " << line2[i] << endl;
            }
        }
        else if (line == 3)
        {
            if (branch == 1)
            {
                for (int i = 0; i < count3_1; i++)
                {
                    cout << i + 1 << ". " << line3_1[i] << endl;
                }
            }
            else if (branch == 2)
            {
                for (int i = 0; i < count3_2; i++)
                {
                    cout << i + 1 << ". " << line3_2[i] << endl;
                }
            }
        }
    }
}


void savelinestofile()
{
    ofstream output;
    //line1
    output.open("lines\\line1.txt");
    if (output.is_open()) {
        for (int i = 0; i < count1; i++) {
            output << line1[i] << "\n";
        }
        output.close();
    }
    else {
        cout << "Error opening file to save line 1 stations\n";
    }
    //line2
    output.open("lines\\line2.txt");
    if (output.is_open()) {
        for (int i = 0; i < count2; i++) {
            output << line2[i] << "\n";
        }
        output.close();
    }
    else {
        cout << "Error opening file to save line 2 stations\n";
    }
    //line3cairo
    output.open("lines\\line3cairo.txt");
    if (output.is_open()) {
        for (int i = 0; i < count3_1; i++) {
            output << line3_1[i] << "\n";
        }
        output.close();
    }
    else {
        cout << "Error opening file to save line3cairo stations\n";
    }
    //line1
    output.open("lines\\line3rodelfarag.txt");
    if (output.is_open()) {
        for (int i = 0; i < count3_2; i++) {
            output << line3_2[i] << "\n";
        }
        output.close();
    }
    else {
        cout << "Error opening file to save line3rodelfarag stations\n";
    }

}
void admin_feature()
{
    int admin_choose;
    cout << "\n=======================  ADMIN MAIN MENU =======================\n";
    cout << "1.  View all users accounts\n2.  Delete a user\n3.  View Data of user\n4.  Change data about user\n5.  Edit stations map (Station management)\n"
        << "6.  Add new type of Subscriptions\n7.  View all users' rides\n8.  Edit tickets' price\n9.  Delete a subscription type\n10. Edit a subscription type\n11. Reports\n12. Log out\n13. Exit\n";
    cout << "===============================\nEnter your choice : \n";

    cin >> admin_choose;
    if (cin.fail())
    {
        cin.clear();
        cin.ignore();
        cout << "\t\t\t*****************************************\n";
        cout << "\t\t\t*       INVALID VALUE.TRY AGAIN!        *\n";
        cout << "\t\t\t*****************************************\n";
        //admin_feature();
    }
    else if (admin_choose == 1)
    {
        if (commuterscount == 0)
        {
            cout << "There's No users\n";
        }
        else
        {
            cout << "+-------------------+-------------------+-------------------+------------------+------------------------+\n";

            cout << "| " << left << setw(18) << "Name"
                << "| " << setw(18) << "ID"
                << "| " << setw(18) << "password"
                << "| " << setw(18) << "Balance"
                << "| " << setw(22) << "subscriptiontype" << "|\n";
            cout << "+-------------------+-------------------+-------------------+------------------+------------------------+\n";

            for (int i = 0; i < commuterscount; ++i) {
                cout << "| " << left << setw(18) << commuters[i].name
                    << "| " << setw(18) << commuters[i].ID
                    << "| " << setw(18) << commuters[i].password
                    << "| " << setw(18) << commuters[i].balance
                    << "| " << setw(22) << commuters[i].subscribtiontype << "|\n";
            }


            cout << "+-------------------+-------------------+-------------------+------------------+------------------------+\n";
        }
    }
    else if (admin_choose == 2)
    {
        int id;
        cout << "Enter user ID\n";
        cin >> id;
        int user_index = find_user_for_admin(id);
        if (user_index != -1)
        {
            for (int i = user_index; i < commuterscount - 1; i++)
            {
                commuters[i] = commuters[i + 1];
            }
            commuterscount = commuterscount - 1;
            save_users_to_file();
        }
        else
        {
            cout << "This user is't here or invalid data. try again!\n";
        }
    }
    else if (admin_choose == 3)
    {
        int id;
        cout << "Enter user ID\n";
        cin >> id;
        int index_of_user = find_user_for_admin(id);
        if (index_of_user != -1)
        {
            cout << "Name:  " << commuters[index_of_user].name << "\n";
            cout << "password:  " << commuters[index_of_user].password << "\n";
            cout << "ID:  " << commuters[index_of_user].ID << "\n";
            cout << "balance:  " << commuters[index_of_user].balance << "\n";
        }
        else
        {
            cout << "Invalid data or user is not here\n";
        }
    }
    else if (admin_choose == 4)
    {
        int id;
        cout << "Enter user ID\n";
        cin >> id;
        int index = find_user_for_admin(id);
        if (index == -1)
        {
            cout << "This user is't here or invalid data\n";
        }
        else
        {
            cout << "What do you want to update?\n1. for name\n2. for subscription type\n3. balance\n";
            int choice;
            cin >> choice;
            if (cin.fail())
            {
                cin.clear();
                cin.ignore();
                cout << "Invalid Value.Try again!\n";
            }
            else if (choice == 1)
            {
                cout << "Enter new name:\n> ";
                cin.ignore();
                getline(cin, commuters[index].name);
            }
            else if (choice == 2)
            {
                cout << "Enter new subscription type:\n> ";
                getline(cin, commuters[index].subscribtiontype);
            }
            else if (choice == 3)
            {
                cout << "Enter new balance\n";
                cin >> commuters[index].balance;
                if (cin.fail())
                {
                    cin.clear();
                    cin.ignore();
                    cout << "Invalid Value.Try again!\n";
                    cout << "Enter new balance\n";
                    cin >> commuters[index].balance;
                }

            }
            else
            {
                cout << "Invalid choice.\n";
                return;
            }
        }

    }
    else if (admin_choose == 5)
    {
        char ch;

        do
        {
            cout << "Do you want to Add (A) or Remove (R) or Edit (E) stations ? \n";
            cin >> choice;
            if (choice == 'a' || choice == 'A')
                add();
            else if (choice == 'r' || choice == 'R')
                remove();
            else if (choice == 'e' || choice == 'E')
                edit();
            else
                break;

            cout << "\n\ndo you want to do any other changes ? (y/n): ";
            cin >> ch;
            cout << endl;
        } while (ch == 'y' || ch == 'Y');
    }
    else if (admin_choose == 6)
    {
        int sub_index = 0, sub_cost_index = 0;
        string new_type;
        for (int i = 1; i < 10; i++)
        {
            if (sub.sub_type_name[i] == "")
            {
                sub_index = i;
                sub_cost_index = i * 4;
                break;
            }
        }
        cout << "Enter new type name\n";
        cin.ignore();
        getline(cin, new_type);
        sub.sub_type_name[sub_index] = new_type;
        cout << "enter the duration of new subscribtion type in months (only positive) : ";
        while (true)
        {
            cin >> sub.sub_duration[sub_index];
            if (sub.sub_duration[sub_index] > 0)
            {
                break;
            }
            else
            {
                cout << "error , enter a positivie number\n";
            }
        }
        cout << "enter the number of the trips of the new subscribtion type (only positive) : ";
        while (true)
        {
            cin >> sub.sub_trips[sub_index];
            if (sub.sub_trips[sub_index] > 0)
            {
                break;
            }
            else
            {
                cout << "error , enter a positivie number\n";
            }
        }
        cout << "enter the first cost of the new subscribtion type (only positive) : ";
        while (true)
        {
            cin >> sub.sub_cost[sub_cost_index];
            if (sub.sub_cost[sub_cost_index] > 0)
            {
                break;
            }
            else
            {
                cout << "error , enter a positivie number\n";
            }
        }
        cout << "enter the second cost of the new subscribtion type (only positive) : ";
        while (true)
        {
            cin >> sub.sub_cost[sub_cost_index + 1];
            if (sub.sub_cost[sub_cost_index + 1] > 0)
            {
                break;
            }
            else
            {
                cout << "error , enter a positivie number\n";
            }
        }
        cout << "enter the third cost of the new subscribtion type (only positive) : ";
        while (true)
        {
            cin >> sub.sub_cost[sub_cost_index + 2];
            if (sub.sub_cost[sub_cost_index + 2] > 0)
            {
                break;
            }
            else
            {
                cout << "error , enter a positivie number\n";
            }
        }
        cout << "enter the fourth cost of the new subscribtion type (only positive) : ";
        while (true)
        {
            cin >> sub.sub_cost[sub_cost_index + 3];
            if (sub.sub_cost[sub_cost_index + 3] > 0)
            {
                break;
            }
            else
            {
                cout << "error , enter a positivie number\n";
            }
        }
        cout << " adding new subscribtion type done \n";
        save_subscription_types();
    }
    else if (admin_choose == 7)
    {
        SystemRideLogs();
    }
    else if (admin_choose == 8)
    {
        editPrice();
    }
    else if (admin_choose == 9)
    {
        int sub_index = 0;
        cout << "Existing Subscription Types:\n";
        for (int i = 1; i < 10; i++)
        {
            if (sub.sub_type_name[i] == "")
            {
                sub_index = i;
                break;
            }
            cout << i + 1 << ". " << sub.sub_type_name[i] << "\n";
        }
        cout << "Enter the number of the subscription type to delete (or 0 to go back):\n";
        int delete_choice;
        cin >> delete_choice;
        if (cin.fail())
        {
            cin.clear();
            cin.ignore();
            cout << "Invalid Value. Try again!\n";
            return;
        }
        if (delete_choice > 1 && delete_choice <= sub_index)
        {
            if (delete_choice == sub_index)
            {
                sub.sub_type_name[delete_choice - 1] = "";
                sub.sub_cost[4 * (delete_choice - 1)] = 0;
                sub.sub_cost[4 * (delete_choice - 1) + 1] = 0;
                sub.sub_cost[4 * (delete_choice - 1) + 2] = 0;
                sub.sub_cost[4 * (delete_choice - 1) + 3] = 0;
                sub.sub_duration[delete_choice - 1] = 0;
                sub.sub_trips[delete_choice - 1] = 0;
            }
            else if (delete_choice > 1)
            {
                sub.sub_type_name[delete_choice - 1] = "";
                sub.sub_cost[4 * (delete_choice - 1)] = 0;
                sub.sub_cost[4 * (delete_choice - 1) + 1] = 0;
                sub.sub_cost[4 * (delete_choice - 1) + 2] = 0;
                sub.sub_cost[4 * (delete_choice - 1) + 3] = 0;
                sub.sub_duration[delete_choice - 1] = 0;
                sub.sub_trips[delete_choice - 1] = 0;
                for (int i = 0; i < 10; i++)
                {
                    if (sub.sub_type_name[i] == "")
                    {
                        sub.sub_type_name[i] = sub.sub_type_name[i + 1];
                        sub.sub_trips[i] = sub.sub_trips[i + 1];
                        sub.sub_duration[i] = sub.sub_duration[i + 1];
                        sub.sub_cost[(i * 4)] = sub.sub_cost[((i + 1) * 4)];
                        sub.sub_cost[(i * 4) + 1] = sub.sub_cost[((i + 1) * 4) + 1];
                        sub.sub_cost[(i * 4) + 2] = sub.sub_cost[((i + 1) * 4) + 2];
                        sub.sub_cost[(i * 4) + 3] = sub.sub_cost[((i + 1) * 4) + 3];

                        sub.sub_type_name[i + 1] = "";
                        sub.sub_trips[i + 1] = 0;
                        sub.sub_duration[i + 1] = 0;
                        sub.sub_cost[((i + 1) * 4)] = 0;
                        sub.sub_cost[((i + 1) * 4)] = 0;
                        sub.sub_cost[((i + 1) * 4)] = 0;
                        sub.sub_cost[((i + 1) * 4)] = 0;
                    }
                }
            }
        }
        save_subscription_types();
        if (delete_choice == 0)
        {
            cout << "Subscription deletion canceled\n";
        }
        else {
            cout << "Subscription type deleted successfully.\n";
        }
    }
    else if (admin_choose == 10)
    {

        string new_name = "";
        int edit_choice = 0, max = 0, new_data = 0;
        cout << "Current Subscription Types:\n";
        for (int i = 1; i < 10; i++)
        {
            if (sub.sub_type_name[i] == "")
            {
                max = i;
                break;
            }
            cout << i + 1 << ". " << sub.sub_type_name[i] << "\n";
        }
        cin >> edit_choice;
        if (edit_choice > 1 && edit_choice < max + 1)
        {
            cout << "enter the new name of the subscribtion type (press n to skip it) \n";
            cin >> new_name;
            if (new_name == "n")
            {
                cout << "editing subscribtion name skipped \n";
            }
            else
            {
                sub.sub_type_name[edit_choice - 1] = new_name;
                cout << "editing subscribtion name done \n";
            }

            cout << "current subscribtion trips : " << sub.sub_trips[edit_choice - 1] << endl << "enter the new number of trips of the subscribtion type (press 0 to skip it) \n";
            while (true)
            {
                cin >> new_data;
                if (new_data == 0)
                {
                    cout << "editing subscribtion number of trips skipped \n";
                    break;
                }
                else if (new_data <= 0)
                {
                    cout << "error , the number is negative\n";
                }
                else
                {
                    sub.sub_trips[edit_choice - 1] = new_data;
                    cout << "editing subscribtion number of trips done \n";
                    break;
                }
            }

            cout << "current subscribtion duration : " << sub.sub_duration[edit_choice - 1] << endl << "enter the new duration of the subscribtion type (press 0 to skip it) \n";
            while (true) {
                cin >> new_data;
                if (new_data == 0)
                {
                    cout << "editing subscribtion duration skipped \n";
                    break;
                }
                else if (new_data <= 0)
                {
                    cout << "error , the number is negative\n";
                }
                else
                {
                    sub.sub_duration[edit_choice - 1] = new_data;
                    cout << "editing subscribtion duration done \n";
                    break;
                }
            }
            cout << "current subscribtion costs : " << sub.sub_cost[((edit_choice - 1) * 4)] << ", " << sub.sub_cost[((edit_choice - 1) * 4) + 1] << ", " << sub.sub_cost[((edit_choice - 1) * 4) + 2] << ", " << sub.sub_cost[((edit_choice - 1) * 4) + 3] << endl << "enter the new costs of the subscribtion type (positive numbers only) \n";

            cout << "enter the first cost : ";
            while (true)
            {
                cin >> new_data;
                if (new_data <= 0)
                {
                    cout << "error the number is wrong \n";
                }
                else
                {
                    cout << "changing first cost done \n";
                    sub.sub_cost[((edit_choice - 1) * 4)] = new_data;
                    break;
                }
            }
            cout << "enter the second cost : ";
            while (true)
            {
                cin >> new_data;
                if (new_data <= 0)
                {
                    cout << "error the number is wrong \n";
                }
                else
                {
                    cout << "changing second cost done \n";
                    sub.sub_cost[((edit_choice - 1) * 4) + 1] = new_data;
                    break;
                }
            }
            cout << "enter the third cost : ";
            while (true)
            {
                cin >> new_data;
                if (new_data <= 0)
                {
                    cout << "error the number is wrong \n";
                }
                else
                {
                    cout << "changing third cost done \n";
                    sub.sub_cost[((edit_choice - 1) * 4) + 2] = new_data;
                    break;
                }
            }
            cout << "enter the fourth cost : ";
            while (true)
            {
                cin >> new_data;
                if (new_data <= 0)
                {
                    cout << "error the number is wrong \n";
                }
                else
                {
                    cout << "changing fourth cost done \n";
                    sub.sub_cost[((edit_choice - 1) * 4) + 3] = new_data;
                    break;
                }
            }
            cout << "changed subscribtion details done \n";
            sub.sub_type_name[0] = "smart_wallet";
        }
        else
        {
            cout << "invalid choice \n";
        }
    }
    else if (admin_choose == 11)
    {

        special_admin_capabilities();
    }
    else if (admin_choose == 12)
    {
        log_out();
    }
    else if (admin_choose == 13)
    {
        cout << "Exiting .....\n";
        output_sub_data(sub.sub_type_name, sub.sub_duration, sub.sub_cost, sub.sub_trips);
        savepricestofile();
        savelinestofile();
        saveUsersRidesToFile();
        saveUsersRidesToFile();
        save_subscription_types();
        save_users_to_file();
        cout << "Saving Files Done! \n";
        quick_exit(0);
    }
    else
    {
        cout << "Invalid Admin option try again!\n";
    }
    admin_feature();
}
void search(string FirstLine[], int fcount, string LastLine[], int lcount, int& sstation1, int& sstation2, string sta)
{
    for (int i = 0; i < fcount; i++) {
        if (FirstLine[i] == sta) {
            sstation1 = i + 1;
            break;
        }
    }
    for (int i = 0; i < lcount; i++) {
        if (LastLine[i] == sta) {
            sstation2 = i + 1;
            break;
        }
    }
}
int search(string line[], int count, string sta)
{
    for (int i = 0; i < count; i++) {
        if (line[i] == sta) {
            return i + 1;
            break;
        }
    }
}
Ride TotalStations()
{

    Ride p;
    int fline = -1, lline = -1, fstation = -1, lstation = -1, tstations = -1, zone = -1, line3_in = 1, line3_out = 1, fcount = -1, lcount = -1;
    string FirstLine[50];
    string LastLine[50];

    cout << "Which line will you board? ( 1 , 2 , 3 ): ";

    fline = getValidInt(1, 3);


    switch (fline) {
    case 1:

        fcount = 0;
        for (int i = 0; i < count1; i++) {

            FirstLine[fcount] = line1[fcount];
            fcount++;
            cout << fcount << ". " << FirstLine[fcount - 1] << endl;
        }
        cout << "enter the number of the station: ";
        fstation = getValidInt(1, fcount);
        break;
    case 2:
        fcount = 0;
        for (int i = 0; i < count2; i++) {

            FirstLine[fcount] = line2[fcount];
            fcount++;
            cout << fcount << ". " << FirstLine[fcount - 1] << endl;
        }
        cout << "enter the number of the station: ";
        fstation = getValidInt(1, fcount);
        break;
    case 3:
        cout << "for Cairo Univercity line press 1\nfor Rod El Farag line press 2\n";
        line3_in = getValidInt(1, 2);
        if (line3_in == 1) {
            fcount = 0;
            for (int i = 0; i < count3_1; i++) {

                FirstLine[fcount] = line3_1[fcount];
                fcount++;
                cout << fcount << ". " << FirstLine[fcount - 1] << endl;
            }
            cout << "enter the number of the station: ";
            fstation = getValidInt(1, fcount);
            break;
        }
        else {
            fcount = 0;
            for (int i = 0; i < count3_2; i++) {

                FirstLine[fcount] = line3_2[fcount];
                fcount++;
                cout << fcount << ". " << FirstLine[fcount - 1] << endl;
            }
            cout << "enter the number of the station: ";
            fstation = getValidInt(1, fcount);
            break;
        }
    }


    cout << "Which line will you get off at? ( 1 , 2 , 3 ): ";
    lline = getValidInt(1, 3);

    switch (lline) {
    case 1:

        lcount = 0;
        for (int i = 0; i < count1; i++) {

            LastLine[lcount] = line1[lcount];
            lcount++;
            cout << lcount << ". " << LastLine[lcount - 1] << endl;
        }
        cout << "enter the number of the station: ";
        lstation = getValidInt(1, lcount);
        break;
    case 2:
        lcount = 0;
        for (int i = 0; i < count2; i++) {

            LastLine[lcount] = line2[lcount];
            lcount++;
            cout << lcount << ". " << LastLine[lcount - 1] << endl;
        }
        cout << "enter the number of the station: ";
        lstation = getValidInt(1, lcount);
        break;
    case 3:
        cout << "for Cairo Univercity line press 1\nfor Rod El Farag line press 2\n";
        line3_out = getValidInt(1, 2);

        if (line3_out == 1) {
            lcount = 0;
            for (int i = 0; i < count3_1; i++) {

                LastLine[lcount] = line3_1[lcount];
                lcount++;
                cout << lcount << ". " << LastLine[lcount - 1] << endl;
            }
            cout << "enter the number of the station: ";
            lstation = getValidInt(1, lcount);
            break;
        }
        else {
            lcount = 0;
            for (int i = 0; i < count3_2; i++) {

                LastLine[lcount] = line3_2[lcount];
                lcount++;
                cout << lcount << ". " << LastLine[lcount - 1] << endl;
            }
            cout << "enter the number of the station: ";
            lstation = getValidInt(1, lcount);
            break;
        }
    }


    int sstation1 = -1;
    int sstation2 = -1;
    int road1 = 1000, road2 = 1000;
    if (lline != fline) {
        // in case of switching lines
        p.isalter = 1;
        if ((fline == 3 && lline == 1)) {
            search(FirstLine, fcount, LastLine, lcount, sstation1, sstation2, "Nasser");
            p.alter = "Nasser";
            tstations = (abs(fstation - sstation1)) + (abs(sstation2 - lstation)) + 1;
        }
        else if ((fline == 1 && lline == 3)) {
            search(FirstLine, fcount, LastLine, lcount, sstation1, sstation2, "Nasser");
            p.alter = "Nasser";
            tstations = (abs(fstation - sstation2)) + (abs(sstation1 - lstation)) + 1;
        }
        else if (fline == 3 && lline == 2) {
            int st1 = search(line3_1, count3_1, "Cairo University");
            int st2 = search(line3_1, count3_1, "Attaba");
            road1 = abs(st1 - fstation);
            road2 = abs(st2 - fstation);

            if ((line3_in == 1 && st1 <= st2) || (line3_in == 2 && FirstLine[fstation - 1] == "Kit Kat")) {
                if (line3_in == 2) { search(FirstLine, fcount, line3_1, count3_1, sstation1, sstation2, "Cairo University"); }
                else { search(FirstLine, fcount, LastLine, lcount, sstation1, sstation2, "Cairo University"); }
                p.alter = "Cairo University";
                tstations = (abs(sstation1 - fstation)) + (abs(sstation2 - lstation)) + 1;
            }
            else {
                search(FirstLine, fcount, LastLine, lcount, sstation1, sstation2, "Attaba");
                p.alter = "Attaba";
                tstations = (abs(sstation1 - fstation)) + (abs(sstation2 - lstation)) + 1;
            }
        }
        else if (fline == 2 && lline == 3) {


            int st1 = search(line2, count2, "Cairo University");
            int st2 = search(line2, count2, "Attaba");
            road1 = abs(st1 - fstation);
            road2 = abs(st2 - fstation);
            if ((line3_out == 1 && road1 <= road2) || (line3_out == 2 && LastLine[lstation - 1] == "Kit Kat")) {
                if (line3_out == 2) { search(FirstLine, fcount, line3_1, count3_1, sstation1, sstation2, "Cairo University"); }
                else { search(FirstLine, fcount, LastLine, lcount, sstation1, sstation2, "Cairo University"); }
                p.alter = "Cairo University";
                tstations = (abs(sstation2 - lstation)) + (abs(sstation1 - fstation)) + 1;
            }
            else {
                search(FirstLine, fcount, LastLine, lcount, sstation1, sstation2, "Attaba");
                p.alter = "Attaba";
                tstations = (abs(sstation2 - lstation)) + (abs(sstation1 - fstation)) + 1;
            }
        }

        else if (fline == 1 && lline == 2)
        {
            int st1 = search(line1, count1, "El-Shohadaa");
            int st2 = search(line1, count1, "Sadat (Tahrir Square)");
            road1 = abs(st1 - fstation);
            road2 = abs(st2 - fstation);
            if (road1 <= road2) {
                search(FirstLine, fcount, LastLine, lcount, sstation1, sstation2, "El-Shohadaa");
                p.alter = "El-Shohadaa";
                tstations = (abs(sstation1 - fstation)) + (abs(sstation2 - lstation)) + 1;
            }
            else {
                search(FirstLine, fcount, LastLine, lcount, sstation1, sstation2, "Sadat (Tahrir Square)");
                p.alter = "Sadat (Tahrir Square)";
                tstations = (abs(sstation1 - fstation)) + (abs(sstation2 - lstation)) + 1;
            }
        }
        else if (fline == 2 && lline == 1)
        {
            int st1 = search(line2, count2, "El-Shohadaa");
            int st2 = search(line2, count2, "Sadat (Tahrir Square)");
            road1 = abs(st1 - fstation);
            road2 = abs(st2 - fstation);

            if (road1 <= road2) {
                search(FirstLine, fcount, LastLine, lcount, sstation1, sstation2, "El-Shohadaa");
                p.alter = "El-Shohadaa";
                tstations = (abs(sstation2 - lstation)) + (abs(sstation1 - fstation)) + 1;
            }
            else {
                search(FirstLine, fcount, LastLine, lcount, sstation1, sstation2, "Sadat (Tahrir Square)");
                p.alter = "Sadat (Tahrir Square)";
                tstations = (abs(sstation1 - lstation)) + (abs(sstation2 - fstation)) + 1;
            }
        }
    }
    // in the same line
    else {
        if (fline == 3 && (line3_in != line3_out)) {
            p.isalter = 1;
            search(FirstLine, fcount, LastLine, lcount, sstation1, sstation2, "Kit Kat");
            p.alter = "Kit Kat";
            tstations = (abs(sstation1 - lstation)) + (abs(sstation2 - fstation)) + 1;
        }
        else {
            tstations = abs(fstation - lstation) + 1;
        }
    }

    int ticketsprices[4];

    if (tstations >= 1 && tstations <= 9)
        zone = 1;
    else if (tstations >= 10 && tstations <= 16)
        zone = 2;
    else if (tstations >= 17 && tstations <= 23)
        zone = 3;
    else
        zone = 4;
    readPrices(ticketsprices);

    p.fare = ticketsprices[zone - 1];

    p.TotalStations = tstations;
    p.entrystation = FirstLine[fstation - 1];
    p.exitstation = LastLine[lstation - 1];
    p.zone = zone;

    return p;
}
int getValidInt(int min, int max) {
    int input;
    while (true) {
        cin >> input;


        if (cin.fail() || cin.get() != '\n') {
            cin.clear();
            while (cin.get() != '\n');
            cout << "Invalid input! Enter integer between "
                << min << " - " << max << ": ";
        }
        else if (input < min || input > max) {
            cout << "Out of range! Enter between "
                << min << " - " << max << ": ";
        }
        else {
            return input;
        }
    }
}
