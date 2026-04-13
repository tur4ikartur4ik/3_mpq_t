#include "../include/Fraction.h"
#include <algorithm>
#include <stdexcept>
#include <cstdlib>

using namespace std;

// Конструктор по умолчанию
Fraction::Fraction()
{
    // mpq_init(x): инициализирует рациональное число x
    mpq_init(fract);

    // mpq_set_si(x, num, den): x = num / den
    mpq_set_si(fract, 0, 1);
}

// Конструктор с параметром-строкой
Fraction::Fraction(string f)
{
    // mpq_init(x): инициализирует рациональное число x
    mpq_init(fract);

    Set(f);
}

// Конструктор копирования
Fraction::Fraction(const Fraction& other)
{
    // mpq_init(x): инициализирует рациональное число x
    mpq_init(fract);

    // mpq_set(a, b): a = b
    mpq_set(fract, other.fract);
}

// Установка значения дроби из строки
void Fraction::Set(string f)
{
    // mpq_set_str(x, str, base): считывает рациональное число из строки str в системе base
    // Форматы допустимы такие: "3/4", "-7/5", "12"
    if (mpq_set_str(fract, f.c_str(), 10) != 0)
        throw invalid_argument("Некорректная строка для дроби.");

    reduce();

    // mpz_sgn(x): возвращает знак большого целого x
    // Здесь проверяем знаменатель после нормализации
    if (mpz_sgn(mpq_denref(fract)) == 0)
        throw invalid_argument("Знаменатель не может быть равен 0.");
}

// Сокращение дроби
void Fraction::reduce()
{
    // mpq_canonicalize(x): сокращает дробь x и делает знаменатель положительным
    mpq_canonicalize(fract);
}

// Перевод в десятичную дробь
string Fraction::toDecimal(int maxDigits, bool points) const
{
    // Если дробь равна 0
    if (mpq_sgn(fract) == 0)
        return "0";

    string result;

    // Временные большие целые:
    mpz_t numAbs, denAbs, integerPart, remainder, digit;
    mpz_inits(numAbs, denAbs, integerPart, remainder, digit, NULL);

    // mpz_abs(r, x): r = |x|
    mpz_abs(numAbs, mpq_numref(fract));
    mpz_abs(denAbs, mpq_denref(fract));

    // mpz_tdiv_qr(q, r, a, b): q = a / b, r = a % b
    mpz_tdiv_qr(integerPart, remainder, numAbs, denAbs);

    // Если дробь отрицательная, добавляем "-"
    if (mpq_sgn(fract) < 0)
        result += "-";

    // mpz_get_str(NULL, base, x): возвращает строковое представление числа x
    char* intStr = mpz_get_str(NULL, 10, integerPart);
    result += intStr;
    free(intStr);

    // Если остаток нулевой, дробь целая
    if (mpz_sgn(remainder) == 0)
    {
        mpz_clears(numAbs, denAbs, integerPart, remainder, digit, NULL);
        return result;
    }

    result += ".";

    string fractional;

    // Формируем цифры после запятой
    while (mpz_sgn(remainder) != 0 && (int)fractional.size() < maxDigits)
    {
        // mpz_mul_ui(x, x, n): x = x * n
        mpz_mul_ui(remainder, remainder, 10);

        // mpz_tdiv_qr(q, r, a, b): q = a / b, r = a % b
        mpz_tdiv_qr(digit, remainder, remainder, denAbs);

        // mpz_get_ui(x): переводит x в unsigned long
        fractional += char('0' + mpz_get_ui(digit));
    }

    result += fractional;

    mpz_clears(numAbs, denAbs, integerPart, remainder, digit, NULL);
    return result;
}

// Оператор присваивания
Fraction& Fraction::operator=(const Fraction& other)
{
    if (this != &other)
    {
        // mpq_set(dest, src): dest = src
        mpq_set(fract, other.fract);
    }

    return *this;
}

// Перегрузка +
Fraction Fraction::operator+(const Fraction& other) const
{
    Fraction result;

    // mpq_add(r, a, b): r = a + b
    mpq_add(result.fract, fract, other.fract);

    result.reduce();
    return result;
}

// Перегрузка -
Fraction Fraction::operator-(const Fraction& other) const
{
    Fraction result;

    // mpq_sub(r, a, b): r = a - b
    mpq_sub(result.fract, fract, other.fract);

    result.reduce();
    return result;
}

// Перегрузка *
Fraction Fraction::operator*(const Fraction& other) const
{
    Fraction result;

    // mpq_mul(r, a, b): r = a * b
    mpq_mul(result.fract, fract, other.fract);

    result.reduce();
    return result;
}

// Перегрузка /
Fraction Fraction::operator/(const Fraction& other) const
{
    // Проверка деления на ноль
    if (mpq_sgn(other.fract) == 0)
        throw invalid_argument("Деление на ноль невозможно.");

    Fraction result;

    // mpq_div(r, a, b): r = a / b
    mpq_div(result.fract, fract, other.fract);

    result.reduce();
    return result;
}

// Перегрузка ==
bool Fraction::operator==(const Fraction& other) const
{
    // mpq_equal(a, b): возвращает true, если a == b
    return mpq_equal(fract, other.fract) != 0;
}

// Перегрузка !=
bool Fraction::operator!=(const Fraction& other) const
{
    return !(*this == other);
}

// Перегрузка вывода
ostream& operator<<(ostream& out, const Fraction& f)
{
    char* str = mpq_get_str(NULL, 10, f.fract);
    out << str;

    free(str);
    return out;
}

// Деструктор
Fraction::~Fraction()
{
    // mpq_clear(x): освобождает память, занятую числом x
    mpq_clear(fract);
}