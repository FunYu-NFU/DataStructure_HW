#pragma once
#include <iostream>
#include "Chain.h"  

template<class T>struct Term {  //********單項資料成員結構
	T coef;
	int exp;
	Term() : exp(-1), coef() {}  //頭節點的exp用-1來當作邊界判斷
	Term(const T& Coef, int Exp) : coef(Coef), exp(Exp) {}
};

template<class T>
class Polynomial {  //********多項式類別
private:
	Chain<Term<T>> poly;
public:
	Polynomial() {}
	void InsertTerm(const T& coef, int exp) {   //新增與合併項目
		if (coef == 0) return;
		int idx = 0;  //相同項合併要刪除時用的索引
		for (typename Chain<Term<T>>::iterator it = poly.Begin(); it != poly.End(); ++it, ++idx) {
			if (it->exp == exp) {
				T newCoef = it->coef + coef;
				if (newCoef != 0) it->coef = newCoef;
				else poly.Delete(idx);
				return;
			}
			if (it->exp < exp) {   //確保串列始終是指數降冪排序
				poly.Insert(Term<T>(coef, exp), it);
				return;
			}
		}
		poly.InsertBack(Term<T>(coef, exp));
	}
	Polynomial<T> operator+(const Polynomial<T>& b) const {  //多項式加法
		Polynomial<T> result;
		typename Chain<Term<T>>::iterator aPos = poly.Begin();
		typename Chain<Term<T>>::iterator bPos = b.poly.Begin();  //雙指標走訪所有項
		while (true) {
			if (aPos->exp == bPos->exp) {
				if (aPos->exp == -1) return result;  //兩邊同時回到頭節點，回傳
				T sum = aPos->coef + bPos->coef;
				if (sum != 0) result.poly.InsertBack(Term<T>(sum, aPos->exp));
				++aPos; ++bPos;
			}
			else if (aPos->exp < bPos->exp) {
				result.poly.InsertBack(*bPos);
				++bPos;
			}
			else {
				result.poly.InsertBack(*aPos);
				++aPos;
			}
		}
	}
	Polynomial<T> operator-(const Polynomial<T>& b) const {  //多項式減法
		Polynomial<T> negB;
		typename Chain<Term<T>>::iterator bPos = b.poly.Begin();
		while (bPos != b.poly.End()) {
			negB.poly.InsertBack(Term<T>(-(bPos->coef), bPos->exp));  //把B多項式的所有係數乘負號，A - B = A + (-B)
			bPos++;
		}
		return *this + negB;  //呼叫加法運算子
	}
	Polynomial<T> operator*(const Polynomial<T>& b) const {  //多項式乘法
		Polynomial<T> result;
		for (typename Chain<Term<T>>::iterator aPos = poly.Begin(); aPos != poly.End(); ++aPos) {
			for (typename Chain<Term<T>>::iterator bPos = b.poly.Begin(); bPos != b.poly.End(); ++bPos) {
				result.InsertTerm(aPos->coef * bPos->coef, aPos->exp + bPos->exp);  //係數相乘指數相加，後插入正確的位置
			}
		}
		return result;
	}
	T Eval(const T& val) const {  //代X求值
		T sum = T();
		for (typename Chain<Term<T>>::iterator it = poly.Begin(); it != poly.End(); ++it) {
			T power = 1;
			for (int i = 1; i <= it->exp; i++) power *= val;
			sum += it->coef * power;
		}
		return sum;
	}
	friend std::istream& operator>>(std::istream& is, Polynomial<T>& x) {  //********輸入串流運算子多載
		x.poly.Clear();
		int n;
		if (!(is >> n) || n <= 0) return is;
		for (int i = 1; i <= n; i++) {
			T c;
			int e;
			is >> c >> e;
			if (e < 0)throw"Invalid exp";
			x.InsertTerm(c, e);
		}
		return is;
	}
	friend std::ostream& operator<<(std::ostream& os, const Polynomial<T>& x) {  //********輸出串流運算子多載
		if (x.poly.IsEmpty()) {
			os << 0;
			return os;
		}

		bool isFirst = true;  //第一項旗標
		for (typename Chain<Term<T>>::iterator it = x.poly.Begin(); it != x.poly.End(); ++it) {
			T c = it->coef;
			int e = it->exp;
			if (isFirst) {  //第一項前面不加+號
				if (c < 0) {
					os << "-";
					c = -c;
				}
				isFirst = false;
			}
			else {
				if (c < 0) {
					os << " - ";
					c = -c;
				}
				else {
					os << " + ";
				}
			}
			if (e == 0 || c != 1) {
				os << c;
			}
			if (e == 1) {
				os << "x";
			}
			else if (e > 1) {
				os << "x^" << e;
			}
		}
		return os;
	}
};