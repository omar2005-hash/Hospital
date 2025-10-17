#include "Hospita.h"
#include <iostream>
#include <cstring>
using namespace std;

Hospital::Hospital() {
    departments[0] = new Department("Emergency");
    departments[1] = new Department("Cardiology");
    departments[2] = new Department("Neurology");
    departments[3] = new Department("Orthopedics");
    departments[4] = new Department("Pediatrics");
}

Hospital::~Hospital() {
  for (int i = 0; i < 5; i++) {
        delete departments[i];
        departments[i] = nullptr;
    } 
}

Hospital::Hospital(Hospital& h) {
  for (int i = 0; i < 5; i++) {
        
        departments[i] = new Department(*h.departments[i]);
    }  
}


Department* Hospital::find_dep(const char* dep)  {
    for (int i = 0; i < 5; i++) {
        if (strcmp(departments[i]->dep_name, dep) == 0) {
            return departments[i];
        }
    }
    return nullptr;
}

void Hospital::trans(int id, const char* from_dep, const char* to_dep) {
    Department* from = find_dep(from_dep);
    Department* to = find_dep(to_dep);

    if (from == nullptr || to == nullptr) {
        cout << "Error: One or both departments not found." << endl;
        return;
    }

    patient* p = from->retrieve(id);
    if (p == nullptr) {
        cout << "Patient with ID: " << id << " not found in " << from->dep_name << endl;
        return; 
    }
    from->trans(id, *to);
         
        cout << "Patient " << id << " transferred from " << from->dep_name << " to " << to->dep_name << endl;
    
   
}


       
        
    




void Hospital::listpatient(const char* dep)  {
    Department* d = find_dep(dep);
    if (d != nullptr) {
        d->listpatients();
    }
    else {
        cout << "Department " << dep << " not found." << endl;
    }
}

void Hospital::listall() {
   


    cout << "All patients across all departments in ascending order by ID:" << endl;

   
    for (int i = 0; i < 5; i++) {
        if (departments[i] != nullptr && departments[i]->head != nullptr) {
            patient* current = departments[i]->head;
            while (current != nullptr) {
                
                addPatientToList(new patient(*current)); 
                current = current->next;
            }
       
        }
        
    }

    printPatients();
    patient* temp = h; 
    while (temp != nullptr) {
        patient* toDelete = temp;
        temp = temp->next;
        delete toDelete;
        toDelete = nullptr;
    }
    h = nullptr;
}


void Hospital::findpatients(patient* p, int& total_age, int& patient_count)  {
    if (p == nullptr) return;
    findpatients(p->next, total_age, patient_count);
    total_age += p->age;
    patient_count++;
}

double Hospital::avgage(const char* dep) {
    Department* d = find_dep(dep);
    if (d == nullptr || d->head == nullptr) {
        cout << "Department " << dep << " not found or has no patients." << endl;
        return 0;
    }

    int total_age = 0;
    int count = 0;
    findpatients(d->head, total_age, count);
    return (count > 0) ? total_age / count : 0;
}


int Hospital::allcount(int i) {
    
    
    

        int currentCount = 0;
        
        if (i >= 5) { return 0; }

        if (departments[i] != nullptr) {
            currentCount = departments[i]->patient_count;

        }
        return currentCount+allcount(i+1) ;
    
}






void Hospital::addPatientToList(patient* p) 
{
    if (p == nullptr) return;
    p->next = nullptr;
    if (h == nullptr) {
        h = p;
        return;
    } 
    if (p->id < h->id) {
        p->next = h;
        h = p;
        return;
    }
    patient* current = h;
    while (current->next != nullptr && current->next->id < p->id) {
        current = current->next;
    }
    p->next = current->next;
    current->next = p;
}


void Hospital::printPatients() {
    if (h == nullptr) {
        cout << "No patients found." << endl;
        return;
    }
    patient* current = h;
    while (current != nullptr) {
        cout << "ID: " << current->id<<endl
            << "Name: " << current->name << endl
            << "Age: " << current->age << endl
            << "Condition: " << current->condition << endl;
        current = current->next;
    }
}
void Hospital::addp(patient* p, const char* dep)
{
    for (int i = 0; i < 5; i++) {
        patient* current = departments[i]->head;
        while (current != nullptr) {
            if (current->id == p->id) {
                cout << "Error: Patient with ID " << p->id << " already exists in department "
                    << departments[i]->dep_name << "." << endl;
               return;

            }
            current = current->next;
        }
    }

    
    Department* d = find_dep(dep);
    if (d) {
        d->add(p, dep);
    }
    else {
        cout << "Error: Department " << dep << " not found." << endl;
    }
    /*if (p == nullptr) return;
    p->next = nullptr;
    if (d->head == nullptr) {
        d->head = p;
        return;
    }
    if (p->id < d->head->id) {
        p->next = d->head;
       d->head = p;
        return;
    }
    patient* current = d->head;
    while (current->next != nullptr && current->next->id < p->id) {
        current = current->next;
    }
    p->next = current->next;
    current->next = p;*/

}

void Hospital::rwmovep(int id, const char* dep)
{
    Department* d = find_dep(dep);
    d->remove(id);
}

   