# 41443145

## 作業三

## 解題說明

本題要求實作泛型節點`ChainNode<T>`、有頭節點的環狀鏈結串列`Chain<T>`、迭代器`ChainIterator<T>`與多項式類別 `Polynomial<T>`。<br>
多項式類別需做出輸入輸出運算子多載、加、減、乘以及代入 $X$ 求值等功能，並透過加分項的`Available Lists`實現 $O(1)$ 時間的節點回收及重複利用。

### 解題策略

1. 設計串列節點`ChainNode<T>`，儲存單項的資料與下一個節點的指標。
2. 設計迭代器`ChainIterator<T>`，讓串列能夠有方便的索引工具來移動、存取資料、比對結束位置。
3. 建立有頭節點的環狀連結串列`Chain<T>`，以不存資料的頭節點`head`讓串列頭尾相連，與維護`last`指標做出 $O(1)$ 時間的尾端插入與整串清空功能，並建立複製、複製賦值運算子方便後續多項式類別運算與物件回傳。
4. 建構多項式類別`Polynomial<T>`與運算功能，將係數與指數放入`Term`結構後放入節點之`data`成員，新增項式函式使用指數大到小排序，不存零係數規則，加減法函式透過雙迭代器遍歷比較再放入，乘法函式使用雙層迴圈走訪所有項，求值函式則透過迴圈連乘。
5. 加入靜態的串列成員`av`用作可用串列，省去`Chain`中反覆使用`new`、`delete`節點所花費的時間成本。

## 程式實作

本次作業把串列類別、多項式類別分開成兩個標頭，主程式`.cpp`只留下測資功能:

### 1. 連結串列與迭代器標頭 ([Chain.h](./src/Chain.h)):
```cpp
#pragma once
template<class T>class Chain;

template<class T> class ChainIterator;

template<class T> class ChainNode //********節點類別
{
	friend class Chain<T>;
	friend class ChainIterator<T>;
private:
	T data;
	ChainNode<T>* link;
public:
	ChainNode():link(nullptr), data() {}
	ChainNode(const T& Data):data(Data), link(nullptr) {}
	ChainNode(const T& Data, ChainNode<T>* Link):data(Data), link(Link) {}
};

template<class T>class ChainIterator {  //*********迭代器類別
	friend class Chain<T>;
private:
	ChainNode<T>* current;
public:
	ChainIterator(ChainNode<T>* node = nullptr) { current = node; }
	T& operator*() const {  //解引用運算子
		return current->data;
	}
	T* operator->() const {  //成員存取運算子
		return &(current->data);
	}
	ChainIterator& operator++() {  //前加運算子
		current = current->link;
		return *this;
	}
	ChainIterator operator++(int) {  //後加運算子
		ChainIterator<T> old = *this;
		current = current->link;
		return old;
	}
	bool operator!=(const ChainIterator<T>& right) const {  //不相等運算子
		return current != right.current;
	}
	bool operator==(const ChainIterator<T>& right) const {  //相等運算子
		return current == right.current;
	}
};

template<class T> class Chain {  //********連結串列類別
private:
	ChainNode<T>* head;
	ChainNode<T>* last;
	static ChainNode<T>* av;  //可用串列
	static ChainNode<T>* GetNode(const T& data = T(), ChainNode<T>* link = nullptr) { //向可用串列取得一個節點
		ChainNode<T>* node;
		if (av != nullptr) {
			node = av;
			av = av->link;
			node->data = data;
			node->link = link;
		}
		else node = new ChainNode<T>(data, link);  //如果可用串列空的話才new一個
		return node;
	}
	static void RetNode(ChainNode<T>* node) {  //把不要的節點放到可用串列
		if (node == nullptr) return;
		node->link = av;
		av = node;
	}
public:
	typedef ChainIterator<T> iterator;
	Chain() {  //建構子，建立頭節點並指向自己
		head = GetNode();
		last = head->link = head; 
	}
	~Chain() {  //解構子
		Clear();
		RetNode(head);
		head = nullptr;
		last = nullptr;
	}
	Chain(const Chain<T>& b) {  //複製建構子
		head = GetNode();
		head->link = head;
		last = head;
		ChainNode<T>* p = b.head->link;
		while(p != b.head) {
			InsertBack(p->data);
			p = p->link;
		}
	}
	Chain& operator=(const Chain<T>& b) {  //複製賦值運算子
		if (this == &b) return *this;  //如果是x = x的話回傳x以免進入下面的clear()
		Clear();
		ChainNode<T>* p = b.head->link;
		while(p != b.head) {
			InsertBack(p->data);
			p = p->link;
		}
		return *this;
	}
	iterator Begin() const { return head->link; }  //回傳串列第一位有效的位置
	iterator End() const { return head; }  //回傳頭節點讓iterator != Chain.End()可以把last節點也走過一遍
	bool IsEmpty() const { return head->link == head; }  //判斷串列為空
	void InsertBack(const T& data) { //尾端插入
		ChainNode<T>* newN = GetNode(data, head);
		last = last->link = newN;
	}
	void Insert(const T& data, iterator pos) {  //指定位置插入
		if (pos.current == nullptr) throw"Invalid iterator";
		if (pos.current == head) {
			InsertBack(data);
			return;
		}
		ChainNode<T>* prev = head;
		while (prev->link != pos.current) {
			prev = prev->link;
			if (prev == head) throw "Iterator does not belong to this chain";
		}
		prev->link = GetNode(data, pos.current);
	}
	void Delete(int ind) {  //刪除指定索引
		if (ind < 0) throw "Out of range";
		if (IsEmpty()) throw "Empty chain";
		ChainNode<T>* bef = head;
		for (int i = 0; i < ind; i++) {
			bef = bef->link;
			if (bef->link == head) throw "Out of range";
		}
		ChainNode<T>* del = bef->link;
		bef->link = del->link;
		if (del == last) last = bef;
		RetNode(del);
	}
	void Clear() {  //清空串列，整串放入av
		if (!IsEmpty()) {
			last->link = av;
			av = head->link;
			head->link = head;
			last = head;
		}
	}
};

template<class T>
ChainNode<T>* Chain<T>::av = nullptr; //初始化靜態成員
```

