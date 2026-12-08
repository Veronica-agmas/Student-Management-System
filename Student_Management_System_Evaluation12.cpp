#include <iostream>
#include <string>
#include <limits>
#include <iomanip>
using namespace std;

struct student {
    int id;
    string name;
    string department;
    int year;
    double gpa;
};

struct node {
    student data;
    node *nxt;
    node *prv;
};

node *start_ptr = NULL;
node *end_ptr = NULL;
int node_count = 0;

// Function declarations
void print_record(const student &s);
node *Linear_Search(int id);
void delete_start_node();
void delete_end_node();

int read_int(const string &prompt) {
    int value;
    cout << prompt;
    while (!(cin >> value)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Please enter a whole number: ";
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    return value;
}

double read_double(const string &prompt) {
    double value;
    cout << prompt;
    while (!(cin >> value)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Please enter a number: ";
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    return value;
}

int read_id() {
    int id;
    do {
        id = read_int("Please enter the student ID (positive number): ");
    } while (id <= 0);
    return id;
}

void get_details(student &s) {
    do {
        cout << "Please enter the full name: ";
        getline(cin, s.name);
    } while (s.name.empty());

    do {
        cout << "Please enter the department: ";
        getline(cin, s.department);
    } while (s.department.empty());

    do {
        s.year = read_int("Please enter the year of study (1-6): ");
    } while (s.year < 1 || s.year > 6);

    do {
        s.gpa = read_double("Please enter the GPA (0.0-4.0): ");
    } while (s.gpa < 0.0 || s.gpa > 4.0);
}

// Function 1: add at the start of the list.
void add_node_at_start(student new_student) {
    node *temp2 = new node;
    temp2->data = new_student;
    temp2->prv = NULL;
    temp2->nxt = start_ptr;

    if (start_ptr != NULL) {
        start_ptr->prv = temp2;

        
    } else {
        end_ptr = temp2;
    }

    start_ptr = temp2;
    node_count++;
}

// Function 2: add at the end of the list.
void add_node_at_end(student new_student) {
    node *temp2 = new node;
    temp2->data = new_student;
    temp2->nxt = NULL;
    temp2->prv = end_ptr;

    if (end_ptr != NULL) {
        end_ptr->nxt = temp2;
    } else {
        start_ptr = temp2;
    }

    end_ptr = temp2;
    node_count++;
}

// Function 3: add at a position (1-based).
void add_node_at_position(int position, student new_student) {
    if (position == 1) {
        add_node_at_start(new_student);
        return;
    }

    if (position == node_count + 1) {
        add_node_at_end(new_student);
        return;
    }

    node *temp1 = start_ptr;
    for (int i = 1; i < position - 1; i++) {
        temp1 = temp1->nxt;
    }

    node *temp2 = new node;
    temp2->data = new_student;
    temp2->prv = temp1;
    temp2->nxt = temp1->nxt;
    temp1->nxt->prv = temp2;
    temp1->nxt = temp2;
    node_count++;
}

// Prints the details of one student.
void print_record(const student &s) {
    cout << "ID         : " << s.id << endl;
    cout << "Name       : " << s.name << endl;
    cout << "Department : " << s.department << endl;
    cout << "Year       : " << s.year << endl;
    cout << "GPA        : " << fixed << setprecision(2) << s.gpa << endl;
    cout << endl;
}

// Function 4: display from start to end.
void display_list_forward() {
    if (start_ptr == NULL) {
        cout << "The list is empty!" << endl;
        return;
    }

    node *temp = start_ptr;
    while (temp != NULL) {
        print_record(temp->data);
        temp = temp->nxt;
    }
    cout << "End of list" << endl;
}

// Function 5: display from end to start.
void display_list_backward() {
    if (end_ptr == NULL) {
        cout << "The list is empty!" << endl;
        return;
    }

    node *temp = end_ptr;
    while (temp != NULL) {
        print_record(temp->data);
        temp = temp->prv;
    }
    cout << "Start of list" << endl;
}

// Function 6: linear search by student ID.
node *Linear_Search(int id) {
    node *temp = start_ptr;
    while (temp != NULL) {
        if (temp->data.id == id) {
            return temp;
        }
        temp = temp->nxt;
    }
    return NULL;
}

// Function 7: update details; the ID remains unchanged.
void update_node(int id) {
    node *temp = Linear_Search(id);
    if (temp == NULL) {
        cout << "No student with ID " << id << "." << endl;
        return;
    }

    student changes;
    get_details(changes);
    changes.id = id;
    temp->data = changes;
    cout << "Student " << id << " updated." << endl;
}

// Removes the first node.
void delete_start_node() {
    if (start_ptr == NULL) {
        cout << "The list is empty!" << endl;
        return;
    }

    node *temp = start_ptr;
    start_ptr = start_ptr->nxt;

    if (start_ptr != NULL) {
        start_ptr->prv = NULL;
    } else {
        end_ptr = NULL;
    }

    delete temp;
    node_count--;
}

// Removes the last node.
void delete_end_node() {
    if (end_ptr == NULL) {
        cout << "The list is empty!" << endl;
        return;
    }

    node *temp = end_ptr;
    end_ptr = end_ptr->prv;

    if (end_ptr != NULL) {
        end_ptr->nxt = NULL;
    } else {
        start_ptr = NULL;
    }

    delete temp;
    node_count--;
}

// Function 8: delete a student record by ID.
void delete_node_by_id(int id) {
    node *temp = Linear_Search(id);
    if (temp == NULL) {
        cout << "No student with ID " << id << "." << endl;
        return;
    }

    if (temp == start_ptr) {
        delete_start_node();
    } else if (temp == end_ptr) {
        delete_end_node();
    } else {
        temp->prv->nxt = temp->nxt;
        temp->nxt->prv = temp->prv;
        delete temp;
        node_count--;
    }

    cout << "Student " << id << " deleted." << endl;
}

// Function 9: return the number of records.
int count_nodes() {
    return node_count;
}

// Function 10: check whether an ID already exists.
bool id_exists(int id) {
    return Linear_Search(id) != NULL;
}

void display_menu() {
    cout << "\n========================================" << endl;
    cout << "   STUDENT RECORD MANAGEMENT (DLL)" << endl;
    cout << "========================================" << endl;
    cout << "1. Add student at the start" << endl;
    cout << "2. Add student at the end" << endl;
    cout << "3. Insert student at a position" << endl;
    cout << "4. Display all students (start to end)" << endl;
    cout << "5. Display all students (end to start)" << endl;
    cout << "6. Search student by ID" << endl;
    cout << "7. Update student" << endl;
    cout << "8. Delete student by ID" << endl;
    cout << "9. Count students" << endl;
    cout << "0. Exit" << endl;
    cout << "========================================" << endl;
}

int main() {
    int choice;

    do {
        display_menu();
        choice = read_int("Enter your choice: ");

        switch (choice) {
            case 1: {
                int id = read_id();
                if (id_exists(id)) {
                    cout << "ID " << id << " already exists." << endl;
                    break;
                }

                student s;
                s.id = id;
                get_details(s);
                add_node_at_start(s);
                cout << "Student " << id << " added at the start." << endl;
                break;
            }

            case 2: {
                int id = read_id();
                if (id_exists(id)) {
                    cout << "ID " << id << " already exists." << endl;
                    break;
                }

                student s;
                s.id = id;
                get_details(s);
                add_node_at_end(s);
                cout << "Student " << id << " added at the end." << endl;
                break;
            }

            case 3: {
                int position = read_int("Please enter the position (1 = start): ");
                if (position < 1 || position > node_count + 1) {
                    cout << "Position must be between 1 and "
                         << node_count + 1 << "." << endl;
                    break;
                }

                int id = read_id();
                if (id_exists(id)) {
                    cout << "ID " << id << " already exists." << endl;
                    break;
                }

                student s;
                s.id = id;
                get_details(s);
                add_node_at_position(position, s);
                cout << "Student " << id << " inserted at position "
                     << position << "." << endl;
                break;
            }

            case 4:
                display_list_forward();
                break;

            case 5:
                display_list_backward();
                break;

            case 6: {
                int id = read_int("Please enter the student ID to search: ");
                node *found = Linear_Search(id);
                if (found == NULL) {
                    cout << "No student with ID " << id << "." << endl;
                } else {
                    print_record(found->data);
                }
                break;
            }

            case 7: {
                int id = read_int("Please enter the student ID to update: ");
                update_node(id);
                break;
            }

            case 8: {
                int id = read_int("Please enter the student ID to delete: ");
                delete_node_by_id(id);
                break;
            }

            case 9:
                cout << "Total students: " << count_nodes() << endl;
                break;

            case 0:
                cout << "Goodbye. Memory released." << endl;
                break;

            default:
                cout << "Invalid choice. Please select from the menu." << endl;
                break;
        }
    } while (choice != 0);

    // Release every node before the program ends.
    while (start_ptr != NULL) {
        delete_start_node();
    }

    return 0;
}
