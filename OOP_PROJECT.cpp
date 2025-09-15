#include <iostream>
#include <vector>
#include <fstream>
#include <string>
#include <iomanip>
#include <limits>
#include <functional>

using namespace std;

// Forward declarations of classes
class distributer;
class house;
class city;
class province;

// Global hash object for passwords
hash<string> encrypt;

// Helper functions for a better UI
void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void pressAnyKey() {
    cout << "\nPress any key to continue...";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

// --- Base Class ---
class waterfocal {
protected:
    bool flowOn;
    float pressureinobj;
    float minpressure;
    float maxpressure;

public:
    // Constructor with initializer list
    waterfocal() : flowOn(false), pressureinobj(0), minpressure(0), maxpressure(0) {}
    
    // Virtual destructor for proper cleanup in inheritance
    virtual ~waterfocal() = default;

    float getMaxpressure() const { return maxpressure; }
    void setMaxpressure(float maxpressure_) { maxpressure = maxpressure_; }

    float getPressureinobj() const { return pressureinobj; }
    void setPressureinobj(float pressure_) { pressureinobj = pressure_; }

    bool getFlowOn() const { return flowOn; }
    void setFlowOn(bool flowOn_) { flowOn = flowOn_; }

    float getMinpressure() const { return minpressure; }
    void setMinpressure(float minpressure_) { minpressure = minpressure_; }
};


// --- House Class ---
class house {
private:
    int id;
    string address;
    string ownername;
    size_t ownerpassword;
    string complain;
    bool flowon;
    float *housespressure; // Points to the city's pressure per house

public:
    // Constructors
    house() : id(0), ownerpassword(0), flowon(false), housespressure(nullptr) {}

    house(string ownername, string address, size_t pass)
        : id(0), ownername(ownername), address(address), ownerpassword(pass), flowon(false), housespressure(nullptr) {}

    // Getters and Setters
    int getId() const { return id; }
    void setId(int id_) { id = id_; }

    string getOwnername() const { return ownername; }
    void setOwnername(const string &ownername_) { ownername = ownername_; }

    size_t getOwnerpassword() const { return ownerpassword; }

    string getComplain() const { return complain; }
    void setComplain(const string& complain_) { complain = complain_; }

    bool getFlowon() const { return flowon; }
    void setFlowon(bool flowon_) { flowon = flowon_; }

    void setHousesPressurePtr(float* pressurePtr) { housespressure = pressurePtr; }

    // Member function to register a complaint
    void registerComplain(city& c); // Definition requires city and distributer to be defined
};


// --- Distributer Class ---
class distributer {
private:
    string managername;
    size_t managerpassword;
    string filename;

public:
    distributer(string name, string password, string filename)
        : managername(name), filename(filename) {
        managerpassword = encrypt(password);
    }

    string getManagername() const { return managername; }
    size_t getManagerpassword() const { return managerpassword; }

    // Corrected file handling for complaints
    void registercomplain(house* home) {
        ofstream file(filename, ios::app);
        if (file.is_open()) {
            file << home->getId() << endl;
            file << home->getOwnername() << endl;
            file << home->getComplain() << endl;
            file << "---" << endl; // Delimiter
            cout << "Complain registered successfully for House ID: " << home->getId() << endl;
        } else {
            cout << "Error: Could not open complaints file." << endl;
        }
        file.close();
    }

    void attendtocomplain() {
        ifstream file(filename);
        if (!file.is_open() || file.peek() == ifstream::traits_type::eof()) {
            cout << "No pending complaints." << endl;
            return;
        }

        vector<string> remaining_complaints;
        string line;
        char more = 'y';

        cout << "--- Attending to Complaints ---" << endl;

        while (more == 'y' || more == 'Y') {
            int id;
            string owner, complain_text, delimiter;

            if (file >> id) {
                file.ignore(); // consume newline
                getline(file, owner);
                getline(file, complain_text);
                getline(file, delimiter);

                cout << "\nComplaint from House ID: " << id << endl;
                cout << "Owner: " << owner << endl;
                cout << "Complaint: " << complain_text << endl;
                
                cout << "\nMark this complaint as resolved? (y/n): ";
                cin >> more;
                cin.ignore();

                if (more != 'y' && more != 'Y') {
                    // If not resolved, add it to the list of remaining complaints
                    remaining_complaints.push_back(to_string(id));
                    remaining_complaints.push_back(owner);
                    remaining_complaints.push_back(complain_text);
                } else {
                     cout << "Complaint marked as resolved." << endl;
                }
            } else {
                cout << "No more complaints to process." << endl;
                break;
            }
             cout << "\nAttend to next complaint? (y/n): ";
             cin >> more;
             cin.ignore();
        }

        // Read any remaining complaints from the original file
        int id;
        string owner, complain_text, delimiter;
        while(file >> id) {
             file.ignore();
             getline(file, owner);
             getline(file, complain_text);
             getline(file, delimiter);
             remaining_complaints.push_back(to_string(id));
             remaining_complaints.push_back(owner);
             remaining_complaints.push_back(complain_text);
        }

        file.close();

        // Rewrite the file with only unresolved complaints
        ofstream outfile(filename, ios::trunc);
        for (size_t i = 0; i < remaining_complaints.size(); i += 3) {
            outfile << remaining_complaints[i] << endl;
            outfile << remaining_complaints[i+1] << endl;
            outfile << remaining_complaints[i+2] << endl;
            outfile << "---" << endl;
        }
        outfile.close();

        cout << "\nComplaints file has been updated." << endl;
    }
};


// --- City Class ---
class city : public waterfocal {
private:
    string name;
    string managername;
    size_t managerpassword;
    unsigned int capacity;
    float housepressurecurrent;
    distributer* distributerptr;

public:
    vector<house> houselist;
    
    // Constructor
    city(string name, float minpressure, float maxpressure, unsigned int capacity, string managername, string password, distributer* dist_ptr)
        : name(name), capacity(capacity), managername(managername), housepressurecurrent(0), distributerptr(dist_ptr) {
        this->minpressure = minpressure;
        this->maxpressure = maxpressure;
        managerpassword = encrypt(password);
    }

    // Getters and Setters
    string getName() const { return name; }
    size_t getManagerpassword() const { return managerpassword; }
    distributer* getDistributerptr() const { return distributerptr; }
    float getHousepressurecurrent() const { return housepressurecurrent; }
    void setHousepressurecurrent(float pressure) { housepressurecurrent = pressure; }
    unsigned int getCapacity() const { return capacity; }
};

// Now we can define house::registerComplain
void house::registerComplain(city& c) {
    string complain_input;
    cout << "Enter Complain: ";
    // No cin.ignore() needed here if previous input was handled correctly
    getline(cin, complain_input);
    setComplain(complain_input);
    c.getDistributerptr()->registercomplain(this);
}


// --- Province Class ---
class province : public waterfocal {
private:
    string name;
    string managername;
    size_t managerpassword;

public:
    vector<city> cities;
    
    // Static member to hold all provinces
    static vector<province*> pro_list;

    // Constructor
    province(string name, float maxpressure, float minpressure, string managername, string managerpassword)
        : name(name), managername(managername) {
        this->maxpressure = maxpressure;
        this->minpressure = minpressure;
        this->managerpassword = encrypt(managerpassword);
        pro_list.push_back(this); // Add this instance to the static list
    }
    
    // Getters
    string getName() const { return name; }
    size_t getManagerpassword() const { return managerpassword; }

    void displayDetails() {
        cout << "--- Province Details ---" << endl;
        cout << "Name: " << name << endl;
        cout << "Manager Name: " << managername << endl;
        cout << "Cities connected: ";
        if (cities.empty()){
            cout << "None" << endl;
        } else {
            for (const auto& c : cities) {
                cout << c.getName() << " ";
            }
            cout << endl;
        }
        cout << "Water Pressure in Province Mainline: " << getPressureinobj() << " units" << endl;
        cout << "Flow Status: " << (getFlowOn() ? "ON" : "OFF") << endl;
    }
};

// Initialize static member
vector<province*> province::pro_list;


// --- Helper Functions to find objects ---
province* findprovince(const string& str) {
    for (auto* p : province::pro_list) {
        if (p->getName() == str) {
            return p;
        }
    }
    cout << "Error: Province '" << str << "' not found." << endl;
    return nullptr;
}

city* findCity(province& pro, const string& str) {
    for (auto& c : pro.cities) {
        if (c.getName() == str) {
            return &c;
        }
    }
    cout << "Error: City '" << str << "' not found in province '" << pro.getName() << "'." << endl;
    return nullptr;
}

house* findHouse(city& c, int id) {
    for (auto& h : c.houselist) {
        if (h.getId() == id) {
            return &h;
        }
    }
    cout << "Error: House with ID '" << id << "' not found." << endl;
    return nullptr;
}

// --- Water Flow Control Functions ---
void startFlow(province &pro) {
    if (pro.getFlowOn()) {
        cout << "Flow is already ON for province " << pro.getName() << "." << endl;
        return;
    }
    float avgpro = (pro.getMaxpressure() + pro.getMinpressure()) / 2.0f;
    pro.setPressureinobj(avgpro);
    pro.setFlowOn(true);

    for (auto &c : pro.cities) {
        float avgcity = (c.getMaxpressure() + c.getMinpressure()) / 2.0f;
        c.setPressureinobj(avgcity);
        c.setFlowOn(true);
        if (!c.houselist.empty()) {
            c.setHousepressurecurrent(avgcity / c.houselist.size());
        }
        for (auto &h : c.houselist) {
            h.setFlowon(true);
        }
    }
    cout << "Water flow started for province " << pro.getName() << "." << endl;
}

void emergencystop(province &pro) {
    if (!pro.getFlowOn()) {
        cout << "Flow is already OFF for province " << pro.getName() << "." << endl;
        return;
    }
    pro.setPressureinobj(0);
    pro.setFlowOn(false);
    for (auto &c : pro.cities) {
        c.setPressureinobj(0);
        c.setFlowOn(false);
        c.setHousepressurecurrent(0);
        for (auto &h : c.houselist) {
            h.setFlowon(false);
        }
    }
    cout << "Emergency Stop: Water flow stopped for the entire province " << pro.getName() << "." << endl;
}


// --- Registration and User Management Class ---
class registration {
private:
    struct user {
        string name;
        size_t password;
    };
    static vector<user> userdata;

public:
    void registerhouse(city &c) {
        if (c.getCapacity() <= c.houselist.size()) {
            cout << "Warning: City capacity reached. May cause issues in water circulation." << endl;
        }

        string ownername, address, pass;
        
        cout << "Enter Owner Name: ";
        getline(cin, ownername);
        cout << "Enter Address: ";
        getline(cin, address);
        cout << "Create a password for the user portal: ";
        getline(cin, pass);

        size_t passwordinput = encrypt(pass);

        // Add user to validation list
        userdata.push_back({ownername, passwordinput});

        house new_house(ownername, address, passwordinput);
        int new_id = c.houselist.empty() ? 1 : c.houselist.back().getId() + 1;
        new_house.setId(new_id);
        
        float current_pressure = c.getHousepressurecurrent();
        new_house.setHousesPressurePtr(&current_pressure);
        
        c.houselist.push_back(new_house);

        cout << "\nHouse registered successfully!" << endl;
        cout << "Owner: " << ownername << " | Assigned House ID: " << new_id << endl;
    }

    bool validateUser(const string& name, const string& password) {
        size_t encrypted_pass = encrypt(password);
        for (const auto& u : userdata) {
            if (u.name == name) {
                if (u.password == encrypted_pass) {
                    return true;
                }
                cout << "Password incorrect." << endl;
                return false;
            }
        }
        cout << "User not found." << endl;
        return false;
    }
};

// Initialize static user data
vector<registration::user> registration::userdata;


// --- Main Function ---
int main() {
    registration regis;
    // --- Initial Data Setup ---
    distributer distributer1("Hassan", "asd", "distributer1_complaints.txt");
    distributer distributer2("Mustafa", "asd", "distributer2_complaints.txt");

    province Punjab("Punjab", 100000, 10000, "Kinza", "asd");
    province Sindh("Sindh", 200000, 20000, "Laiba", "asd");

    city Islamabad("Islamabad", 20000, 0, 800, "Kinza", "asd", &distributer2);
    city Karachi("Karachi", 10000, 0, 1000, "Laiba", "asd", &distributer1);

    Punjab.cities.push_back(Islamabad);
    Sindh.cities.push_back(Karachi);

    cout << "--- Welcome to the Water Board Management System ---" << endl;
    
    // Main application loop
    while (true) {
        clearScreen();
        cout << "--- Authority Selection ---" << endl;
        cout << "1) User Login" << endl;
        cout << "2) City Board Manager Login" << endl;
        cout << "3) Province Board Manager Login" << endl;
        cout << "4) Distributer Login" << endl;
        cout << "5) Exit" << endl;
        cout << "---------------------------" << endl;
        cout << "Select your authority: ";

        int loginChoice;
        cin >> loginChoice;
        cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Important to clear buffer after cin

        if (loginChoice == 5) {
            cout << "Exiting system. Goodbye!" << endl;
            break;
        }
        if (cin.fail() || loginChoice < 1 || loginChoice > 5) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input. Please try again." << endl;
            pressAnyKey();
            continue;
        }

        clearScreen();
        cout << "--- Login Page ---" << endl;
        string name, password;
        cout << "Enter your name: ";
        getline(cin, name);
        cout << "Enter your password: ";
        getline(cin, password);

        // --- User Type Specific Logic ---
        switch (loginChoice) {
            // CASE 1: USER
            case 1: {
                if (!regis.validateUser(name, password)) {
                    cout << "Login failed." << endl;
                    pressAnyKey();
                    continue; // Go back to main menu
                }
                
                cout << "\nLogin Successful! Welcome " << name << "!" << endl;
                
                // Get user's location
                cout << "Enter your province: ";
                string pro_name;
                getline(cin, pro_name);
                province* userprovince = findprovince(pro_name);
                if (!userprovince) { pressAnyKey(); continue; }
                
                cout << "Enter your city: ";
                string city_name;
                getline(cin, city_name);
                city* usercity = findCity(*userprovince, city_name);
                if (!usercity) { pressAnyKey(); continue; }

                cout << "Enter your House ID: ";
                int house_id;
                cin >> house_id;
                cin.ignore();
                house* userhouse = findHouse(*usercity, house_id);
                if(!userhouse || userhouse->getOwnername() != name){
                     cout << "Authentication failed: House ID does not match user." << endl;
                     pressAnyKey();
                     continue;
                }

                // User menu loop
                bool userMenuActive = true;
                while (userMenuActive) {
                    clearScreen();
                    cout << "--- User Dashboard ---" << endl;
                    cout << "Welcome, " << name << " (House ID: " << userhouse->getId() << ")" << endl;
                    cout << "Water flow is currently: " << (userhouse->getFlowon() ? "ON" : "OFF") << endl;
                    cout << "----------------------" << endl;
                    cout << "1) Register a complaint" << endl;
                    cout << "2) Return to main menu" << endl;
                    cout << "----------------------" << endl;
                    cout << "Choice: ";
                    int userchoice;
                    cin >> userchoice;
                    cin.ignore();

                    switch (userchoice) {
                        case 1:
                            userhouse->registerComplain(*usercity);
                            break;
                        case 2:
                            userMenuActive = false;
                            break;
                        default:
                            cout << "Invalid choice. Please try again." << endl;
                    }
                    if (userMenuActive) pressAnyKey();
                }
                break;
            }
            // CASE 2: CITY MANAGER
            case 2: {
                 cout << "Enter province you manage in: ";
                 string pro_name;
                 getline(cin, pro_name);
                 province* managed_province = findprovince(pro_name);
                 if (!managed_province) { pressAnyKey(); continue; }

                 cout << "Enter city you manage: ";
                 string city_name;
                 getline(cin, city_name);
                 city* managed_city = findCity(*managed_province, city_name);
                 if (!managed_city || managed_city->getManagerpassword() != encrypt(password)) {
                     cout << "Login failed: Incorrect city, name, or password." << endl;
                     pressAnyKey();
                     continue;
                 }
                 
                 // City Manager menu loop
                 bool cityMenuActive = true;
                 while(cityMenuActive) {
                    clearScreen();
                    cout << "--- City Manager Dashboard (" << managed_city->getName() << ") ---" << endl;
                    cout << "1) Register a new house" << endl;
                    cout << "2) View all houses" << endl;
                    cout << "3) Return to main menu" << endl;
                    cout << "-----------------------------------" << endl;
                    cout << "Choice: ";
                    int citychoice;
                    cin >> citychoice;
                    cin.ignore();

                    switch(citychoice) {
                        case 1:
                            regis.registerhouse(*managed_city);
                            break;
                        case 2:
                             cout << "\n--- Houses in " << managed_city->getName() << " ---" << endl;
                             if(managed_city->houselist.empty()){
                                 cout << "No houses registered." << endl;
                             } else {
                                for(const auto& h : managed_city->houselist){
                                    cout << "ID: " << h.getId() << ", Owner: " << h.getOwnername() << endl;
                                }
                             }
                             break;
                        case 3:
                            cityMenuActive = false;
                            break;
                        default:
                            cout << "Invalid choice." << endl;
                    }
                    if(cityMenuActive) pressAnyKey();
                 }
                 break;
            }
            // CASE 3: PROVINCE MANAGER
            case 3: {
                cout << "Enter province you manage: ";
                string pro_name;
                getline(cin, pro_name);
                province* managed_province = findprovince(pro_name);
                if (!managed_province || managed_province->getManagerpassword() != encrypt(password)) {
                    cout << "Login failed: Incorrect province, name, or password." << endl;
                    pressAnyKey();
                    continue;
                }

                // Province Manager menu loop
                bool provinceMenuActive = true;
                while(provinceMenuActive){
                    clearScreen();
                    cout << "--- Province Manager Dashboard (" << managed_province->getName() << ") ---" << endl;
                    cout << "1) Display Province Details" << endl;
                    cout << "2) Start Water Flow for Province" << endl;
                    cout << "3) Emergency Stop for Province" << endl;
                    cout << "4) Return to main menu" << endl;
                    cout << "--------------------------------------" << endl;
                    cout << "Choice: ";
                    int prochoice;
                    cin >> prochoice;
                    cin.ignore();

                    switch(prochoice){
                        case 1:
                            managed_province->displayDetails();
                            break;
                        case 2:
                            startFlow(*managed_province);
                            break;
                        case 3:
                            emergencystop(*managed_province);
                            break;
                        case 4:
                            provinceMenuActive = false;
                            break;
                        default:
                             cout << "Invalid choice." << endl;
                    }
                    if(provinceMenuActive) pressAnyKey();
                }
                break;
            }
             // CASE 4: DISTRIBUTER
            case 4: {
                cout << "Enter your province: ";
                string pro_name;
                getline(cin, pro_name);
                province* dist_province = findprovince(pro_name);
                if (!dist_province) { pressAnyKey(); continue; }
                
                cout << "Enter your city: ";
                string city_name;
                getline(cin, city_name);
                city* dist_city = findCity(*dist_province, city_name);
                if (!dist_city) { pressAnyKey(); continue; }

                distributer* dist_ptr = dist_city->getDistributerptr();
                if(!dist_ptr || dist_ptr->getManagername() != name || dist_ptr->getManagerpassword() != encrypt(password)){
                    cout << "Login Failed: Incorrect details for this distributer location." << endl;
                    pressAnyKey();
                    continue;
                }
                
                bool distMenuActive = true;
                while(distMenuActive){
                    clearScreen();
                    cout << "--- Distributer Dashboard (" << dist_city->getName() << ") ---" << endl;
                    cout << "1) Attend to complaints" << endl;
                    cout << "2) Return to main menu" << endl;
                    cout << "---------------------------------" << endl;
                    cout << "Choice: ";
                    int distchoice;
                    cin >> distchoice;
                    cin.ignore();

                    switch(distchoice){
                        case 1:
                            dist_ptr->attendtocomplain();
                            break;
                        case 2:
                            distMenuActive = false;
                            break;
                        default:
                            cout << "Invalid choice." << endl;
                    }
                    if(distMenuActive) pressAnyKey();
                }
                break;
            }
        }
    }

    // Cleanup dynamically allocated provinces
    for (auto* p : province::pro_list) {
        delete p;
    }
    province::pro_list.clear();
    
    return 0;
}