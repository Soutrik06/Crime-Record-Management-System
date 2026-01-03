#include <iostream>
#include <fstream>
#include <vector>
#include <string>

#include <iomanip>
#include <bits/stdc++.h>


using namespace std;

// ==================== BASE CLASS ====================

class CrimeRecord {
protected:
    string crimeID;
    string crimeType;
    string location;
    string description;
    string dateOfCrime;
    string status;
    
public:
    CrimeRecord() : crimeID(""), crimeType(""), location(""), 
                   description(""), dateOfCrime(""), status("Open") {}
    
    CrimeRecord(string id, string type, string loc, string desc, string date) 
        : crimeID(id), crimeType(type), location(loc), description(desc), 
          dateOfCrime(date), status("Open") {}
    
    virtual ~CrimeRecord() {}
    
    // Getters

    string getCrimeID() const { return crimeID; }
    string getCrimeType() const { return crimeType; }
    string getLocation() const { return location; }
    string getDescription() const { return description; }
    string getDateOfCrime() const { return dateOfCrime; }
    string getStatus() const { return status; }
    
    // Setters

    void setCrimeID(string id) { crimeID = id; }
    void setCrimeType(string type) { crimeType = type; }
    void setLocation(string loc) { location = loc; }
    void setDescription(string desc) { description = desc; }
    void setDateOfCrime(string date) { dateOfCrime = date; }
    void setStatus(string s) { status = s; }
    
    // Virtual methods

    virtual void display() const {
        cout << "\n========== CRIME RECORD ==========" << endl;
        cout << "Crime ID: " << crimeID << endl;
        cout << "Type: " << crimeType << endl;
        cout << "Location: " << location << endl;
        cout << "Description: " << description << endl;
        cout << "Date: " << dateOfCrime << endl;
        cout << "Status: " << status << endl;
    }
    
    virtual string getRecordDetails() const {
        return crimeID + "|" + crimeType + "|" + location + "|" + 
               description + "|" + dateOfCrime + "|" + status;
    }
};

// ==================== DERIVED CLASS: VIOLENT CRIME ====================

class ViolentCrime : public CrimeRecord {
private:
    string weaponUsed;
    int numberOfVictims;
    string injurySeverity;
    
public:
    ViolentCrime() : CrimeRecord(), weaponUsed(""), numberOfVictims(0), injurySeverity("") {}
    
    ViolentCrime(string id, string type, string loc, string desc, string date,
                 string weapon, int victims, string severity)
        : CrimeRecord(id, type, loc, desc, date), weaponUsed(weapon), 
          numberOfVictims(victims), injurySeverity(severity) {}
    
    ~ViolentCrime() {}
    
    // Getters

    string getWeaponUsed() const { return weaponUsed; }
    int getNumberOfVictims() const { return numberOfVictims; }
    string getInjurySeverity() const { return injurySeverity; }
    
    // Setters

    void setWeaponUsed(string weapon) { weaponUsed = weapon; }
    void setNumberOfVictims(int victims) { numberOfVictims = victims; }
    void setInjurySeverity(string severity) { injurySeverity = severity; }
    
    void display() const override {
        CrimeRecord::display();
        cout << "Weapon Used: " << weaponUsed << endl;
        cout << "Number of Victims: " << numberOfVictims << endl;
        cout << "Injury Severity: " << injurySeverity << endl;
        cout << "================================\n" << endl;
    }
    
    string getRecordDetails() const override {
        return CrimeRecord::getRecordDetails() + "|VIOLENT|" + weaponUsed + 
               "|" + to_string(numberOfVictims) + "|" + injurySeverity;
    }
};

// ==================== DERIVED CLASS: PROPERTY CRIME ====================

class PropertyCrime : public CrimeRecord {
private:
    string propertyType;
    double estimatedLoss;
    bool recoveryStatus;
    
public:
    PropertyCrime() : CrimeRecord(), propertyType(""), estimatedLoss(0.0), recoveryStatus(false) {}
    
    PropertyCrime(string id, string type, string loc, string desc, string date,
                  string propType, double loss, bool recovered)
        : CrimeRecord(id, type, loc, desc, date), propertyType(propType), 
          estimatedLoss(loss), recoveryStatus(recovered) {}
    
    ~PropertyCrime() {}
    
    // Getters

    string getPropertyType() const { return propertyType; }
    double getEstimatedLoss() const { return estimatedLoss; }
    bool getRecoveryStatus() const { return recoveryStatus; }
    
    // Setters

    void setPropertyType(string type) { propertyType = type; }
    void setEstimatedLoss(double loss) { estimatedLoss = loss; }
    void setRecoveryStatus(bool recovered) { recoveryStatus = recovered; }
    