### 2.  多項式類別 ([Polynomial.h](./src/Polynomial.h)):

```cpp
#pragma once
#include <iostream>
#include "Chain.h"  

template<class T>struct Term {  //********單項資料成員結構
	T coef;
	int exp;
	Term(): exp(-1), coef() {}  //頭節點的exp用-1來當作邊界判斷
	Term(const T& Coef, int Exp): coef(Coef), exp(Exp) {}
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
```

### 3.  主程式與操作選單 ([Hw3.cpp](./src/Hw3.cpp)):

```cpp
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
```

## 效能分析

* 設串列或傳入物件的節點（非零項）數量為 $n$；多項式 $A$ 與 $B$ 的項數分別為 $m$ 與 $n$。
* 設使用者重新輸入時的輸入項數為 $k$，多項式的最高次方為 $E$（ $E_A, E_B$ 分別代表 $A, B$ 的最高次方）。

1. 時間複雜度: 
    * (1) `ChainNode<T>`:
        * 無參數建構子`ChainNode()`: $O(1)$
        * 單資料建構子`ChainNode(const T& Data)`: $O(1)$
        * 完整建構子 `ChainNode(const T& Data, ChainNode<T>* Link)`: $O(1)$
    * (2) `ChainIterator<T>`:
        * 建構子`ChainIterator(ChainNode<T>* node = nullptr)`: $O(1)$
		* 解引用運算子`operator*()`: $O(1)$
		* 成員存取運算子`operator->()`: $O(1)$
		* 前加運算子`operator++()`: $O(1)$
		* 後加運算子`operator++(int)`: $O(1)$
		* 不相等運算子`operator!=(const ChainIterator<T>& right)`: $O(1)$
		* 相等運算子`operator==(const ChainIterator<T>& right)`: $O(1)$
	* (3) `Chain<T>`:
		* 內部配置`GetNode(const T& data = T(), ChainNode<T>* link = nullptr)`: $O(1)$
		* 內部回收`RetNode(ChainNode<T>* node)`: $O(1)$
		* 預設建構子`Chain()`: $O(1)$
		* 解構子 `~Chain()`: $O(1)$
		* 複製建構子`Chain(const Chain<T>& b)`: $O(n)$
		* 複製賦值運算子`operator=(const Chain<T>& b)`: $O(n)$
		* 回傳起點位址`Begin()`: $O(1)$
		* 回傳終點位址`End()`: $O(1)$
		* 判斷串列為空`IsEmpty()`: $O(1)$
		* 尾端插入 `InsertBack(const T& data)`: $O(1)$
		* 指定位置插入 `Insert(const T& data, iterator pos)`: $O(n)$
		* 指定索引刪除 `Delete(int ind)`: $O(n)$
		* 清空串列 `Clear()`: $O(1)$
	* (4) `Polynomial<T>`:
		* 預設建構子`Polynomial()`: $O(1)$
		* 預設解構子: $O(1)$ (呼叫`~Chain`)
		* 預設複製建構子: $O(n)$ or $O(m)$ (呼叫`Chain(const Chain<T>& b)`)
		* 預設複製賦值運算子: $O(n)$ or $O(m)$ (呼叫`operator=(const Chain<T>& b)`)
		* 新增與合併項目`InsertTerm(const T& coef, int exp)`: $O(m)$
		* 多項式加法`operator+(const Polynomial<T>& b)`: $O(m + n)$
		* 多項式減法`operator-(const Polynomial<T>& b)`: $O(m + n)$
		* 多項式乘法`operator*(const Polynomial<T>& b)`: $O(m^2 \cdot n^2)$
		* 代入求值`Eval(const T& val)`: $O(m \cdot E)$
		* 輸入運算子`operator>>(std::istream& is, Polynomial<T>& x)`: $O(k^2)$
		* 輸出運算子`operator<<(std::ostream& os, const Polynomial<T>& x)`: $O(m)$
	* (5) 主程式選單操作`Hw3.cpp`:
		* 初始輸入 $A$ 、 $B$: $O(m^2 + n^2)$
		* `1. A + B`: $O(m + n)$
		* `2. A - B`: $O(m + n)$
		* `3. A * B`: $O(m^2 \cdot n^2)$
		* `4. 求A(X)`: $O(m \cdot E_A)$
		* `5. 求B(X)`: $O(n \cdot E_B)$
		* `6. 顯示 A 多項式`: $O(m)$
		* `7. 顯示 B 多項式`: $O(n)$
		* `8. 重新輸入A多項式`: $O(k^2)$
		* `9. 重新輸入B多項式`: $O(k^2)$
		* `0. 結束程式`: $O(1)$

