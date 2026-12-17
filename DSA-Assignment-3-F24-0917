// Data Structures and Algorithms - Assignment 3
// Student: Ahmer Ebad Jahangiri | Roll No: F24-0917
// Pharmacy Service Counter
#include <iostream>
#include <string>
#include <ctime>
using namespace std;

const int N = 8 + (17 % 5);
struct Record {
    string id, name, medicine;
    int priority;
};

void banner() {
    time_t now = time(0);
    tm *lt = localtime(&now);
    cout << "========================================================\n"
         << "          DATA STRUCTURES AND ALGORITHMS\n"
         << "                 ASSIGNMENT 3\n"
         << "Student Name : Ahmer Ebad Jahangiri\n"
         << "Roll Number  : F24-0917\n"
         << "Date         : " << (lt ? asctime(lt) : "Unavailable\n")
         << "========================================================\n";
}
Record makeRecord(int k) {
    Record r;
    r.id = "17" + (k < 10 ? string("0") : string("")) + to_string(k);
    r.priority = ((k * (7 + 2) + 1) % 3) + 1;
    if (k == 1) { r.name = "Ahmer Ebad Jahangiri"; r.medicine = "Prescription collection"; }
    else {
        const string names[N + 1] = {"", "Ahmer Ebad Jahangiri", "Ali Khan", "Sara Ahmed",
            "Hamza Iqbal", "Ayesha Noor", "Usman Shah", "Fatima Raza",
            "Bilal Hussain", "Hira Malik", "Daniyal Abbas"};
        const string meds[N + 1] = {"", "Prescription collection", "Pain relief tablets", "Vitamin supplements",
            "Blood pressure medicine", "Cough syrup", "Antibiotics", "Allergy medicine",
            "Diabetes medicine", "Eye drops", "First-aid supplies"};
        r.name = names[k]; r.medicine = meds[k];
    }
    return r;
