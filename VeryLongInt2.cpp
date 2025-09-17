#include <iostream>
#include <stdio.h>
#include <cstdio>
#include <cstdlib>
#include "VeryLongInt.h"
#include <math.h>
#include <time.h>
#include <string.h>
#include <string>
#include <cctype>
#include <iomanip>
#include <sstream>

string sym_char[2] = { "","-" };
int sym_int[2] = { 1,-1 };

//判断char[]字符串是否合法 返回进制(10 / 8 / 16 / -10 / -8 / -16) 或非法(0)
int VeryLongInt::is_right_number_char(const char* num) {
	int len = strlen(num);
	int sym = 0;

	if (num[0] == '-') {
		if (len == 1) return 0;
		sym = 1;
	}
	if (len == 1 + sym) {
		if (isdigit(num[0 + sym])) return 10 * sym_int[sym];
		else return 0;
	}
	else if (num[0 + sym] == '0') {
		if (num[1 + sym] == 'x' || num[1 + sym] == 'X') {
			if (len == 2 + sym) return 0;
			for (int i = 2 + sym; i < len; i++) {
				if (!(isdigit(num[i]) || (num[i] > 64 && num[i] < 71) || (num[i] > 96 && num[i] < 103))) {
					return 0;
				}
			}
			return 16 * sym_int[sym];
		}
		for (int i = 1 + sym; i < len; i++) {
			if (!(num[i] >= '0' && num[i] < '8')) return 0;
		}
		return 8 * sym_int[sym];
	}
	else {
		for (int i = sym; i < len; i++) {
			if (!isdigit(num[i])) return 0;
		}
		return 10 * sym_int[sym];
	}
}

//将合法的字符串转化为十进制
void VeryLongInt::to_ten_format() {
	int type = 10;
	if (number[0] == '0') {
		type = 8;
		if(number[1] == 'x' || number[1] == 'X') type = 16;
	}

	if (type == 10) return;
	else if (type == 8){
		eight_to_ten_format();
	}
	else if (type == 16) {
		sixt_to_ten_format();
	}
	if (number == "0") symbol = 0;
}

//将合法八进制转化为十进制
void VeryLongInt::eight_to_ten_format() {
	int len = number.size();
	string DEC(len, '0');
	string N = "1";
	int next = 0;
	int last = 0;
	
	for (int i = len - 1; i >= 0; i--) {
		int L = N.size();
		next = 0;
		last = 0;
		for (int n = L - 1; n >= 0; n--) {
			next = ((int)(DEC[len - L + n] - '0') + (int)(number[i] - '0') * (int)(N[n] - '0') + last) / 10;
			DEC[len - L + n] = ((int)(DEC[len - L + n] - '0') +
				(int)(number[i] - '0') * (int)(N[n] - '0') + last) % 10 + '0';
			last = next;
		}
		for (int n = len - L - 1; n >= 0; n--) {
			DEC[n] = DEC[n] + next;
			if (DEC[n] <= '9') break;
			while (DEC[n] > '9') {
				next = 0;
				DEC[n] = DEC[n] - 10;
				next++;
			}
		}
		// N * 8
		int N_next = 0;
		int N_last = 0;
		for (int n = L - 1; n >= 0; n--) {
			N_next = ((int)(N[n] - '0') * 8 + N_last) / 10;
			N[n] = ((int)(N[n] - '0') * 8 + N_last) % 10 + '0';
			N_last = N_next;
		}
		if (N_next) N = to_string(N_next) + N;
	}
	number = DEC;
	remove_excess();
}

//将合法十六进制转化为十进制
void VeryLongInt::sixt_to_ten_format() {
	int len = number.size();
	int LEN = len * 2;
	string HEX(LEN, '0');
	string N = "1";
	int next = 0;
	int last = 0;

	for (int i = len - 1; i >= 0; i--) {
		int L = N.size();
		next = 0;
		last = 0;
		for (int n = L - 1; n >= 0; n--) {
			int to_ten = 0;
			if (isdigit(number[i])) to_ten = number[i] - '0';
			if (number[i] > 64 && number[i] < 71) to_ten = number[i] - 55;
			if (number[i] > 96 && number[i] < 103) to_ten = number[i] - 87;
			next = ((int)(HEX[LEN - L + n] - '0') + to_ten * (int)(N[n] - '0') + last) / 10;
			HEX[LEN - L + n] = ((int)(HEX[LEN - L + n] - '0') +
				to_ten * (int)(N[n] - '0') + last) % 10 + '0';
			last = next;
		}
		for (int n = LEN - L - 1; n >= 0; n--) {
			HEX[n] = HEX[n] + next;
			if (HEX[n] <= '9') break;
			while (HEX[n] > '9') {
				next = 0;
				HEX[n] = HEX[n] - 10;
				next++;
			}
		}
		// N * 16
		int N_next = 0;
		int N_last = 0;
		for (int n = L - 1; n >= 0; n--) {
			N_next = ((int)(N[n] - '0') * 16 + N_last) / 10;
			N[n] = ((int)(N[n] - '0') * 16 + N_last) % 10 + '0';
			N_last = N_next;
		}
		if (N_next) N = to_string(N_next) + N;
	}
	number = HEX;
	remove_excess();
}

