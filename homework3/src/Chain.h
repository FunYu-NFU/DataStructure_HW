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
	ChainNode() :link(nullptr), data() {}
	ChainNode(const T& Data) :data(Data), link(nullptr) {}
	ChainNode(const T& Data, ChainNode<T>* Link) :data(Data), link(Link) {}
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
		while (p != b.head) {
			InsertBack(p->data);
			p = p->link;
		}
	}
	Chain& operator=(const Chain<T>& b) {  //複製賦值運算子
		if (this == &b) return *this;  //如果是x = x的話回傳x以免進入下面的clear()
		Clear();
		ChainNode<T>* p = b.head->link;
		while (p != b.head) {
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
