#include <iostream>

#include "Department.h"
#include "Hospita.h"
using namespace std;

int main() {
    /*Hospital hospital;

    patient p1("Ahmad Ali", 1, 30, "Heart Disease");
    patient p2("Dana Khalid", 2, 40, "Neurological Issue");
    patient p3("Bahaa Khraim", 3, 25, "Broken Leg");

    hospital.addp(&p1, "Cardiology");
    hospital.addp(&p2, "Orthopedics");
    hospital.addp(&p3, "Neurology");

   
    cout << "Listing patients in Neurology before transfer:" << endl;
   hospital.listpatient("Neurology");

   hospital.trans(1, "Cardiology", "Neurology");

   
   // hospital.listpatient("Neurology");

   //hospital.allcount(hospital);
   cout<< hospital.avgage("Neurology")<<endl;

    hospital.listall(); // Step 1: Create a Department
    
    return 0;*/
    // Step 1: Create a Hospital instance
    Hospital hospital;

    // Step 2: Dynamically create patients to ensure they persist
    patient* p1 = new patient("Ahmad Ali", 1, 30, "Heart Disease");
    patient* p2 = new patient("Dana Khalid", 2, 40, "Neurological Issue");
    patient* p3 = new patient("Bahaa Khraim", 3, 25, "Broken Leg");
    patient* p4 = new patient("Ali", 3, 10, "Broken Leg");
  
    hospital.addp(p1, "Cardiology");
    hospital.addp(p2, "Neurology");
    hospital.addp(p3, "Orthopedics");
    hospital.addp(p4, "Neurology");

    cout << "Listing all patients in the hospital: " << endl;
    hospital.listall();
    cout << "\nAverage age in Neurology:" << endl;
    cout << hospital.avgage("Neurology") << endl;

    cout << "Listing patients in Neurology before transfer:" << endl;
    hospital.listpatient("Neurology");

   
    cout << "\nTransferring patient with ID 2 from Neurology to Cardiology" << endl;
    hospital.trans(2, "Neurology", "Cardiology");

    cout << "\nListing all patients in the hospital after transfer: " << endl;
    hospital.listall();


    cout << "\nListing patients in Neurology after transfer:" << endl;
    hospital.listpatient("Neurology");

    cout << "\nListing patients in Cardiology after transfer:" << endl;
    hospital.listpatient("Cardiology");

  
    
    cout << "Total number of the patient in the hospital: " << hospital.allcount() << endl;

    

    
    return 0;
}