    void display() const override {
        CrimeRecord::display();
        cout << "Property Type: " << propertyType << endl;
        cout << "Estimated Loss: $" << fixed << setprecision(2) << estimatedLoss << endl;
        cout << "Recovery Status: " << (recoveryStatus ? "Recovered" : "Not Recovered") << endl;
        cout << "================================\n" << endl;
    }
    
    string getRecordDetails() const override {
        return CrimeRecord::getRecordDetails() + "|PROPERTY|" + propertyType + 
               "|" + to_string(estimatedLoss) + "|" + (recoveryStatus ? "Yes" : "No");
    }
};

// ==================== SUSPECT CLASS ====================

class Suspect {
private:
    string suspectID;
    string fullName;
    string description;
    vector<string> associatedCrimes;
    
public:
    Suspect() : suspectID(""), fullName(""), description("") {}
    
    Suspect(string id, string name, string desc) 
        : suspectID(id), fullName(name), description(desc) {}
    
    ~Suspect() {}
    
    // Getters
    string getSuspectID() const { return suspectID; }
    string getFullName() const { return fullName; }
    string getDescription() const { return description; }
    vector<string> getAssociatedCrimes() const { return associatedCrimes; }
    
    // Setters
    void setSuspectID(string id) { suspectID = id; }
    void setFullName(string name) { fullName = name; }
    void setDescription(string desc) { description = desc; }
    
    void addAssociatedCrime(string crimeID) {
        associatedCrimes.push_back(crimeID);
    }
    
    void display() const {
        cout << "\n========== SUSPECT RECORD ==========" << endl;
        cout << "Suspect ID: " << suspectID << endl;
        cout << "Name: " << fullName << endl;
        cout << "Description: " << description << endl;
        cout << "Associated Crimes: ";
        if (associatedCrimes.empty()) {
            cout << "None" << endl;
        } else {
            for (size_t i = 0; i < associatedCrimes.size(); i++) {
                cout << associatedCrimes[i];
                if (i < associatedCrimes.size() - 1) cout << ", ";
            }
            cout << endl;
        }
        cout << "===================================\n" << endl;
    }
};

// ==================== DATABASE MANAGER CLASS ====================

class CrimeDatabase {
private:
    vector<CrimeRecord*> crimes;
    vector<Suspect> suspects;
    static int crimeCounter;
    static int suspectCounter;
    
public:
    CrimeDatabase() {}
    
    ~CrimeDatabase() {
        for (auto crime : crimes) {
            delete crime;
        }
        crimes.clear();
    }
    
    // Add Crime Records

    void addViolentCrime(string type, string location, string description, 
                       string date, string weapon, int victims, string severity) {
        string crimeID = "CRIME_V_" + to_string(++crimeCounter);
        ViolentCrime* vc = new ViolentCrime(crimeID, type, location, description, 
                                            date, weapon, victims, severity);
        crimes.push_back(vc);
        cout << "\n✓ Violent Crime added successfully with ID: " << crimeID << endl;
    }
    
    void addPropertyCrime(string type, string location, string description, 
                         string date, string propertyType, double loss, bool recovered) {
        string crimeID = "CRIME_P_" + to_string(++crimeCounter);
        PropertyCrime* pc = new PropertyCrime(crimeID, type, location, description, 
                                              date, propertyType, loss, recovered);
        crimes.push_back(pc);
        cout << "\n✓ Property Crime added successfully with ID: " << crimeID << endl;
    }
    
    // Add Suspect

    void addSuspect(string name, string description) {
        string suspectID = "SUSPECT_" + to_string(++suspectCounter);
        Suspect suspect(suspectID, name, description);
        suspects.push_back(suspect);
        cout << "\n✓ Suspect added successfully with ID: " << suspectID << endl;
    }
    
    // Search Functions

    CrimeRecord* searchCrimeByCrimeID(const string& crimeID) {
        for (auto crime : crimes) {
            if (crime->getCrimeID() == crimeID) {
                return crime;
            }
        }
        return nullptr;
    }
    
    Suspect* searchSuspectBySuspectID(const string& suspectID) {
        for (auto& suspect : suspects) {
            if (suspect.getSuspectID() == suspectID) {
                return &suspect;
            }
        }
        return nullptr;
    }
    
    Suspect* searchSuspectByName(const string& name) {
        for (auto& suspect : suspects) {
            if (suspect.getFullName() == name) {
                return &suspect;
            }
        }
        return nullptr;
    }
    
    // Display All Records

