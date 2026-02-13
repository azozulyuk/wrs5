#pragma once

/* Citation and Sources...
-----------------------------------------------------------
Workshop 5
Module: 5
Filename: Mark.h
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

#ifndef SENECA_MARK_H
#define SENECA_MARK_H
#include <iostream>
#include <fstream>
const char GPA = 'G';
const char MARK = 'M';
const char GRADE = 'R';
namespace seneca {

   class Mark {
       char m_grade[3]{};
      double m_value{};
       char m_type{ MARK };

      bool isValid() const;

  public:
        Mark(int value = 0, char type = 'M');
        Mark(double value);

        Mark& operator+= (const Mark& other);
        Mark& operator-= (const Mark& other);
        Mark operator+ (const Mark& other) const;
        Mark operator- (const Mark& other) const;

        Mark& operator/= (int other);
        Mark operator/ (int other) const;

       Mark& operator= (int value);
       Mark& operator= (char type);

       double raw() const;

        operator int() const;
        operator double() const;
        operator const char* () const;
        operator bool() const;
        std::ostream& display(std::ostream& os = std::cout) const;

        friend double operator/(double left, const Mark& right);
        friend int operator/(int left, const Mark& right);
    };
    std::ostream& display(const Mark& m, char type, std::ostream& os = std::cout);
    std::ostream& operator<<(std::ostream& os, const Mark& m);
    std::istream& operator>>(std::istream& is, Mark& m);
    std::ifstream& operator>>(std::ifstream& ifs, Mark& m);

  double operator+(double left, const Mark& right);
  int operator+(int left, const Mark& right);

    double operator-(double left, const Mark& right);
    int operator-(int left, const Mark& right);

}

#endif
