#include <assert.h>
#include <iostream>
#include <limits>
#include <string>
#include <vector>

using namespace std;

// =========================
// BAI 9: THEM / XOA SINH VIEN (DU LIEU CO THE CHINH SUA)
// =========================

struct Student {
    string id;
    string fullName;
    string gender;
    int birthYear{};
    double math{};
    double literature{};
    double english{};
};

static int findStudentIndexById(const vector<Student>& students, const string& id) {
    for (int i = 0; i < (int)students.size(); i++) {
        if (students[i].id == id) return i;
    }
    return -1;
}

/**
 * Them mot sinh vien moi vao danh sach.
 *
 * Quy tac:
 * - ID phai la duy nhat (khong duoc trung voi bat ky sinh vien nao da co).
 * - Neu trung ID: KHONG them va tra ve false.
 *
 * Dau vao:
 * - students: danh sach sinh vien se bi chinh sua (them phan tu moi neu hop le)
 * - newStudent: thong tin sinh vien can them
 * - outError: (tuy chon) neu != nullptr se nhan thong bao loi de hien thi
 *
 * Dau ra:
 * - true  : them thanh cong
 * - false : them that bai (vi trung ID)
 */
static bool addStudent(vector<Student>& students, const Student& newStudent, string* outError = nullptr) {
    if (findStudentIndexById(students, newStudent.id) != -1) {
        if (outError) *outError = "Duplicate ID: '" + newStudent.id + "'";
        return false;
    }

    students.push_back(newStudent);
    return true;
}

/**
 * Xoa sinh vien khoi danh sach dua theo ID.
 *
 * Quy tac:
 * - Neu tim thay ID: xoa dung 1 sinh vien dau tien co ID do va tra ve true.
 * - Neu KHONG tim thay: khong lam gi va tra ve false.
 *
 * Ghi chu:
 * - Ham nay chinh sua truc tiep vector (xoa phan tu), nen chi so cac phan tu sau no
 *   se thay doi.
 */
static bool deleteStudentById(vector<Student>& students, const string& id) {
    const int idx = findStudentIndexById(students, id);
    if (idx == -1) return false;

    students.erase(students.begin() + idx);
    return true;
}

static void printStudents(const vector<Student>& students) {
    cout << "\n===== DANH SACH SINH VIEN (" << students.size() << ") =====\n";
    for (const auto& s : students) {
        cout << "- ID: " << s.id << " | Name: " << s.fullName << " | Gender: " << s.gender
             << " | Year: " << s.birthYear << " | Math: " << s.math << " | Lit: " << s.literature
             << " | Eng: " << s.english << "\n";
    }
    cout << "=====================================\n\n";
}

static Student inputStudent() {
    Student s;

    // Doc ID (khong cho rong)
    do {
        cout << "Nhap ID: ";
        getline(cin, s.id);
    } while (s.id.empty());

    cout << "Nhap ho ten: ";
    getline(cin, s.fullName);

    cout << "Nhap gioi tinh (M/F): ";
    getline(cin, s.gender);

    cout << "Nhap nam sinh: ";
    cin >> s.birthYear;

    cout << "Nhap diem Toan: ";
    cin >> s.math;
    cout << "Nhap diem Van: ";
    cin >> s.literature;
    cout << "Nhap diem Anh: ";
    cin >> s.english;

    // Don buffer sau khi dung >> de getline hoat dong dung
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    return s;
}

// =========================
// TEST CASES (AI sinh)
// - them trung ID
// - xoa ID khong ton tai
// =========================

static void runEditTests() {
    vector<Student> students;

    // Seed data
    students.push_back({"A001", "Nguyen Van An", "M", 2007, 8.5, 7.5, 6.0});
    students.push_back({"A002", "Tran Thi Bich", "F", 2007, 9.0, 8.0, 8.5});

    // 1) Them trung ID
    {
        const int oldSize = (int)students.size();
        string err;

        const bool ok = addStudent(students,
                                  {"A001", "Nguoi Trung ID", "M", 2006, 1.0, 1.0, 1.0},
                                  &err);

        assert(ok == false);
        assert((int)students.size() == oldSize);
        assert(err.find("Duplicate ID") != string::npos);
    }

    // 2) Xoa ID khong ton tai
    {
        const int oldSize = (int)students.size();
        const bool ok = deleteStudentById(students, "ZZZ999");
        assert(ok == false);
        assert((int)students.size() == oldSize);
    }

    // 3) Sanity: them moi thanh cong + xoa thanh cong
    {
        const bool okAdd = addStudent(students, {"A003", "Le Minh Chau", "M", 2006, 6.5, 7.0, 7.5});
        assert(okAdd == true);
        assert(findStudentIndexById(students, "A003") != -1);

        const int oldSize = (int)students.size();
        const bool okDel = deleteStudentById(students, "A002");
        assert(okDel == true);
        assert((int)students.size() == oldSize - 1);
        assert(findStudentIndexById(students, "A002") == -1);
    }

    cout << "[OK] addStudent / deleteStudentById tests passed.\n";
}

int main() {
#ifdef STUDENT_EDIT_TEST
    runEditTests();
    return 0;
#else
    vector<Student> students;

    while (true) {
        cout << "===== MENU BAI 9 =====\n";
        cout << "1. Them sinh vien moi\n";
        cout << "2. Xoa sinh vien theo ID\n";
        cout << "3. Xem danh sach\n";
        cout << "0. Thoat\n";
        cout << "Chon: ";

        int choice = -1;
        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Lua chon khong hop le.\n\n";
            continue;
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        if (choice == 0) {
            break;
        } else if (choice == 1) {
            Student s = inputStudent();
            string err;
            if (addStudent(students, s, &err)) {
                cout << "Them thanh cong.\n\n";
            } else {
                cout << "Them that bai: " << err << "\n\n";
            }
        } else if (choice == 2) {
            cout << "Nhap ID can xoa: ";
            string id;
            getline(cin, id);
            if (deleteStudentById(students, id)) {
                cout << "Xoa thanh cong.\n\n";
            } else {
                cout << "Khong tim thay ID: " << id << "\n\n";
            }
        } else if (choice == 3) {
            printStudents(students);
        } else {
            cout << "Lua chon khong hop le.\n\n";
        }
    }

    cout << "Ket thuc.\n";
    return 0;
#endif
}