    void displayAllCrimes() const {
        if (crimes.empty()) {
            cout << "\n*** No crime records in database ***\n" << endl;
            return;
        }
        cout << "\n======== ALL CRIME RECORDS ========\n" << endl;
        for (auto crime : crimes) {
            crime->display();
        }
    }
    
    void displayAllSuspects() const {
        if (suspects.empty()) {
            cout << "\n*** No suspect records in database ***\n" << endl;
            return;
        }
        cout << "\n======== ALL SUSPECT RECORDS ========\n" << endl;
        for (const auto& suspect : suspects) {
            suspect.display();
        }
    }
    
    // Update Crime Status

    void updateCrimeStatus(const string& crimeID, const string& newStatus) {

        CrimeRecord* crime = searchCrimeByCrimeID(crimeID);

        if (crime != nullptr) {
            crime->setStatus(newStatus);
            cout << "\n✓ Crime status updated to: " << newStatus << endl;
        } else {
            cout << "\n✗ Crime record not found!" << endl;
        }

    }
    
    // Delete Crime Record

    void deleteCrimeRecord(const string& crimeID) {

        for (auto it = crimes.begin(); it != crimes.end(); ++it) {
            if ((*it)->getCrimeID() == crimeID) {
                delete *it;
                crimes.erase(it);
                cout << "\n✓ Crime record deleted successfully!" << endl;
                return;
            }
        }

        cout << "\n✗ Crime record not found!" << endl;
    }
    
    // Link Suspect to Crime

    void linkSuspectToCrime(const string& suspectID, const string& crimeID) {

        Suspect* suspect = searchSuspectBySuspectID(suspectID);
        CrimeRecord* crime = searchCrimeByCrimeID(crimeID);
        
        if (suspect != nullptr && crime != nullptr) {
            suspect->addAssociatedCrime(crimeID);
            cout << "\n✓ Suspect linked to crime successfully!" << endl;
        } else {
            cout << "\n✗ Suspect or Crime not found!" << endl;
        }

    }
    
    // Save to File

    void saveToFile(const string& filename) {

        ofstream file(filename);

        if (!file.is_open()) {
            cout << "\n✗ Error opening file for writing!" << endl;
            return;
        }
        
        file << "===== CRIME DATABASE BACKUP =====" << endl;
        file << "Crimes: " << crimes.size() << endl;
        file << "Suspects: " << suspects.size() << endl;
        file << "================================" << endl << endl;
        
        file << "===== CRIME RECORDS =====" << endl;

        for (const auto& crime : crimes) {
            file << crime->getRecordDetails() << endl;
        }
        
        file << "\n===== SUSPECT RECORDS =====" << endl;
        for (const auto& suspect : suspects) {
            file << suspect.getSuspectID() << "|" << suspect.getFullName() << "|" 
                 << suspect.getDescription() << endl;
        }
        
        file.close();
        cout << "\n✓ Database saved to file: " << filename << endl;

    }
    
    // Statistics

    void displayStatistics() const {

        cout << "\n========== DATABASE STATISTICS ==========" << endl;
        cout << "Total Crime Records: " << crimes.size() << endl;
        cout << "Total Suspects: " << suspects.size() << endl;
        
        int violentCount = 0, propertyCount = 0;
        for (const auto& crime : crimes) {
            if (dynamic_cast<ViolentCrime*>(crime) != nullptr) {
                violentCount++;
            } else if (dynamic_cast<PropertyCrime*>(crime) != nullptr) {
                propertyCount++;
            }
        }
        
        cout << "Violent Crimes: " << violentCount << endl;
        cout << "Property Crimes: " << propertyCount << endl;
        cout << "========================================\n" << endl;
    }
};

// Initialize static members
int CrimeDatabase::crimeCounter = 0;
int CrimeDatabase::suspectCounter = 0;

// ==================== USER INTERFACE ====================

class CrimeManagementSystem {
private:
    CrimeDatabase database;
    
public:
    CrimeManagementSystem() {}
    
    void displayMainMenu() {

        cout << "\n" << endl;
        cout << "    CRIME RECORD DATABASE SYSTEM        " << endl;
        cout << "" << endl;
        cout << "\n1.  Add Crime Record (Violent)" << endl;
        cout << "2.  Add Crime Record (Property)" << endl;
        cout << "3.  Add Suspect" << endl;
        cout << "4.  Display All Crime Records" << endl;
        cout << "5.  Display All Suspects" << endl;
        cout << "6.  Search Crime by ID" << endl;
        cout << "7.  Search Suspect by ID" << endl;
        cout << "8.  Update Crime Status" << endl;
        cout << "9.  Link Suspect to Crime" << endl;
        cout << "10. Delete Crime Record" << endl;
        cout << "11. Display Statistics" << endl;
        cout << "12. Save Database to File" << endl;
        cout << "13. Exit" << endl;
        cout << "\nEnter your choice (1-13): ";

    }
    
