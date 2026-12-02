#include <iostream>
#include "Chain.h"
#include "Polynomial.h"

using namespace std;

int main() {
	Polynomial<double> a;
	Polynomial<double> b;
	cout << "A多項式(項數->項式) = ";
	cin >> a;
	cout << "B多項式(項數->項式) = ";
	cin >> b;
	while (true) {
		int n;
		cout << "======== Linked List Polynomial ========\n" << "1. A + B\n" << "2. A - B\n" << "3. A * B\n" << "4. 求A(X)\n"
			<< "5. 求B(X)\n" << "6. 顯示A多項式\n" << "7. 顯示B多項式\n" << "8. 重新輸入A多項式\n" << "9. 重新輸入B多項式\n" << "0. 結束程式\n" << "請輸入操作: ";
		cin >> n;
		switch (n) {
		case 1: {
			Polynomial<double>plus = a + b;
			cout << "\nA + B = " << plus << endl;
			break;
		}
		case 2: {
			Polynomial<double>diff = a - b;
			cout << "\nA - B = " << diff << endl;
			break;
		}
		case 3: {
			Polynomial<double>mult = a * b;
			cout << "\nA * B = " << mult << endl;
			break;
		}
		case 4: {
			double x;
			cout << "\n請輸入X的值 = ";
			cin >> x;
			cout << "A(" << x << ") = " << a.Eval(x) << endl;
			break;
		}
		case 5: {
			double x;
			cout << "\n請輸入X的值 = ";
			cin >> x;
			cout << "B(" << x << ") = " << b.Eval(x) << endl;
			break;
		}
		case 6: {
			cout << "\n多項式A = " << a << endl;
			break;
		}
		case 7: {
			cout << "\n多項式B = " << b << endl;
			break;
		}
		case 8: {
			Polynomial<double> tmpA;
			cout << "A多項式(項數->項式) = ";
			cin >> tmpA;
			a = tmpA;
			break;
		}
		case 9: {
			Polynomial<double> tmpB;
			cout << "B多項式(項數->項式) = ";
			cin >> tmpB;
			b = tmpB;
			break;
		}
		case 0: {
			return 0;
		}
		default: {
			cout << "請輸入有效的操作" << endl;
		}
		}
	}
}