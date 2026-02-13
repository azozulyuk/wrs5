/* Citation and Sources...
-----------------------------------------------------------
Workshop 5
Module: 5
Filename: Mark.cpp
-----------------------------------------------------------
Author: Anastasiya Zozulyuk
Student number: 139,230,247
Email: azozulyuk@myseneca.ca
Subject: BTP200NAA
-----------------------------------------------------------
Revision History
------- --------- ------------------------------------------
Version Date      Reason
V0.7    2025/02/12  Completing code
V0.8    2025/02/13  Debugged
V0.9    -         Asked prof for help for XYZ
V1.0    2026/02/13  Ready for submission
-----------------------------------------------------------
I have done all the coding by myself and only copied the code
that my professor provided to complete my work for function main,ect.
-----------------------------------------------------------
*/
#include <iostream>
#include <iomanip>
#include <cmath>
#include <limits>
#include "Mark.h"
using namespace std;

namespace seneca {

    bool Mark::isValid()const {
        return (m_value >= 0 && m_value <= 100);
    }

        Mark::Mark(int value, char type) {
        *this = type;
        m_value = double(value);
    }

    Mark::Mark(double value) {
        m_type = MARK;
        m_value = value;
    }

    Mark& Mark::operator+=(const Mark& M) {
        m_value += M.m_value;
        return *this;
    }

       Mark& Mark::operator-=(const Mark& M) {
        m_value -= M.m_value;
        return *this;
    }

    Mark Mark::operator+(const Mark& M) const {
        return Mark(*this) += M;
    }

    Mark Mark::operator-(const Mark& M)const {
        return Mark(*this) -= M;
    }

       Mark& Mark::operator/=(int other) {
        m_value = m_value / other;
        return *this;
    }

    Mark Mark::operator/(int other) const {
        return Mark(m_value / other);
    }

       Mark& Mark::operator=(int value) {
        m_value = value;
        return *this;
    }

    Mark& Mark::operator=(char type) {
        m_type = MARK;
        if (type == GRADE || type == GPA) m_type = type;
        return *this;
    }

    double Mark::raw() const {
        return m_value;
    }

    Mark::operator int() const {
        if (!isValid()) return -1;
        return int(round(m_value));
    }

       Mark::operator bool() const {
        return isValid();
    }

       Mark::operator double() const {
        if (!isValid()) return -1;
        return m_value * 0.04;
    }

    Mark::operator const char* () const {
        char* grade = const_cast<char*>(m_grade);
        int value = int(*this);
        grade[1] = grade[2] = '\0';

        if (value < 0 || value > 100) grade[0] = 'X';
        else if (value >= 90) grade[0] = 'A', grade[1] = '+';
        else if (value >= 80) grade[0] = 'A';
        else if (value >= 75) grade[0] = 'B', grade[1] = '+';
        else if (value >= 70) grade[0] = 'B';
        else if (value >= 65) grade[0] = 'C', grade[1] = '+';
        else if (value >= 60) grade[0] = 'C';
        else if (value >= 55) grade[0] = 'D', grade[1] = '+';
        else if (value >= 50) grade[0] = 'D';
        else grade[0] = 'F';

        return m_grade;
    }
    ostream& Mark::display(ostream& os) const {
        if (!isValid()) {
            if (m_type == GRADE) os << "**";
            else os << "***";
            return os;
        }

        if (m_type == GPA) {
            os << setw(3) << fixed << setprecision(1) << (double)(*this);
        }
        else if (m_type == MARK) {
            char old = os.fill('_');
            os << right << setw(3) << (int)(*this);
            os.fill(old);
        }
        else {
            os << left << setw(3) << (const char*)(*this);
        }
        return os;
    }

        ostream& display(const Mark& m, char type, ostream& os) {
        Mark temp = m;
        temp = MARK;
        temp.display(os);

        if (type != MARK) {
            os << ": ";
            temp = m;
            temp = type;
            temp.display(os);
        }
        return os;
    }

        ostream& operator<<(ostream& os, const Mark& m) {
        return m.display(os);
    }

       istream& operator>>(istream& is, Mark& m) {
        int value;
        char ch;

        while (true) {
            if (!(is >> value)) {
                is.clear();
                is.ignore(10000, '\n');
                cout << "Invalid integer, try again.\n> ";
                continue;
            }

            ch = is.get();
            if (ch != '\n') {
                is.ignore(10000, '\n');
                cout << "Invalid trailing characters. Please enter only an integer.\n> ";
                continue;
            }

            if (value < 0 || value > 100) {
                cout << "Invalid mark. Enter a value between 0 and 100.\n> ";
                continue;
            }

            m = value;
            break;
        }
        return is;
    }

       ifstream& operator>>(ifstream& ifs, Mark& m) {
        int value{};
        char comma{};
        char type{};

        ifs >> value;
        if (!ifs) return ifs;

        ifs >> comma;
        if (!ifs) return ifs;

        ifs >> type;
        if (!ifs) return ifs;

        if (comma == ',') {
            m = value;
            m = type;
        }

        ifs.ignore(10000, '\n');

        return ifs;
    }
    double operator+(double left, const Mark& right) { return left + right.raw(); }
    int operator+(int left, const Mark& right) { return left + (int)right; }
    double operator-(double left, const Mark& right) { return left - right.raw(); }
    int operator-(int left, const Mark& right) { return left - (int)right; }
    double operator/(double left, const Mark& right) { return left / right.m_value; }
    int operator/(int left, const Mark& right) { return left / int(round(right.m_value)); }

}
