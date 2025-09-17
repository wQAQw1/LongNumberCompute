#include <iostream>
#include "VeryLongInt.h"


//开发环境和运行环境: Visual Studio Community 2022 Preview      17.8.0 Preview 5.0
//输入限制: 错误输入将不会改变VeryLongInt实例的值
//输出说明: 输出正数和 0 时不会带有 + ,仅在输出负数时带符号 - 
//版权: 全部归纵乐与宴饮之神所有

using namespace std;

int main(){
    char big_time[100];
    char small_time[100];
    time_t t = time(0);
    tm* local_time = localtime(&t);
    int week_time = local_time->tm_wday;
    strftime(big_time, 100, "当前时间: %Y-%m-%d   ", local_time);
    strftime(small_time, 100, "   %H:%M:%S", local_time);
    int ask = 0;
    
    VeryLongInt x = 1;
    for (int i = 1; i <= 250; i++) {
        x = x*i;
    }
    cout << x << endl;
    cout << x.len();
}