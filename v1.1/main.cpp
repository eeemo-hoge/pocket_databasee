#include <iostream>
using namespace std;
#include <fstream>
#include <cstdint>
#include <csignal>
#include <atomic>

namespace {
    atomic<bool> skip_requested{false};

    void handle_sigint(int) {
        skip_requested.store(true, memory_order_relaxed);
    }
}

class storage {
    public:
        int data;
        char name[50];
        char age[100];
        int16_t birth_year;
        int16_t birth_month;
        int16_t birth_day;
        char phone[50];
        char email[100];
        char sns_data[256];
        char nickname[50];
        char address[100];  
        char where_meet[100];
        char description[256];
        void show();
};

void storage::show() {
    cout << "Data: " << data << endl;
    cout << "Name: " << name << endl;
    cout << "Age: " << age << endl;
    cout << "Birth Year: " << birth_year << endl;
    cout << "Birth Month: " << birth_month << endl;
    cout << "Birth Day: " << birth_day << endl;
    cout << "Phone: " << phone << endl;
    cout << "Email: " << email << endl;
    cout << "SNS Data: " << sns_data << endl;
    cout << "Nickname: " << nickname << endl;
    cout << "Address: " << address << endl;
    cout << "Where Meet: " << where_meet << endl;
    cout << "Description: " << description << endl;
}

int main(){

    storage s{};
    cout << "Enter person's name: ";
    if (!cin.getline(s.name, sizeof(s.name)) || s.name[0] == '\0') return 1;

    cout << "Enter file format (e.g., .txt): ";
    char file_format[10];
    if (!cin.getline(file_format, sizeof(file_format)) || file_format[0] == '\0') return 1;

    ofstream file(string(s.name) + file_format);
    if (!file) {
        cerr << "Could not open file." << endl;
        return 1;
    }
    file << "Name: " << s.name << endl;

    auto read_field = [&](const char* label, char* value, streamsize size) {
        cout << "Enter " << label << " (or skip by entering 0): ";
        if (!cin.getline(value, size)) return false;
        if (value[0] == '0' && value[1] == '\0') value[0] = '\0';
        file << label << ": " << value << endl;
        return static_cast<bool>(file);
    };

    auto read_birth_field = [&](const char* label, int16_t& value) {
        cout << "Enter " << label << " (or skip by entering 0): ";
        string input;
        if (!getline(cin, input)) return false;
        if (input == "0") {
            value = 0;
            file << label << ": " << endl;
            return static_cast<bool>(file);
        }

        try {
            int parsed = stoi(input);
            if (parsed < -32768 || parsed > 32767) {
                cerr << label << " is out of range." << endl;
                return false;
            }
            value = static_cast<int16_t>(parsed);
        } catch (const out_of_range& ) {
            cerr << label << " is out of range." << endl;
            return false;
        } catch (const invalid_argument& ) {
            cerr << "Invalid " << label << "." << endl;
            return false;
        }
        file << label << ": " << static_cast<int>(value) << endl;
        return static_cast<bool>(file);
    };

    if (!read_field("Age", s.age, sizeof(s.age)) ||
        !read_birth_field("Birth Year", s.birth_year) ||
        !read_birth_field("Birth Month", s.birth_month) ||
        !read_birth_field("Birth Day", s.birth_day) ||
        !read_field("Phone", s.phone, sizeof(s.phone)) ||
        !read_field("Email", s.email, sizeof(s.email)) ||
        !read_field("SNS Data", s.sns_data, sizeof(s.sns_data)) ||
        !read_field("Nickname", s.nickname, sizeof(s.nickname)) ||
        !read_field("Address", s.address, sizeof(s.address)) ||
        !read_field("Where Meet", s.where_meet, sizeof(s.where_meet)) ||
        !read_field("Description", s.description, sizeof(s.description))) return 1;
    s.show();
}