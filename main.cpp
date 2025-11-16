#include <iostream>
#include <regex>
#include <chrono>
#include <iomanip>
#include <sstream>

using namespace std;
using namespace std::chrono;

long long to_unix(const string& date_str) {
    regex iso(R"((\d{4})-(\d{2})-(\d{2})(?:[ T](\d{2}):(\d{2}):(\d{2})?)?)");
    regex us(R"((\d{1,2})/(\d{1,2})/(\d{4})(?: (\d{1,2}):(\d{1,2}):(\d{1,2}) ?([APMapm]{2}))?)");
    regex eu(R"((\d{1,2})\.(\d{1,2})\.(\d{4})(?: (\d{1,2}):(\d{1,2}):(\d{1,2}))?)");
    
    smatch m;
    tm time = {};
    
    if (regex_match(date_str, m, iso)) {
        time.tm_year = stoi(m[1]) - 1900;
        time.tm_mon = stoi(m[2]) - 1;
        time.tm_mday = stoi(m[3]);
        time.tm_hour = m[4].matched ? stoi(m[4]) : 0;
        time.tm_min = m[5].matched ? stoi(m[5]) : 0;
        time.tm_sec = m[6].matched ? stoi(m[6]) : 0;
    }
    else if (regex_match(date_str, m, us)) {
        time.tm_mon = stoi(m[1]) - 1;
        time.tm_mday = stoi(m[2]);
        time.tm_year = stoi(m[3]) - 1900;
        if (m[4].matched) {
            int h = stoi(m[4]);
            string ap = m[7].str();
            if ((ap == "PM" || ap == "pm") && h != 12) h += 12;
            if ((ap == "AM" || ap == "am") && h == 12) h = 0;
            time.tm_hour = h;
            time.tm_min = stoi(m[5]);
            time.tm_sec = stoi(m[6]);
        }
    }
    else if (regex_match(date_str, m, eu)) {
        time.tm_mday = stoi(m[1]);
        time.tm_mon = stoi(m[2]) - 1;
        time.tm_year = stoi(m[3]) - 1900;
        time.tm_hour = m[4].matched ? stoi(m[4]) : 0;
        time.tm_min = m[5].matched ? stoi(m[5]) : 0;
        time.tm_sec = m[6].matched ? stoi(m[6]) : 0;
    }
    else {
        return -1;
    }
    
    time.tm_isdst = -1;
    auto tp = system_clock::from_time_t(mktime(&time));
    return duration_cast<seconds>(tp.time_since_epoch()).count();
}

int main() {
    cout << "Парсер дат и времени\n";
    cout << "Поддержка: ISO (2025-11-16), US (11/16/2025), EU (16.11.2025)\n";
    
    string input;
    cout << "Введите дату: ";
    getline(cin, input);
    
    long long unix = to_unix(input);
    if (unix == -1) {
        cout << "Неизвестный формат.\n";
    } else {
        cout << "Unix timestamp: " << unix << "\n";
        cout << "UTC: " << put_time(gmtime(&unix), "%Y-%m-%d %H:%M:%S") << "\n";
    }
    
    return 0;
}