//移除转为十进制时多余的0
void VeryLongInt::remove_excess() {
	while (number[0] == '0' && len() > 1) {
		number.erase(0, 1);
	}
}

//重载 []   返回数字从左往右第i + 1位(忽略负号)  越界则返回 '0'
char& VeryLongInt::operator[](int i) {
	int len = number.size();
	char a = '0';
	if (i >= len || i < 0) return a;
	else return number[i];
}

//重载 <<  每四位中间插入 , 逗号
ostream& operator<<(ostream& os, const VeryLongInt& vli) {
	int len = vli.number.size();
	int excess = len % 4;
	int i = 1;
	os << sym_char[vli.symbol];
	while (i <= len) {
		os << vli.number[i - 1];
		if ((len - i) % 4 == 0 && (len - i)) os << ",";
		i++;
	}
	return os;
}

//重载 >>
istream& operator>>(istream& is, VeryLongInt& vli) {
	string in = "0";
	int type = 10;
	is >> in;
	if (type = vli.is_right_number_char(in.c_str())) {
		vli.symbol = 0;
		vli.number = in;
		if (type < 0) {
			vli.symbol = 1;
			vli.number.erase(0, 1);
		}
		vli.to_ten_format();
	}
	return is;
}

//重载 +   处理正负号后调用加法/减法
VeryLongInt operator+(const VeryLongInt& v1, const VeryLongInt& v2) {
	VeryLongInt vli;
	if (v1.symbol == v2.symbol) {
		vli.symbol = v1.symbol;
		vli = add(v1, v2);
	}
	else {
		if (fabs(v1) >= fabs(v2)) {
			vli = subtract(v1, v2);
			vli.symbol = v1.symbol;
		}
		else {
			vli = subtract(v2, v1);
			vli.symbol = v2.symbol;
		}
	}
	if (vli.number == "0") vli.symbol = 0;
	return vli;
}

//重载 -   处理正负号后调用加法/减法
VeryLongInt operator-(const VeryLongInt& v1, const VeryLongInt& v2) {
	VeryLongInt vli;
	if (v1.symbol + v2.symbol == 1) {
		vli = add(v1, v2);
		vli.symbol = v1.symbol;
	}
	else {
		if (fabs(v1) > fabs(v2)) {
			vli = subtract(v1, v2);
			vli.symbol = v1.symbol;
		}
		else {
			vli = subtract(v2, v1);
			vli.symbol = 1 - v2.symbol;
		}
	}
	if (vli.number == "0") vli.symbol = 0;
	return vli;
}

//重载 fabs 取绝对值
VeryLongInt fabs(const VeryLongInt& v) {
	VeryLongInt vli = v;
	vli.symbol = 0;
	return vli;
}

//实现加法
VeryLongInt add(VeryLongInt v1, VeryLongInt v2) {
	int len = v1.number.size() > v2.number.size() ? v1.number.size() : v2.number.size();
	int next = 0;
	int last = 0;
	VeryLongInt vli = v1;

	while (v1.number.size() > v2.number.size()) {
		v2.number.insert(0, 1, '0');
	}
	while (v1.number.size() < v2.number.size()) {
		v1.number.insert(0, 1, '0');
		vli.number.insert(0, 1, '0');
	}
	for (int i = len - 1; i >= 0; i--) {
		next = ((int)(v1[i] - '0') + (int)(v2[i] - '0') + last) / 10;
		vli[i] = ((int)(v1[i] - '0') + (int)(v2[i] - '0') + last) % 10 + '0';
		last = next;
	}
	if (next) vli.number = to_string(next) + vli.number;
	return vli;
}

