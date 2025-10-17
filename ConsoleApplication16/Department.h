#include <iostream>
#include <cstring>
#pragma once
using namespace std;

/*struct patient {
    char name[50];
    int id;
    int age;
    char condition[50];
    patient* next;

    patient(const char* name, int id, int age, const char* condition) : id(id), age(age), next(nullptr) {
        strcpy(this->name, name);
        strcpy(this->condition, condition);
    }
};*/
struct patient {
    char name[50];
    int id;
    int age;
    char condition[100];
    patient* next;

   
    patient(const char* name, int id, int age, const char* condition)
         {
        strcpy(this->name, name);
        strcpy(this->condition, condition);
        this->id = id;
        this->age = age;
        this->next = nullptr;



    }
};

class Department {
public:
   char* dep_name;
    patient* head;
    int patient_count;

    Department();
    Department(const char* dept_name);
    ~Department();
    Department(const Department& d);


    patient* add(patient* p, const char* dep_name);
    patient* remove(int id);
    patient* retrieve(int id);
    void listpatients() ;
    void trans(int id, Department& to_dep);
};



