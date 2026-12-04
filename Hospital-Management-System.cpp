#include <iostream>
#include <string>
#include <vector>
#include <queue>
#include <functional>
#include <fstream>
#include <iomanip>
#include <limits>
#include <sstream>
#include <stdexcept>

using namespace std;

// Check-up information
struct Checkup {
    string date;
    string time;
    string note;
};

// Treatment and medical information
struct Treatment {
    string date;
    string symptoms;
    string treatmentInfo;
    string recommendation;
};

// Patient information
class Patient {
public:
    int id = 0;
    string name;
    int age = 0;
    string gender;
    string phone;
    string address;

    // 1 = High, 2 = Medium, 3 = Low.
    // Priority is entered by authorized hospital staff.
    int priority = 3;

    double totalBill = 0.0;
    bool billPaid = false;

    vector<Checkup> checkups;
    vector<Treatment> treatments;
};

// One linked-list node stores one Patient
struct Node {
    Patient data;
    Node* next;

    Node(const Patient& patient) {
        data = patient;
        next = nullptr;
    }
};

class HospitalSystem {
private:
    Node* head;
    queue<int> checkupQueue;

    Node* findNode(int patientID) {
        Node* current = head;

        while (current != nullptr) {
            if (current->data.id == patientID) {
                return current;
            }
            current = current->next;
        }

        return nullptr;
    }

    const Node* findNode(int patientID) const {
        const Node* current = head;

        while (current != nullptr) {
            if (current->data.id == patientID) {
                return current;
            }
            current = current->next;
        }

        return nullptr;
    }

    int readInt(const string& prompt) const {
        while (true) {
            cout << prompt;
            string line;
            getline(cin, line);

            try {
                size_t pos;
                int value = stoi(line, &pos);
                if (pos == line.size()) {
                    return value;
                }
            } catch (...) {
                // Ask again when the input is not an integer.
            }

            cout << "Please enter a valid whole number.\n";
        }
    }

    double readDouble(const string& prompt) {
        while (true) {
            cout << prompt;
            string line;
            getline(cin, line);

            try {
                size_t pos;
                double value = stod(line, &pos);
                if (pos == line.size() && value >= 0) {
                    return value;
                }
            } catch (...) {
                // Ask again when the input is not a valid number.
            }

            cout << "Please enter a valid non-negative amount.\n";
        }
    }

    string readText(const string& prompt) {
        cout << prompt;
        string value;
        getline(cin, value);
        return value;
    }

    void appendPatient(const Patient& patient) {
        Node* newNode = new Node(patient);

        if (head == nullptr) {
            head = newNode;
            return;
        }

        Node* current = head;
        while (current->next != nullptr) {
            current = current->next;
        }

        current->next = newNode;
    }

    void showPatient(const Patient& p) const {
        cout << "\n----------------------------------\n";
        cout << "Patient ID : " << p.id << '\n';
        cout << "Name       : " << p.name << '\n';
        cout << "Age        : " << p.age << '\n';
        cout << "Gender     : " << p.gender << '\n';
        cout << "Phone      : " << p.phone << '\n';
        cout << "Address    : " << p.address << '\n';
        cout << "Priority   : " << priorityName(p.priority) << '\n';
        cout << "Total bill : " << fixed << setprecision(2)
             << p.totalBill << '\n';
        cout << "Payment    : " << (p.billPaid ? "Paid" : "Unpaid") << '\n';
        cout << "----------------------------------\n";
    }

    string priorityName(int priority) const {
        if (priority == 1) return "High";
        if (priority == 2) return "Medium";
        return "Low";
    }

    void saveToFile() const {
        ofstream out("patients.csv");

        if (!out) {
            cout << "Error: cannot open patients.csv for saving.\n";
            return;
        }

        // Each patient begins with the word PATIENT.
        for (Node* current = head; current != nullptr; current = current->next) {
            const Patient& p = current->data;

            out << "PATIENT "
                << p.id << ' '
                << quoted(p.name) << ' '
                << p.age << ' '
                << quoted(p.gender) << ' '
                << quoted(p.phone) << ' '
                << quoted(p.address) << ' '
                << p.priority << ' '
                << p.totalBill << ' '
                << p.billPaid << ' '
                << p.checkups.size() << '\n';

            for (const Checkup& c : p.checkups) {
                out << "CHECKUP "
                    << quoted(c.date) << ' '
                    << quoted(c.time) << ' '
                    << quoted(c.note) << '\n';
            }

            out << "TREATMENTS " << p.treatments.size() << '\n';

            for (const Treatment& t : p.treatments) {
                out << "TREATMENT "
                    << quoted(t.date) << ' '
                    << quoted(t.symptoms) << ' '
                    << quoted(t.treatmentInfo) << ' '
                    << quoted(t.recommendation) << '\n';
            }
        }

        out.close();
    }

