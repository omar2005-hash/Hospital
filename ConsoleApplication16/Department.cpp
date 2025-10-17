#include "Department.h"
#include <iostream>
#include <cstring>
#include "Hospita.h"

using namespace std;

Department::Department() {
    head = nullptr;
    patient_count = 0;
    dep_name[0] = '\0';
}

Department::Department(const char* dept_name) {
    head = nullptr;
    patient_count = 0;
    dep_name = new char[strlen(dept_name) + 1];
    strcpy(dep_name, dept_name);


    
}

Department::~Department() {
    patient* current = head; 
    while (current != nullptr) {
        patient* toDelete = current;
        current = current->next;
        current = nullptr;
    }
    head = nullptr;  
    delete[] dep_name; 
}
Department::Department(const Department& d) {
    dep_name = new char[strlen(d.dep_name) + 1];
    strcpy(dep_name, d.dep_name);
    patient_count = 0;
    head = nullptr;

    
    patient* current = d.head;
    while (current != nullptr) {
        patient* newPatient = new patient(*current); 
        add(newPatient, dep_name); 
        current = current->next;
    }
}


patient* Department::add(patient* p, const char* dep) {
    if (p == nullptr) {
        cout << "Error: Trying to add a null patient." << endl;
        return head;
    }

    // Increment patient count for successful addition
    patient_count++;

    if (head == nullptr || head->id > p->id) {
        // Insert at the beginning if list is empty or `p` has smallest `id`
        p->next = head;
        head = p;
        return head;
    }

    // Find the correct position to insert `p` in ascending order
    patient* current = head;
    while (current->next != nullptr && current->next->id < p->id) {
        current = current->next;
    }

    // Insert `p` between `current` and `current->next`
    p->next = current->next;
    current->next = p;

    return head;
}





patient* Department::remove(int id) {
    if (head == nullptr) {
        cout << "Error: Attempt to remove from empty list." << endl;
        return nullptr;
    }
    if (head->id == id) {
        patient* toDelete = head;
        
            head = head->next;
            if (toDelete != nullptr) {
                delete toDelete;
                toDelete = nullptr;
            }
            
            patient_count--;
            return head;
        
    }
    patient* p1 = head;
    while (p1->next != nullptr && p1->next->id != id) {
        p1 = p1->next;
    }

    if (p1->next == nullptr) {
        cout << "Patient with ID: " << id << " not found" << endl;
        return head;
    }
    patient* toDelete = p1->next;
    p1->next = toDelete->next;
    if (toDelete != nullptr) {
        delete toDelete;
        toDelete = nullptr;
    }
    patient_count--;
    return head;
}

patient* Department::retrieve(int id) {
    patient* current = head;
    while (current != nullptr && current->id != id) {
        current = current->next;
    }
    return current;
}



void Department::trans(int id, Department& to_dep) {
    patient* p = retrieve(id);
    if (p != nullptr) {
        to_dep.add(new patient(p->name, p->id, p->age, p->condition), to_dep.dep_name);
       remove(id);
        cout << "Patient " << id << " transferred to: " << to_dep.dep_name << endl;
    }
    else {
        cout << "Patient with ID: " << id << " not found in: " << dep_name << endl;
    }
}
void Department::listpatients() {
    patient* current = head;
    while (current != nullptr) {
        cout << "ID: " << current->id << endl; 
        cout << "Name: " << current->name << endl;
        cout << "Age: " << current->age << endl;
        cout << "Condition: " << current->condition << endl;
        current = current->next;
    }
    current = head;
}



