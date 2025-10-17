#pragma once


#include "Department.h"

class Hospital {
public:
    Department* departments[5];
    patient* h = nullptr;
    Hospital();
    ~Hospital();
    Hospital(Hospital& h);

    void trans(int id, const char* from_dep, const char* to_dep);
    void listpatient(const char* dep) ;
    void listall() ;
    double avgage(const char* dep);
    int allcount(int i=0);
    void addPatientToList( patient* newPatient);
    void printPatients();
    void addp(patient* p, const char* dep);
    void rwmovep(int id, const char* dep);


    Department* find_dep(const char* dep) ;
    void findpatients(patient* p, int& total_age, int& patient_count) ;
};




