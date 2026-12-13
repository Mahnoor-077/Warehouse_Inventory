#ifndef DOMAINTYPES_H
#define DOMAINTYPES_H

#include <string>
#include <ctime>

using namespace std;

enum ProductType {
    PERISHABLE = 0,
    NON_PERISHABLE = 1,
    STACKED_BIN = 2,
    BULK_PALLET = 3
};

enum StorageMode {
    FIFO_QUEUE = 0,
    LIFO_STACK = 1
};

inline string productTypeToString(ProductType type) {
    if (type == PERISHABLE) return "PERISHABLE";
    if (type == NON_PERISHABLE) return "NON_PERISHABLE";
    if (type == STACKED_BIN) return "STACKED_BIN";
    return "BULK_PALLET";
}

inline ProductType intToProductType(int val) {
    if (val == 0) return PERISHABLE;
    if (val == 1) return NON_PERISHABLE;
    if (val == 2) return STACKED_BIN;
    return BULK_PALLET;
}

inline string storageModeToString(StorageMode mode) {
    if (mode == FIFO_QUEUE) return "FIFO_QUEUE";
    return "LIFO_STACK";
}

struct Date {
    int year;
    int month;
    int day;

    Date() : year(2026), month(1), day(1) {}
    Date(int y, int m, int d) : year(y), month(m), day(d) {}

    int toComparableInt() const {
        return year * 10000 + month * 100 + day;
    }

    string toString() const {
        string yStr = to_string(year);
        string mStr = (month < 10 ? "0" : "") + to_string(month);
        string dStr = (day < 10 ? "0" : "") + to_string(day);
        return yStr + "-" + mStr + "-" + dStr;
    }

    static Date fromString(const string& str) {
        if (str.length() < 10) return Date(2026, 1, 1);
        int y = atoi(str.substr(0, 4).c_str());
        int m = atoi(str.substr(5, 2).c_str());
        int d = atoi(str.substr(8, 2).c_str());
        if (y < 1900 || m < 1 || m > 12 || d < 1 || d > 31) {
            return Date(2026, 1, 1);
        }
        return Date(y, m, d);
    }

    static Date getCurrentDate() {
        time_t now = time(0);

        tm ltm = {};
        localtime_s(&ltm, &now);

        return Date(1900 + ltm.tm_year, 1 + ltm.tm_mon, ltm.tm_mday);
    }


    int daysBetween(const Date& target) const {
        tm a = {};
        a.tm_year = year - 1900;
        a.tm_mon = month - 1;
        a.tm_mday = day;

        tm b = {};
        b.tm_year = target.year - 1900;
        b.tm_mon = target.month - 1;
        b.tm_mday = target.day;

        time_t timeA = mktime(&a);
        time_t timeB = mktime(&b);
        if (timeA == -1 || timeB == -1) {
            return (target.year - year) * 365 + (target.month - month) * 30 + (target.day - day);
        }
        double diffSeconds = difftime(timeB, timeA);
        return static_cast<int>(diffSeconds / 86400.0);
    }

    bool operator<(const Date& other) const {
        return toComparableInt() < other.toComparableInt();
    }

    bool operator<=(const Date& other) const {
        return toComparableInt() <= other.toComparableInt();
    }

    bool operator>(const Date& other) const {
        return toComparableInt() > other.toComparableInt();
    }

    bool operator>=(const Date& other) const {
        return toComparableInt() >= other.toComparableInt();
    }

    bool operator==(const Date& other) const {
        return toComparableInt() == other.toComparableInt();
    }

    bool operator!=(const Date& other) const {
        return toComparableInt() != other.toComparableInt();
    }
};

#endif