2. 空間複雜度:
	* (1) `ChainNode<T>`:
        * 無參數建構子`ChainNode()`: $O(1)$
        * 單資料建構子`ChainNode(const T& Data)`: $O(1)$
        * 完整建構子 `ChainNode(const T& Data, ChainNode<T>* Link)`: $O(1)$
    * (2) `ChainIterator<T>`:
        * 建構子`ChainIterator(ChainNode<T>* node = nullptr)`: $O(1)$
		* 解引用運算子`operator*()`: $O(1)$
		* 成員存取運算子`operator->()`: $O(1)$
		* 前加運算子`operator++()`: $O(1)$
		* 後加運算子`operator++(int)`: $O(1)$
		* 不相等運算子`operator!=(const ChainIterator<T>& right)`: $O(1)$
		* 相等運算子`operator==(const ChainIterator<T>& right)`: $O(1)$
	* (3) `Chain<T>`:
		* 內部配置`GetNode(const T& data = T(), ChainNode<T>* link = nullptr)`: $O(1)$
		* 內部回收`RetNode(ChainNode<T>* node)`: $O(1)$
		* 預設建構子`Chain()`: $O(1)$
		* 解構子 `~Chain()`: $O(1)$
		* 複製建構子`Chain(const Chain<T>& b)`: $O(n)$
		* 複製賦值運算子`operator=(const Chain<T>& b)`: $O(n)$
		* 回傳起點位址`Begin()`: $O(1)$
		* 回傳終點位址`End()`: $O(1)$
		* 判斷串列為空`IsEmpty()`: $O(1)$
		* 尾端插入 `InsertBack(const T& data)`: $O(1)$
		* 指定位置插入 `Insert(const T& data, iterator pos)`: $O(1)$
		* 指定索引刪除 `Delete(int ind)`: $O(1)$
		* 清空串列 `Clear()`: $O(1)$
	* (4) `Polynomial<T>`:
		* 預設建構子`Polynomial()`: $O(1)$
		* 預設解構子: $O(1)$ (呼叫`~Chain`)
		* 預設複製建構子: $O(n)$ or $O(m)$ (呼叫`Chain(const Chain<T>& b)`)
		* 預設複製賦值運算子: $O(n)$ or $O(m)$ (呼叫`operator=(const Chain<T>& b)`)
		* 新增與合併項目`InsertTerm(const T& coef, int exp)`: $O(1)$
		* 多項式加法`operator+(const Polynomial<T>& b)`: $O(m + n)$
		* 多項式減法`operator-(const Polynomial<T>& b)`: $O(m + n)$
		* 多項式乘法`operator*(const Polynomial<T>& b)`: $O(m \cdot n)$
		* 代入求值`Eval(const T& val)`: $O(1)$
		* 輸入運算子`operator>>(std::istream& is, Polynomial<T>& x)`: $O(k)$
		* 輸出運算子`operator<<(std::ostream& os, const Polynomial<T>& x)`: $O(1)$
	* (5) 主程式選單操作`Hw3.cpp`:
		* 初始輸入 $A$ 、 $B$: $O(m + n)$
		* `1. A + B`: $O(m + n)$
		* `2. A - B`: $O(m + n)$
		* `3. A * B`: $O(m \cdot n)$
		* `4. 求A(X)`: $O(1)$
		* `5. 求B(X)`: $O(1)$
		* `6. 顯示 A 多項式`: $O(1)$
		* `7. 顯示 B 多項式`: $O(1)$
		* `8. 重新輸入A多項式`: $O(k)$
		* `9. 重新輸入B多項式`: $O(k)$
		* `0. 結束程式`: $O(1)$

