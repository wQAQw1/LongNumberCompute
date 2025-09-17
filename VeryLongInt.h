#ifndef VERYLONGINT_H
#define VERYLONGINT_H
#include <iostream>
#include <stdio.h>
#include <cstdio>
#include <cstdlib>
#include <math.h>
#include <time.h>
#include <string.h>
#include <string>
#include <cctype>
#include <iomanip>
#include <sstream>
using namespace std;

class VeryLongInt {
private:
	string number = "0";
	int symbol = 0; // 0为正 1为负
public:
	VeryLongInt(){}
	VeryLongInt(const char* num) {
		int type = 10;
		if (type = is_right_number_char(num)) {
			number = num;
			if (type < 0) {
				symbol = 1;
				number.erase(0, 1);
			}
			to_ten_format();
		}
	}
	VeryLongInt(string str) {
		int type = 10;
		const char* num = str.c_str();
		if (type = is_right_number_char(num)) {
			number = num;
			if (type < 0) {
				symbol = 1;
				number.erase(0, 1);
			}
			to_ten_format();
		}
	}
	VeryLongInt(long long lon) {
		string str = to_string(lon);
		const char* num = str.c_str();
		int type = 10;
		if (type = is_right_number_char(num)) {
			number = num;
			if (type < 0) {
				symbol = 1;
				number.erase(0, 1);
			}
			to_ten_format();
		}
	}
	VeryLongInt(int i) : VeryLongInt(static_cast<long long>(i)) {}
	VeryLongInt(long i) : VeryLongInt(static_cast<long long>(i)) {}
	VeryLongInt(char c) {
		if (c >= '0' && c <= '9') {
			string s = to_string(c - '0');
			number = s;
		}
	}
	VeryLongInt(const VeryLongInt& vli) {
		number = vli.number;
		symbol = vli.symbol;
	}
	~VeryLongInt(){}

	int len() const {
		return number.size();
	}
	char get_symbol();
	int is_right_number_char(const char* num);
	void to_ten_format();
	void eight_to_ten_format();
	void sixt_to_ten_format();
	void remove_excess();
	void print_eight(int num = 8);
	void print_sixteen(int num = 16);
	void print_format(int format);
	char& operator[](int i);
	VeryLongInt& operator++();
	VeryLongInt operator++(int);
	VeryLongInt& operator--();
	VeryLongInt operator--(int);
	VeryLongInt operator-();
	friend VeryLongInt add(VeryLongInt v1, VeryLongInt v2);
	friend VeryLongInt subtract(VeryLongInt v1, VeryLongInt v2);
	friend VeryLongInt multiply(VeryLongInt v1, VeryLongInt v2);
	friend VeryLongInt divide(VeryLongInt v1, VeryLongInt v2);
	friend VeryLongInt seek_remainder(VeryLongInt v1, VeryLongInt v2);
	friend VeryLongInt fabs(const VeryLongInt& v);
	friend ostream& operator<<(ostream& os, const VeryLongInt& vli);
	friend istream& operator>>(istream& is, VeryLongInt& vli);
	friend VeryLongInt operator+(const VeryLongInt& v1, const VeryLongInt& v2);
	friend VeryLongInt operator-(const VeryLongInt& v1, const VeryLongInt& v2);
	friend VeryLongInt operator*(const VeryLongInt& v1, const VeryLongInt& v2);
	friend VeryLongInt operator/(const VeryLongInt& v1, const VeryLongInt& v2);
	friend VeryLongInt operator%(const VeryLongInt& v1, const VeryLongInt& v2);
	friend int operator>(const VeryLongInt& v1, const VeryLongInt& v2);
	friend int operator==(const VeryLongInt& v1, const VeryLongInt& v2);
	friend int operator<(const VeryLongInt& v1, const VeryLongInt& v2);
	friend int operator>=(const VeryLongInt& v1, const VeryLongInt& v2);
	friend int operator!=(const VeryLongInt& v1, const VeryLongInt& v2);
	friend int operator<=(const VeryLongInt& v1, const VeryLongInt& v2);
	friend VeryLongInt operator+=(VeryLongInt& v1, const VeryLongInt& v2);
	friend VeryLongInt operator-=(VeryLongInt& v1, const VeryLongInt& v2);
	friend VeryLongInt operator*=(VeryLongInt& v1, const VeryLongInt& v2);
	friend VeryLongInt operator/=(VeryLongInt& v1, const VeryLongInt& v2);
	friend VeryLongInt operator%=(VeryLongInt& v1, const VeryLongInt& v2);
};
const char* get_week(int time);
void print_menu();
#endif