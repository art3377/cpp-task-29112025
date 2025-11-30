#include <iostream>
#include <array>
#include <cstring>
#include <stdexcept>

// Improved String class with move semantics
class String {
private:
    char* str_;
    unsigned len_;

public:
    String(const char* s = "") {
        std::cout << "String Constructor" << std::endl;
        if (!s) { str_ = new char[1]; str_[0] = '\0'; len_ = 0; return; }
        len_ = strlen(s);
        str_ = new char[len_ + 1];
        strcpy(str_, s);
    }

    ~String() {
        std::cout << "String Destructor" << std::endl;
        delete[] str_;
    }

    String(const String& other) : len_(other.len_) {
        std::cout << "String Copy ctor" << std::endl;
        str_ = new char[len_ + 1];
        strcpy(str_, other.str_);
    }

    String(String&& other) noexcept : str_(other.str_), len_(other.len_) {
        std::cout << "String Move ctor" << std::endl;
        other.str_ = nullptr; other.len_ = 0;
    }

    String& operator=(const String& other) {
        std::cout << "String Copy assign" << std::endl;
        if (this != &other) {
            delete[] str_;
            len_ = other.len_;
            str_ = new char[len_ + 1];
            strcpy(str_, other.str_);
        }
        return *this;
    }

    String& operator=(String&& other) noexcept {
        std::cout << "String Move assign" << std::endl;
        if (this != &other) {
            delete[] str_;
            str_ = other.str_; len_ = other.len_;
            other.str_ = nullptr; other.len_ = 0;
        }
        return *this;
    }

    const char* c_str() const { return str_ ? str_ : ""; }
    unsigned length() const { return len_; }
};

// Improved base DateTime class (private inheritance)
class DateTime {
protected:
    int year, month, day, hour, minute, second;

    bool isValidDate(int y, int m, int d) const {
        if (y < 1 || y > 9999 || m < 1 || m > 12 || d < 1) return false;
        static const std::array<int, 12> days = {31,28,31,30,31,30,31,31,30,31,30,31};
        int maxd = days[m-1];
        if (m == 2 && isLeapYear(y)) maxd = 29;
        return d <= maxd;
    }

    bool isLeapYear(int y) const { return (y % 4 == 0 && (y % 100 != 0 || y % 400 == 0)); }

    bool isValidTime(int h, int min, int sec) const {
        return h >= 0 && h <= 23 && min >= 0 && min <= 59 && sec >= 0 && sec <= 59;
    }

public:
    DateTime() : year(2025), month(1), day(1), hour(0), minute(0), second(0) {}

    DateTime(int y, int m, int d, int h, int min, int sec) {
        if (!isValidDate(y, m, d) || !isValidTime(h, min, sec))
            throw std::invalid_argument("Invalid DateTime");
        year = y; month = m; day = d; hour = h; minute = min; second = sec;
    }

    void setDate(int y, int m, int d) {
        if (!isValidDate(y, m, d)) throw std::invalid_argument("Invalid date");
        year = y; month = m; day = d;
    }

    void setTime(int h, int min, int sec) {
        if (!isValidTime(h, min, sec)) throw std::invalid_argument("Invalid time");
        hour = h; minute = min; second = sec;
    }

    bool isHoliday() const {
        return (month == 1 && day == 1) || (month == 3 && day == 8) ||
               (month == 2 && day == 23) || (month == 5 && (day == 1 || day == 9)) ||
               (month == 6 && day == 12) || (month == 11 && day == 4);
    }

    bool isNight() const { return hour >= 23 || hour < 6; }  // Fixed: until 5:59

    int getYear() const { return year; }
    int getMonth() const { return month; }
    int getDay() const { return day; }
    int getHour() const { return hour; }
    int getMinute() const { return minute; }
    int getSecond() const { return second; }

    bool operator<(const DateTime& other) const {
        if (year != other.year) return year < other.year;
        if (month != other.month) return month < other.month;
        if (day != other.day) return day < other.day;
        if (hour != other.hour) return hour < other.hour;
        if (minute != other.minute) return minute < other.minute;
        return second < other.second;
    }
};

// Event class - private inheritance from DateTime + String fields
class Event : private DateTime {
private:
    String title;
    String description;
    String location;

public:
    Event(const char* t, const char* desc, const char* loc,
          int y=2025, int m=1, int d=1, int h=0, int min=0, int sec=0)
        : DateTime(y, m, d, h, min, sec), title(t), description(desc), location(loc) {}

    void setEventDetails(const char* t, const char* desc, const char* loc) {
        title = t; description = desc; location = loc;
    }

    void setDateTime(int y, int m, int d, int h, int min, int sec) {
        setDate(y, m, d); setTime(h, min, sec);  // Use protected base methods
    }

    const String& getTitle() const { return title; }
    const String& getDescription() const { return description; }
    const String& getLocation() const { return location; }

    bool isHolidayEvent() const { return isHoliday(); }
    bool isNightEvent() const { return isNight(); }

    // Date/time getters through Event interface (base hidden)
    int getYear() const { return DateTime::getYear(); }
    int getMonth() const { return DateTime::getMonth(); }
    int getDay() const { return DateTime::getDay(); }
    int getHour() const { return DateTime::getHour(); }
    int getMinute() const { return DateTime::getMinute(); }
    int getSecond() const { return DateTime::getSecond(); }
};

int main() {
    try {
        Event event("Team Meeting", "Project discussion", "Office", 2025, 12, 31, 23, 0, 0);
        std::cout << "Event: " << event.getTitle().c_str() << std::endl;
        std::cout << "Date: " << event.getYear() << "-" << event.getMonth() << "-" 
                  << event.getDay() << std::endl;
        std::cout << "Holiday? " << (event.isHolidayEvent() ? "Yes" : "No") << std::endl;
        std::cout << "Night? " << (event.isNightEvent() ? "Yes" : "No") << std::endl;
        std::cout << "Location: " << event.getLocation().c_str() << std::endl;
    } catch (const std::exception& e) {
        std::cout << "Error: " << e.what() << std::endl;
    }
    return 0;
}