//实现减法 不考虑符号(符号在重载+ -中考虑) v1 大  v2小
VeryLongInt subtract(VeryLongInt v1, VeryLongInt v2) {
	int len = v1.number.size();
	int next = 0;
	int last = 0;
	int d = 0;
	VeryLongInt vli = v1;

	while (v1.number.size() > v2.number.size()) {
		v2.number.insert(0, 1, '0');
	}
	for (int i = len - 1; i >= 0; i--) {
		next = 0;
		d = v1[i] - v2[i] - last;
		if (d < 0) {
			d = d + 10;
			next = 1;
		}
		vli[i] = d + '0';
		last = next;
	}
	vli.remove_excess();
	if (vli.number == "") {
		vli.number = "0";
		vli.symbol = 0;
	}
	return vli;
}

//重载 >
int operator>(const VeryLongInt& v1, const VeryLongInt& v2) {
	if (v1.symbol != v2.symbol) return (v1.symbol < v2.symbol);
	int sym = 1 - v1.symbol;

	if (v1.len() != v2.len()) return ((v1.len() > v2.len()) && sym) || (!(v1.len() > v2.len()) && (1 - sym));
	int len = v1.len();
	for (int i = 0; i < len; i++) {
		if (v1.number[i] != v2.number[i]) 
			return ((v1.number[i] > v2.number[i]) && sym) || (!(v1.number[i] > v2.number[i]) && (1 - sym));
	}
	return 0;
}

//重载 ==
int operator==(const VeryLongInt& v1, const VeryLongInt& v2) {
	if (v1.symbol == v2.symbol) {
		if (v1.len() == v2.len()) {
			int len = v1.len();
			for (int i = 0; i < len; i++) {
				if (v1.number[i] != v2.number[i]) {
					return 0;
				}
			}
			return 1;
		}
	}
	return 0;
}

//重载 <
int operator<(const VeryLongInt& v1, const VeryLongInt& v2) {
	if (v1 > v2 || v1 == v2) return 0;
	return 1;
}

//重载 >=
int operator>=(const VeryLongInt& v1, const VeryLongInt& v2) {
	if (v1 < v2) return 0;
	return 1;
}

//重载 !=
int operator!=(const VeryLongInt& v1, const VeryLongInt& v2) {
	if (v1 == v2) return 0;
	return 1;
}

//重载 <=
int operator<=(const VeryLongInt& v1, const VeryLongInt& v2) {
	if (v1 > v2) return 0;
	return 1;
}

//重载 *   处理正负号
VeryLongInt operator*(const VeryLongInt& v1, const VeryLongInt& v2) {
	VeryLongInt vli;
	vli = multiply(v1, v2);
	if (v1.symbol + v2.symbol == 1 && vli.number != "0") vli.symbol = 1;
	else vli.symbol = 0;
	return vli;
}

//实现乘法 不考虑符号
VeryLongInt multiply(VeryLongInt v1, VeryLongInt v2) {
	int len = v1.len();
	int len2 = v2.len();
	int LEN = len + len2;
	string RS(LEN, '0');
	int next = 0;
	int last = 0;

	for (int i = len - 1; i >= 0; i--) {
		next = 0;
		last = 0;
		for (int n = len2 - 1; n >= 0; n--) {
			next = ((int)(RS[n + i + 1] - '0') + (int)(v1[i] - '0') * (int)(v2[n] - '0') + last) / 10;
			RS[n + i + 1] = ((int)(RS[n + i + 1] - '0') +
				(int)(v1[i] - '0') * (int)(v2[n] - '0') + last) % 10 + '0';
			last = next;
		}
		for (int n = i; n >= 0; n--) {
			RS[n] = RS[n] + next;
			if (RS[n] <= '9') break;
			while (RS[n] > '9') {
				next = 0;
				RS[n] = RS[n] - 10;
				next++;
			}
		}
	}
	while (RS[0] == '0' && RS.size() > 1) {
		RS.erase(0, 1);
	}
	VeryLongInt vli = RS;
	return vli;
}

//重载 /   处理正负号
VeryLongInt operator/(const VeryLongInt& v1, const VeryLongInt& v2) {
	VeryLongInt vli;
	vli = divide(v1, v2);
	if (v1.symbol + v2.symbol == 1 && vli.number != "0") vli.symbol = 1;
	else vli.symbol = 0;
	return vli;
}

