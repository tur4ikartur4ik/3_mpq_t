#ifndef FRACTION_H
#define FRACTION_H

#include <iostream>
#include <gmp.h>
#include <string>

using namespace std;

class Fraction
{
private:
    mpq_t fract;
    
public:
    // Конструктор по умолчанию
    Fraction();

    // Конструктор с параметрами
    Fraction(string f);

    // Конструктор копирования
    Fraction(const Fraction& other);

    // Установка значений числителю и знаменателю
    void Set(string f);

    // Сокращение дроби
    void reduce();

    // Перевод в десятичную дробь
    string toDecimal(int maxDigits, bool points) const;

    // Оператор присваивания
    Fraction& operator=(const Fraction& other);

    // Перегрузки арифметических операций
    Fraction operator+(const Fraction& other) const;
    Fraction operator-(const Fraction& other) const;
    Fraction operator*(const Fraction& other) const;
    Fraction operator/(const Fraction& other) const;

    // Перегрузки операторов сравнения
    bool operator==(const Fraction& other) const;
    bool operator!=(const Fraction& other) const;

    // Перегрузка вывода
    friend ostream& operator<<(ostream& out, const Fraction& f);

    // Деструктор
    ~Fraction();
};

#endif