    void loadFromFile() {
        ifstream in("patient.csv");

        if (!in) {
            // It is normal for the file not to exist on the first run.
            return;
        }

        string recordType;

        while (in >> recordType) {
            if (recordType != "PATIENT") {
                cout << "Warning: unexpected data in patient.cvs.\n";
                break;
            }

            Patient p;
            size_t checkupCount = 0;
            int paid = 0;

            if (!(in >> p.id
                     >> quoted(p.name)
                     >> p.age
                     >> quoted(p.gender)
                     >> quoted(p.phone)
                     >> quoted(p.address)
                     >> p.priority
                     >> p.totalBill
                     >> paid
                     >> checkupCount)) {
                cout << "Warning: could not read a patient record.\n";
                break;
            }

            p.billPaid = (paid != 0);

            bool recordOK = true;

            for (size_t i = 0; i < checkupCount; ++i) {
                Checkup c;
                string type;

                if (!(in >> type
                         >> quoted(c.date)
                         >> quoted(c.time)
                         >> quoted(c.note)) || type != "CHECKUP") {
                    recordOK = false;
                    break;
                }

                p.checkups.push_back(c);
            }

            if (!recordOK) {
                cout << "Warning: incomplete check-up data.\n";
                break;
            }

            size_t treatmentCount = 0;
            if (!(in >> recordType >> treatmentCount) ||
                recordType != "TREATMENTS") {
                cout << "Warning: could not read treatment count.\n";
                break;
            }

            for (size_t i = 0; i < treatmentCount; ++i) {
                Treatment t;
                string type;

                if (!(in >> type
                         >> quoted(t.date)
                         >> quoted(t.symptoms)
                         >> quoted(t.treatmentInfo)
                         >> quoted(t.recommendation)) ||
                    type != "TREATMENT") {
                    recordOK = false;
                    break;
                }

                p.treatments.push_back(t);
            }

            if (!recordOK) {
                cout << "Warning: incomplete treatment data.\n";
                break;
            }

            appendPatient(p);
        }

        in.close();
    }

public:
    HospitalSystem() {
        head = nullptr;
        loadFromFile();
    }

    // Prevent accidental copying of the linked-list owner.
    HospitalSystem(const HospitalSystem&) = delete;
    HospitalSystem& operator=(const HospitalSystem&) = delete;

    ~HospitalSystem() {
        saveToFile();
        clearList();
    }

    void clearList() {
        Node* current = head;

        while (current != nullptr) {
            Node* nextNode = current->next;
            delete current;
            current = nextNode;
        }

        head = nullptr;
    }

    void addPatient() {
        Patient p;

        cout << "\n===== REGISTER NEW PATIENT =====\n";

        p.id = readInt("Enter patient ID: ");

        if (p.id <= 0) {
            cout << "Patient ID must be greater than zero.\n";
            return;
        }

        if (findNode(p.id) != nullptr) {
            cout << "This patient ID already exists.\n";
            return;
        }

        p.name = readText("Enter name: ");
        p.age = readInt("Enter age: ");

        if (p.age < 0) {
            cout << "Age cannot be negative.\n";
            return;
        }

        p.gender = readText("Enter gender: ");
        p.phone = readText("Enter phone: ");
        p.address = readText("Enter address: ");

        appendPatient(p);
        saveToFile();

        cout << "Patient registered successfully.\n";
    }

    void displayPatients() const {
        cout << "\n===== ALL PATIENTS =====\n";

        if (head == nullptr) {
            cout << "No patient records found.\n";
            return;
        }

        Node* current = head;
        while (current != nullptr) {
            showPatient(current->data);
            current = current->next;
        }
    }

    void searchPatient() const {
        cout << "\n===== SEARCH PATIENT =====\n";
        int id = readInt("Enter patient ID: ");

        Node* current = head;
        while (current != nullptr) {
            if (current->data.id == id) {
                showPatient(current->data);
                return;
            }
            current = current->next;
        }

        cout << "Patient not found.\n";
    }

