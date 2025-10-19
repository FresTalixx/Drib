#include <iostream>
#include "Drib.h"

using namespace std;

int main() {

	// 1/3
	Drib a(1, 3);

	// 5_1/3
	Drib b(5, 1, 3);


	Drib res = a + b;
	// res = 6_2/3

	cout << "res = " << res << endl;

	cout << a << "<" << b << " : " << (a < b) << endl;
	cout << a << ">" << b << " : " << (a > b) << endl;
	cout << a << "==" << b << " : " << (a == b) << endl;
	cout << a << "!=" << b << " : " << (a != b) << endl;

	float f = (float)res;

	a += 0.5f;

	return 0;
}