* 整體程式時間複雜度: $O(m^2 \cdot n^2)$ (多項式乘法)
* 整體程式空間複雜度: $O(m \cdot n)$ (多項式乘法)


## 測試與驗證

### 測試案例

| 測試案例 | 輸入多項式A、B | 輸入操作 | 預期輸出 | 實際輸出 |
|--|--|--|--|--|
| 測試一 | $A =$ 5 1 0 -2 2 3 2 0 5 4 1 <br> $B =$ 3 -1 2 2 2 -1 2 | `6`(顯示 $A$ )<br>`7`(顯示 $B$ )<br>`1`($A + B$)<br>`3`($A \cdot B$)| $x^2 + 4x + 1$ <br> $0$ <br> $x^2 + 4x + 1$ <br> $0$ | $x^2 + 4x + 1$ <br> $0$ <br> $x^2 + 4x + 1$ <br> $0$ |
| 測試二 | $A =$ 3 2.5 3 -1 1 4 0 <br> $B =$ 3 -2.5 3 1 1 4 0 | `6`(顯示 $A$ )<br>`7`(顯示 $B$ )<br>`1`($A + B$)<br>`2`($A - B$)<br>`3`($A \cdot B$) | $2.5x^3 - x + 4$ <br> $-2.5x^3 + x + 4$ <br> $8$ <br> $5x^3 - 2x$ <br> $-6.25x^6 + 5x^4 - x^2 + 16$ | $2.5x^3 - x + 4$ <br> $-2.5x^3 + x + 4$ <br> $8$ <br> $5x^3 - 2x$ <br> $-6.25x^6 + 5x^4 - x^2 + 16$  |
| 測試三 | $A =$ 4 -1 3 1 2 -1 1 -5 0 <br> $B =$ 2 1 1 1 0 | `6`(顯示 $A$ )<br>`4 0`(求 $A(0)$ )<br>`4 2`(求 $A(2)$ )<br>`5 -1`(求 $B(-1)$ ) | $-x^3 + x^2 - x - 5$ <br> $A(0) = -5$ <br> $A(2) = -11$ <br> $B(-1) = 0$ | $-x^3 + x^2 - x - 5$ <br> $A(0) = -5$ <br> $A(2) = -11$ <br> $B(-1) = 0$ |
| 測試四 | $A =$ 2 3 5 1 0 <br> $B =$ 3 2 4 -5 2 -1 0 | `1`($A + B$)<br>`2`($A - B$)<br>`3`($A \cdot B$) | $3x^5 + 2x^4 - 5x^2$ <br> $3x^5 - 2x^4 + 5x^2 + 2$ <br> $6x^9 - 15x^7 - 3x^5 + 2x^4 - 5x^2 - 1$ | $3x^5 + 2x^4 - 5x^2$ <br> $3x^5 - 2x^4 + 5x^2 + 2$ <br> $6x^9 - 15x^7 - 3x^5 + 2x^4 - 5x^2 - 1$ |