    void updatePatient() {
        cout << "\n===== UPDATE PATIENT =====\n";
        int id = readInt("Enter patient ID to update: ");

        Node* node = findNode(id);

        if (node == nullptr) {
            cout << "Patient not found.\n";
            return;
        }

        Patient& p = node->data;

        cout << "Press Enter to keep the current value.\n";

        string value;

        value = readText("Name [" + p.name + "]: ");
        if (!value.empty()) p.name = value;

        value = readText("Gender [" + p.gender + "]: ");
        if (!value.empty()) p.gender = value;

        value = readText("Phone [" + p.phone + "]: ");
        if (!value.empty()) p.phone = value;

        value = readText("Address [" + p.address + "]: ");
        if (!value.empty()) p.address = value;

        value = readText("Age [" + to_string(p.age) + "]: ");
        if (!value.empty()) {
            try {
                size_t pos;
                int newAge = stoi(value, &pos);
                if (pos == value.size() && newAge >= 0) {
                    p.age = newAge;
                } else {
                    cout << "Invalid age; keeping old age.\n";
                }
            } catch (...) {
                cout << "Invalid age; keeping old age.\n";
            }
        }

        saveToFile();
        cout << "Patient information updated.\n";
    }

    void deletePatient() {
        cout << "\n===== DELETE PATIENT =====\n";
        int id = readInt("Enter patient ID to delete: ");

        Node* current = head;
        Node* previous = nullptr;

        while (current != nullptr && current->data.id != id) {
            previous = current;
            current = current->next;
        }

        if (current == nullptr) {
            cout << "Patient not found.\n";
            return;
        }

        if (previous == nullptr) {
            head = current->next;
        } else {
            previous->next = current->next;
        }

        delete current;
        saveToFile();

        cout << "Patient deleted successfully.\n";
        cout << "Note: old entries for this ID may still be in the temporary "
                "check-up queue until they reach the front.\n";
    }

    void manageCheckup() {
        cout << "\n===== CHECK-UP MANAGEMENT =====\n";
        cout << "1. Add check-up\n";
        cout << "2. Display next patient in check-up queue\n";
        cout << "3. Finish next check-up (remove from queue)\n";

        int choice = readInt("Choose: ");

        if (choice == 1) {
            int id = readInt("Enter patient ID: ");
            Node* node = findNode(id);

            if (node == nullptr) {
                cout << "Patient not found.\n";
                return;
            }

            Checkup c;
            c.date = readText("Enter check-up date: ");
            c.time = readText("Enter check-up time: ");
            c.note = readText("Enter check-up note: ");

            node->data.checkups.push_back(c);
            checkupQueue.push(id);

            saveToFile();
            cout << "Check-up saved and patient added to the queue.\n";
        } else if (choice == 2) {
            while (!checkupQueue.empty() &&
                   findNode(checkupQueue.front()) == nullptr) {
                checkupQueue.pop();
            }

            if (checkupQueue.empty()) {
                cout << "The check-up queue is empty.\n";
            } else {
                cout << "Next patient ID: " << checkupQueue.front() << '\n';
            }
        } else if (choice == 3) {
            while (!checkupQueue.empty() &&
                   findNode(checkupQueue.front()) == nullptr) {
                checkupQueue.pop();
            }

            if (checkupQueue.empty()) {
                cout << "The check-up queue is empty.\n";
            } else {
                cout << "Finished check-up for patient ID: "
                     << checkupQueue.front() << '\n';
                checkupQueue.pop();
            }
        } else {
            cout << "Invalid choice.\n";
        }
    }

    void manageTreatment() {
        cout << "\n===== TREATMENT MANAGEMENT =====\n";
        int id = readInt("Enter patient ID: ");

        Node* node = findNode(id);

        if (node == nullptr) {
            cout << "Patient not found.\n";
            return;
        }

        Treatment t;
        t.date = readText("Enter treatment date: ");
        t.symptoms = readText("Enter symptoms: ");
        t.treatmentInfo = readText("Enter treatment information: ");
        t.recommendation = readText("Enter doctor recommendation: ");

        node->data.treatments.push_back(t);
        saveToFile();

        cout << "Treatment record saved.\n";
    }

    void managePriority() {
        cout << "\n===== PATIENT PRIORITY MANAGEMENT =====\n";
        int id = readInt("Enter patient ID: ");

        Node* node = findNode(id);

        if (node == nullptr) {
            cout << "Patient not found.\n";
            return;
        }

        cout << "1. High\n";
        cout << "2. Medium\n";
        cout << "3. Low\n";

        int priority = readInt("Select priority: ");

        if (priority < 1 || priority > 3) {
            cout << "Invalid priority.\n";
            return;
        }

        node->data.priority = priority;
        saveToFile();

        cout << "Priority updated to "
             << priorityName(priority) << ".\n";
    }