//实现除法 不考虑符号 v1被除数 v2除数
//除数为0时返回被除数
VeryLongInt divide(VeryLongInt v1, VeryLongInt v2) {
	VeryLongInt mid = "";
	VeryLongInt vli("0");
	int len = v1.len();
	int len2 = v2.len();
	int place = 0;
	v1.symbol = 0;
	v2.symbol = 0;
	if (v2.number == "0") {
		vli = v1;
		cout << "错误!除数为0!" << endl;
		return vli;
	}
	if (fabs(v1) < fabs(v2)) return vli;

	vli.number = "";
	for (int i = 0; i < len2; i++) {
		mid.number = mid.number + v1[i];
	}
	for (int i = len2; i <= len; i++) {
		place = 0;
		while (mid >= v2) {
			mid = mid - v2;
			place++;
		}
		if (mid == 0) mid = "";
		vli.number = vli.number + to_string(place);
		if(i < len) mid.number = mid.number + v1[i];
	}
	vli.remove_excess();
	return vli;
}

//重载 %   处理正负号
VeryLongInt operator%(const VeryLongInt& v1, const VeryLongInt& v2) {
	VeryLongInt vli;
	vli = seek_remainder(v1, v2);
	if (vli != "0") vli.symbol = v1.symbol;
	return vli;
}

//实现求余 不考虑符号
//除数为0时返回被除数
VeryLongInt seek_remainder(VeryLongInt v1, VeryLongInt v2) {
	VeryLongInt mid = "";
	VeryLongInt vli;
	int len = v1.len();
	int len2 = v2.len();
	int place = 0;
	v1.symbol = 0;
	v2.symbol = 0;

	if (v2.number == "0") {
		vli = v1;
		cout << "错误!除数为0!" << endl;
		return vli;
	}
	if (v1 < v2) return v1;

	vli.number = "";
	for (int i = 0; i < len2; i++) {
		mid.number = mid.number + v1[i];
	}
	for (int i = len2; i <= len; i++) {
		while (mid >= v2) {
			mid = mid - v2;
		}
		if (mid == 0) mid = "";
		if (i < len) mid.number = mid.number + v1[i];
	}
	mid.remove_excess();
	if (mid == "") mid = "0";
	return mid;
}

//重载 +=
VeryLongInt operator+=(VeryLongInt& v1, const VeryLongInt& v2) {
	if (v1.symbol == v2.symbol) {
		v1 = add(v1, v2);
	}
	else {
		if (fabs(v1) >= fabs(v2)) {
			v1 = subtract(v1, v2);
		}
		else {
			v1 = subtract(v2, v1);
			v1.symbol = v2.symbol;
		}
	}
	if (v1.number == "0") v1.symbol = 0;
	return v1;
}

//重载 -=
VeryLongInt operator-=(VeryLongInt& v1, const VeryLongInt& v2) {
	if (v1.symbol + v2.symbol == 1) {
		v1 = add(v1, v2);
	}
	else {
		if (fabs(v1) > fabs(v2)) {
			v1 = subtract(v1, v2);
		}
		else {
			v1 = subtract(v2, v1);
			v1.symbol = 1 - v2.symbol;
		}
	}
	if (v1.number == "0") v1.symbol = 0;
	return v1;
}

//重载 *=
VeryLongInt operator*=(VeryLongInt& v1, const VeryLongInt& v2) {
	v1 = multiply(v1, v2);
	if (v1.symbol + v2.symbol == 1 && v1.number != "0") v1.symbol = 1;
	else v1.symbol = 0;
	return v1;
}

//重载 /=
VeryLongInt operator/=(VeryLongInt& v1, const VeryLongInt& v2) {
	v1 = divide(v1, v2);
	if (v1.symbol + v2.symbol == 1 && v1.number != "0") v1.symbol = 1;
	else v1.symbol = 0;
	return v1;
}

//重载 %=
VeryLongInt operator%=(VeryLongInt& v1, const VeryLongInt& v2) {
	int symbol = v1.symbol;
	v1 = seek_remainder(v1, v2);
	v1.symbol = symbol;
	if (v1 == "0") v1.symbol = 0;
	return v1;
}

//重载 前++
VeryLongInt& VeryLongInt::operator++() {
	*this += 1;
	return *this;
}

//重载 后++
VeryLongInt VeryLongInt::operator++(int) {
	VeryLongInt vli = *this;
	*this += 1;
	return vli;
}

//重载 前--
VeryLongInt& VeryLongInt::operator--() {
	*this -= 1;
	return *this;
}

//重载 后--
VeryLongInt VeryLongInt::operator--(int) {
	VeryLongInt vli = *this;
	*this -= 1;
	return vli;
}