### 編譯與執行指令

```shell
$ g++ -std=c++17 src/Hw3.cpp -o Hw3
$ ./Hw3

A多項式(項數->項式) = 3 2.5 3 -1 1 4 0
B多項式(項數->項式) = 3 -2.5 3 1 1 4 0
======== Linked List Polynomial ========
1. A + B
2. A - B
3. A * B
4. 求A(X)
5. 求B(X)
6. 顯示A多項式
7. 顯示B多項式
8. 重新輸入A多項式
9. 重新輸入B多項式
0. 結束程式
請輸入操作: 3

A * B = -6.25x^6 + 5x^4 - x^2 + 16
======== Linked List Polynomial ========
1. A + B
2. A - B
3. A * B
4. 求A(X)
5. 求B(X)
6. 顯示A多項式
7. 顯示B多項式
8. 重新輸入A多項式
9. 重新輸入B多項式
0. 結束程式
請輸入操作: 4

請輸入X的值 = 2
A(2) = 22
```

### 結論

1. 成功實作`ChainNode`、`ChainIterator`、`Chain`、`Polynomial`等類別，並完成多項式建立、加減乘代值、輸入輸出的要求功能。
2. 測試案例包含亂序輸入能降冪排列，同次項合併或歸零刪除，浮點係數計算無誤差等，輸出皆符合正確的數學預期。
3. 透過靜態`Available Lists`機制達成 $O(1)$ 節點回收與重複利用


## 申論及開發報告

### 心得報告
1. 作業二使用陣列實作多項式運算，雖然直接用索引很方便寫起來比較直觀，但空間不足需要重新`new`一個陣列還要把舊資料都搬到新陣列裡，排序、插入時也要移動大量元素，本次作業使用有頭節點的環狀連結串列，只要維護`head`、`last`指標，搭配可用串列`av`，讓清空串列與解構子都能只用修改指標指向 $O(1)$ 的時間就能回收整條串列，以空間換時間免去反覆配置釋放的時間開銷。

2. 在最初打程式時直接把`coef`和`exp`定義在`ChainNode`裡，後來發現在做迭代器的解參考運算子時一次只能回傳一個`T&`物件，改將係數指數統一放在結構`Term`並存入`ChainNode<Term<T>>`的`data`成員後，一個節點依舊保有`[ (coef | exp) | link]`的結構，並在後續的`Polynomial`類別能夠自由以`Polynomial<int>`或`Polynomial<float>`做切換係數型態。(指數固定為`int`)

3. 這次作業的多項式乘法直接用雙層迴圈( $O(m \cdot n)$ )並呼叫`InsertTerm`(隨結果串列成長至最多 $m \cdot n$ 項，每次最壞需 $O(m \cdot n)$ )，寫法精簡直觀且能自動處理降冪排序與同次項抵銷，但其最壞時間為 $O(m^2 \cdot n^2)$ ，若未來要處理上萬項的多項式，可以用作業二的乘法函式邏輯，把時間降至 $O(m^2 \cdot n)$ ，或是設計更有效率的算法。

4. 實作過程與開發經驗: 
	* 因為作業三要求的是環狀串列，而非一般以`nullptr`結尾的單向串列，寫程式時思維還停留在單向串列的階段，判斷越界還是習慣用`== nullptr`，但是在有頭節點的環狀串列中不應該存在有節點的`link`是`nullptr`，`End()`回傳的位址也應該是`head`非`last`，以免最後一筆資料被略過，花了不少心力才從單向轉變成環狀的判斷思維。
	* 本次類別設計又涉及到動態配置記憶體與深層拷貝，因此不能沒有自訂解構子、複製建構子、複製賦值運算子三大金剛，以免發生淺拷貝與重複釋放記憶體的嚴重錯誤，另外在寫`Eval()`時也留意到不能回傳區域變數的參考`T&`，必須用Pass by value傳值回傳，不然會用到已經過生命週期的變數的垃圾值。