    void displayPriorityQueue() const {
        // Smaller number means higher priority.
        priority_queue<pair<int, int>,
                       vector<pair<int, int>>,
                       greater<pair<int, int>>> pq;

        for (Node* current = head; current != nullptr;
             current = current->next) {
            pq.push({current->data.priority, current->data.id});
        }

        cout << "\n===== PATIENTS BY PRIORITY =====\n";

        if (pq.empty()) {
            cout << "No patient records found.\n";
            return;
        }

        while (!pq.empty()) {
            int priority = pq.top().first;
            int id = pq.top().second;
            pq.pop();

            cout << "Patient ID: " << id
                 << " | Priority: " << priorityName(priority) << '\n';
        }
    }

    void manageBilling() {
        cout << "\n===== BILLING MANAGEMENT =====\n";
        int id = readInt("Enter patient ID: ");

        Node* node = findNode(id);

        if (node == nullptr) {
            cout << "Patient not found.\n";
            return;
        }

        Patient& p = node->data;

        cout << "Current total: " << fixed << setprecision(2)
             << p.totalBill << '\n';
        cout << "1. Add cost\n";
        cout << "2. Mark bill as paid\n";
        cout << "3. View bill\n";

        int choice = readInt("Choose: ");

        if (choice == 1) {
            double cost = readDouble("Enter check-up/treatment cost: ");
            p.totalBill += cost;
            saveToFile();
            cout << "Cost added. New total: "
                 << fixed << setprecision(2) << p.totalBill << '\n';
        } else if (choice == 2) {
            p.billPaid = true;
            saveToFile();
            cout << "Payment status updated to Paid.\n";
        } else if (choice == 3) {
            cout << "Patient: " << p.name << '\n';
            cout << "Total bill: " << fixed << setprecision(2)
                 << p.totalBill << '\n';
            cout << "Payment status: "
                 << (p.billPaid ? "Paid" : "Unpaid") << '\n';
        } else {
            cout << "Invalid choice.\n";
        }
    }

    void viewMedicalHistory() const {
        cout << "\n===== MEDICAL HISTORY =====\n";
        int id = readInt("Enter patient ID: ");

        const Node* node = findNode(id);

        if (node == nullptr) {
            cout << "Patient not found.\n";
            return;
        }

        const Patient& p = node->data;

        cout << "\nPatient: " << p.name
             << " (ID: " << p.id << ")\n";

        cout << "\n--- Previous Check-ups ---\n";

        if (p.checkups.empty()) {
            cout << "No check-up records.\n";
        } else {
            for (size_t i = 0; i < p.checkups.size(); ++i) {
                const Checkup& c = p.checkups[i];
                cout << i + 1 << ". Date: " << c.date
                     << " | Time: " << c.time
                     << " | Note: " << c.note << '\n';
            }
        }

        cout << "\n--- Previous Treatments ---\n";

        if (p.treatments.empty()) {
            cout << "No treatment records.\n";
        } else {
            for (size_t i = 0; i < p.treatments.size(); ++i) {
                const Treatment& t = p.treatments[i];
                cout << i + 1 << ". Date: " << t.date << '\n';
                cout << "   Symptoms: " << t.symptoms << '\n';
                cout << "   Treatment: " << t.treatmentInfo << '\n';
                cout << "   Recommendation: " << t.recommendation << '\n';
            }
        }
    }

    void menu() {
        int choice;

        do {
            cout << "\n========== HOSPITAL PATIENT MANAGEMENT SYSTEM ==========\n";
            cout << "1. Register New Patient\n";
            cout << "2. Display All Patients\n";
            cout << "3. Search Patient\n";
            cout << "4. Update Patient Information\n";
            cout << "5. Manage Check-up\n";
            cout << "6. Manage Treatment\n";
            cout << "7. Manage Patient Priority\n";
            cout << "8. Manage Billing\n";
            cout << "9. View Medical History\n";
            cout << "10. Delete Patient\n";
            cout << "11. Display Patients by Priority\n";
            cout << "0. Exit\n";
            cout << "=========================================================\n";

            choice = readInt("Enter your choice: ");

            switch (choice) {
                case 1:
                    addPatient();
                    break;
                case 2:
                    displayPatients();
                    break;
                case 3:
                    searchPatient();
                    break;
                case 4:
                    updatePatient();
                    break;
                case 5:
                    manageCheckup();
                    break;
                case 6:
                    manageTreatment();
                    break;
                case 7:
                    managePriority();
                    break;
                case 8:
                    manageBilling();
                    break;
                case 9:
                    viewMedicalHistory();
                    break;
                case 10:
                    deletePatient();
                    break;
                case 11:
                    displayPriorityQueue();
                    break;
                case 0:
                    saveToFile();
                    cout << "Data saved. Goodbye!\n";
                    break;
                default:
                    cout << "Invalid choice. Please try again.\n";
            }

        } while (choice != 0);
    }
};

int main() {
    HospitalSystem hospital;
    hospital.menu();
    return 0;
}
