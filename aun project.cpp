#include <iostream>
#include <vector>
#include <string>
#include <iomanip>
#include <fstream>

using namespace std;


struct Patient 
{
    int id;
    string name;
    string disease;
    int days;
    double chargePerDay;
    double bill;
};



struct Doctor
 {
    int id;

    string name;
    string specialization;

    string timing;
    double salary;
};

struct Appointment 
{
    int id;
    string patientName;
    string doctorName;
    string date;
};


const string PATIENT_FILE = "patients.txt";

const string DOCTOR_FILE = "doctors.txt";

const string APPOINT_FILE = "appointments.txt";


void loadPatients(vector<Patient>& patients)
 {
    ifstream file(PATIENT_FILE);
    Patient p;

    while (file >> p.id)
     {
        file.ignore();
        getline(file, p.name);
        getline(file, p.disease);
        file >> p.days >> p.chargePerDay >> p.bill;
        patients.push_back(p);
    }
}

void savePatients(const vector<Patient>& patients)
 {
    ofstream file(PATIENT_FILE);
    for (auto p : patients)

        file << p.id << endl << p.name << endl << p.disease << endl

             << p.days << endl << p.chargePerDay << endl << p.bill << endl;
}

void loadDoctors(vector<Doctor>& doctors) {
    ifstream file(DOCTOR_FILE);
    Doctor d;

    while (file >> d.id)
     {
        file.ignore();

        getline(file, d.name);
        getline(file, d.specialization);

        getline(file, d.timing);


        file >> d.salary;
        doctors.push_back(d);
    }
}

void saveDoctors(const vector<Doctor>& doctors)
 {
    ofstream file(DOCTOR_FILE);
    for (auto d : doctors)
        file << d.id << endl << d.name << endl << d.specialization << endl
             << d.timing << endl << d.salary << endl;
}

void loadAppointments(vector<Appointment>& apps) 
{
    ifstream file(APPOINT_FILE);
    Appointment a;

    while (file >> a.id) 
    {
        file.ignore();
        getline(file, a.patientName);
        getline(file, a.doctorName);
        getline(file, a.date);
        apps.push_back(a);
    }
}

void saveAppointments(const vector<Appointment>& apps)
 {
    ofstream file(APPOINT_FILE);
    for (auto a : apps)
        file << a.id << endl << a.patientName << endl
             << a.doctorName << endl << a.date << endl;
}


void addPatient(vector<Patient>& patients) 
{
    Patient p;

    cout << "Patient ID: ";
    cin >> p.id;

    cin.ignore();

    for (auto x : patients)
        if (x.id == p.id)
         {
           
            cout << "Patient ID already exists!\n";
          
            return;
        }

    cout << "Name: ";

    getline(cin, p.name);

    cout << "Disease: ";

    getline(cin, p.disease);

    cout << "Days admitted: ";

    cin >> p.days;

    cout << "Charge per day: ";
    cin >> p.chargePerDay;

    p.bill = p.days * p.chargePerDay;

    patients.push_back(p);
    savePatients(patients);

    cout << "Patient added successfully.\n";
}

void viewPatients(const vector<Patient>& patients)
 {
    if (patients.empty()) 
    {
        cout << "No patient records found.\n";

        return;
    }

    cout << "\nID   Name        Disease        Bill\n";

    cout << "--------------------------------------\n";

    for (auto p : patients)

        cout << left << setw(5) << p.id

             << setw(12) << p.name

             << setw(15) << p.disease
             << "Rs " << fixed << setprecision(2) << p.bill << endl;
}


void addDoctor(vector<Doctor>& doctors)
 {
    Doctor d;

    cout << "Doctor ID: ";
    cin >> d.id;
    cin.ignore();

    for (auto x : doctors)
        if (x.id == d.id) {
            cout << "Doctor ID already exists!\n";
            return;
        }

    cout << "Name: ";
    getline(cin, d.name);

    cout << "Specialization: ";
    getline(cin, d.specialization);

    cout << "Timing: ";
    getline(cin, d.timing);

    cout << "Salary: ";
    cin >> d.salary;

    doctors.push_back(d);
    saveDoctors(doctors);

    cout << "Doctor added successfully.\n";
}

void viewDoctors(const vector<Doctor>& doctors)
 {
    if (doctors.empty()) 
    {
        cout << "No doctors available.\n";
        return;
    }

    cout << "\nDoctor        Specialization     Timing\n";
  
    cout << "-----------------------------------------\n";

    for (auto d : doctors)
        cout << left << setw(13) << d.name
             << setw(18) << d.specialization
             << d.timing << endl;
}


void bookAppointment(vector<Appointment>& apps,
                     const vector<Doctor>& doctors) 
                     {

    if (doctors.empty())
     {
        cout << "Please add doctors first.\n";
        return;
    }


    Appointment a;

   
    cout << "Appointment ID: ";
   
    cin >> a.id;
   
    cin.ignore();

    for (auto x : apps)
        
    if (x.id == a.id)
     {
            cout << "Appointment ID already exists!\n";
            return;
        }

    cout << "Patient Name: ";
   
    getline(cin, a.patientName);

   
    cout << "\nAvailable Doctors:\n";
  
    for (int i = 0; i < doctors.size(); i++)
        cout << i + 1 << ". " << doctors[i].name << endl;

    int choice;
   
    cout << "Choose doctor number: ";
  
    cin >> choice;
 
    cin.ignore();

   
    if (choice < 1 || choice > doctors.size())
      
    choice = 1;

    a.doctorName = doctors[choice - 1].name;

    cout << "Appointment Date: ";

    getline(cin, a.date);


    apps.push_back(a);

   
    saveAppointments(apps);

    cout << "Appointment booked successfully.\n";
}

void viewAppointments(const vector<Appointment>& apps)
 {
    if (apps.empty()) {
        cout << "No appointments found.\n";

        return;
    }

   
    cout << "\nID   Patient        Doctor        Date\n";
   
    cout << "----------------------------------------\n";


    
    for (auto a : apps)
    
    cout << left << setw(5) << a.id
    
    << setw(15) << a.patientName
    
    << setw(15) << a.doctorName
    
    << a.date << endl;
}


int main() {

    vector<Patient> patients;

    
    vector<Doctor> doctors;
    
    vector<Appointment> appointments;


    
    loadPatients(patients);
    
    loadDoctors(doctors);
    
    loadAppointments(appointments);


    
    int choice;

    do {

        cout << "\n===== HOSPITAL MANAGEMENT SYSTEM =====\n";


        cout << "1. Add Patient\n";

        cout << "2. View Patients\n";

        cout << "3. Add Doctor\n";

        cout << "4. View Doctors\n";

        cout << "5. Book Appointment\n";

        cout << "6. View Appointments\n";

        cout << "7. Exit\n";

        cout << "Choice: ";

        cin >> choice;


        
        if (choice == 1) addPatient(patients);
        
        else if (choice == 2) viewPatients(patients);
        
        else if (choice == 3) addDoctor(doctors);
        
        else if (choice == 4) viewDoctors(doctors);
        
        
        else if (choice == 5) bookAppointment(appointments, doctors);
        
        else if (choice == 6) viewAppointments(appointments);


    }
     while (choice != 7);

    
     cout << "System closed safely.\n";
    
     return 0;
}