    void run() {

        int choice;
        bool running = true;
        
        while (running) {
            displayMainMenu();
            cin >> choice;
            cin.ignore();
            
            switch (choice) {

                case 1: {
                    string type, location, description, date, weapon, severity;
                    int victims;
                    
                    cout << "\n--- Add Violent Crime ---" << endl;
                    cout << "Crime Type: "; getline(cin, type);
                    cout << "Location: "; getline(cin, location);
                    cout << "Description: "; getline(cin, description);
                    cout << "Date (DD/MM/YYYY): "; getline(cin, date);
                    cout << "Weapon Used: "; getline(cin, weapon);
                    cout << "Number of Victims: "; cin >> victims;
                    cin.ignore();
                    cout << "Injury Severity (Minor/Moderate/Severe): "; getline(cin, severity);
                    
                    database.addViolentCrime(type, location, description, date, weapon, victims, severity);
                    break;
                }
                
                case 2: {

                    string type, location, description, date, propertyType;
                    double loss;
                    int recovered;
                    
                    cout << "\n--- Add Property Crime ---" << endl;
                    cout << "Crime Type: "; getline(cin, type);
                    cout << "Location: "; getline(cin, location);
                    cout << "Description: "; getline(cin, description);
                    cout << "Date (DD/MM/YYYY): "; getline(cin, date);
                    cout << "Property Type: "; getline(cin, propertyType);
                    cout << "Estimated Loss ($): "; cin >> loss;
                    cout << "Recovered? (1=Yes, 0=No): "; cin >> recovered;
                    cin.ignore();
                    
                    database.addPropertyCrime(type, location, description, date, propertyType, loss, recovered);
                    break;
                }
                
                case 3: {


                    string name, description;
                    cout << "\n--- Add Suspect ---" << endl;
                    cout << "Full Name: "; getline(cin, name);
                    cout << "Description: "; getline(cin, description);
                    database.addSuspect(name, description);
                    break;
                }
                
                case 4: {

                    database.displayAllCrimes();
                    break;
                }
                
                case 5: {

                    database.displayAllSuspects();
                    break;
                }
                
                case 6: {

                    string crimeID;
                    cout << "\nEnter Crime ID: "; getline(cin, crimeID);
                    CrimeRecord* crime = database.searchCrimeByCrimeID(crimeID);
                    if (crime != nullptr) {
                        crime->display();
                    } else {
                        cout << "\n✗ Crime not found!" << endl;
                    }
                    break;

                }
                
                case 7: {
                    string suspectID;
                    cout << "\nEnter Suspect ID: "; getline(cin, suspectID);
                    Suspect* suspect = database.searchSuspectBySuspectID(suspectID);
                    if (suspect != nullptr) {
                        suspect->display();
                    } else {
                        cout << "\n✗ Suspect not found!" << endl;
                    }
                    break;
                }
                
                case 8: {
                    string crimeID, newStatus;
                    cout << "\nEnter Crime ID: "; getline(cin, crimeID);
                    cout << "New Status (Open/Closed/Under Investigation): "; getline(cin, newStatus);
                    database.updateCrimeStatus(crimeID, newStatus);
                    break;
                }
                
                case 9: {
                    string suspectID, crimeID;
                    cout << "\nEnter Suspect ID: "; getline(cin, suspectID);
                    cout << "Enter Crime ID: "; getline(cin, crimeID);
                    database.linkSuspectToCrime(suspectID, crimeID);
                    break;
                }
                
                case 10: {
                    string crimeID;
                    cout << "\nEnter Crime ID to delete: "; getline(cin, crimeID);
                    database.deleteCrimeRecord(crimeID);
                    break;
                }
                
                case 11: {
                    database.displayStatistics();
                    break;
                }
                
                case 12: {
                    string filename;
                    cout << "\nEnter filename: "; getline(cin, filename);
                    database.saveToFile(filename);
                    break;
                }
                
                case 13: {
                    cout << "\n" << endl;
                    cout << "    Thank you for using Crime DB!       " << endl;
                    cout << "           Program Exiting...           " << endl;
                    cout << "\n" << endl;
                    running = false;
                    break;
                }
                
                default: {
                    cout << "\n✗ Invalid choice! Please try again." << endl;
                }
            }
        }
    }
};

// ==================== MAIN FUNCTION ====================
int main() {

    CrimeManagementSystem system;
    system.run();
    return 0;
    
}