//获得符号
char VeryLongInt::get_symbol() {
	return symbol == 0 ? '+' : '-';
}

//八进制输出
void VeryLongInt::print_eight(int num) {
	string format = "";
	VeryLongInt ask(num);
	VeryLongInt origin = *this;
	origin.symbol = 0;
	VeryLongInt i;
	while (origin >= ask) {
		i = origin % ask;
		format = i.number + format;
		origin = origin / ask;
	}
	format = origin.number + format;

	int len = format.size();
	int excess = len % 4;
	int n = 1;
	if(number != "0") cout << sym_char[symbol];
	while (n <= len) {
		cout << format[n - 1];
		if ((len - n) % 4 == 0 && (len - n)) cout << ",";
		n++;
	}
	cout << endl;
}

//十六进制输出
void VeryLongInt::print_sixteen(int num) {
	string format = "";
	VeryLongInt ask(num);
	VeryLongInt origin = *this;
	origin.symbol = 0;
	VeryLongInt i;
	int last = 0;
	char c_last = '0';
	while (origin >= ask) {
		i = origin % ask;
		sscanf(i.number.c_str(), "%d", &last);
		if (last < 10) c_last = '0' + last;
		else c_last = 55 + last;
		format = c_last + format;
		origin = origin / ask;
	}
	sscanf(origin.number.c_str(), "%d", &last);
	if (last < 10) c_last = '0' + last;
	else c_last = 55 + last;
	format = c_last + format;

	int len = format.size();
	int excess = len % 4;
	int n = 1;
	if (number != "0") cout << sym_char[symbol];
	while (n <= len) {
		cout << format[n - 1];
		if ((len - n) % 4 == 0 && (len - n)) cout << ",";
		n++;
	}
	cout << endl;
}

//自定义进制输出 会抛出异常const char*
void VeryLongInt::print_format(int format) {
	if (format == 10) cout << *this << endl;
	else if (format > 1 && format < 10) print_eight(format);
	else if (format > 10 && format < 37) print_sixteen(format);
	else {
		throw "错误!自定义进制输出仅支持二进制到三十六进制!";
	}
}

//重载取负
VeryLongInt VeryLongInt::operator-() {
	if (number == "0") return *this;
	VeryLongInt vli = *this;
	vli.symbol = 1 - symbol;
	return vli;
}

//获取今天的星期数
const char* get_week(int time) {
	switch (time) {
	case 0: return "星期日"; break;
	case 1: return "星期一"; break;
	case 2: return "星期二"; break;
	case 3: return "星期三"; break;
	case 4: return "星期四"; break;
	case 5: return "星期五"; break;
	case 6: return "星期六"; break;
	}
}

//打印菜单
void print_menu() {
	cout << "*-----------------------------------------------------------------------------------*" << endl;
	cout << "|                                    菜单                                           |" << endl;
	cout << "|  1. 默认构造                                                                      |" << endl;
	cout << "|  2. 最大最小值整型和八进制、十六进制                                              |" << endl;
	cout << "|  3. 字符串构造                                                                    |" << endl;
	cout << "|  4. 特殊值                                                                        |" << endl;
	cout << "|  5. 超大数和超小数                                                                |" << endl;
	cout << "|  6. 非法构造                                                                      |" << endl;
	cout << "|  7. 身份证和学号各项算法                                                          |" << endl;
	cout << "|  8. 93位和93位各项算法                                                            |" << endl;
	cout << "|  9. 除数为0                                                                       |" << endl;
	cout << "| 10. 加减乘法第二个数为0                                                           |" << endl;
	cout << "| 11. 重载前后++--                                                                  |" << endl;
	cout << "| 12. 赋值                                                                          |" << endl;
	cout << "| 13. 取负                                                                          |" << endl;
	cout << "| 14. 93位整数和整型各项算法                                                        |" << endl;
	cout << "| 15. 字符串构造的整数和整型各项算法                                                |" << endl;
	cout << "| 16. 字符串构造的整数和字符串各项算法                                              |" << endl;
	cout << "| 17. 获取整型长度                                                                  |" << endl;
	cout << "| 18. 自定义(2-36)进制输出                                                          |" << endl;
	cout << "| 19. 重载[]                                                                        |" << endl;
	cout << "| 20. fabs取绝对值                                                                  |" << endl;
	cout << "| 21. 退出                                                                          |" << endl;
	cout << "*-----------------------------------------------------------------------------------*" << endl;
	cout << " 请选择(1 - 21): ";
}