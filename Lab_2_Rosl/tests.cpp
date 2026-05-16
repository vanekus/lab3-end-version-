#include "tests.h"
#include "DynamicArray.h"
#include "LinkedList.h"
#include "ArraySequence.h"
#include "ListSequence.h"
#include "Stack.h"
#include "Deque.h"
#include "Queue.h"
#include "Vector.h"
#include "Matrix.h"
#include <cmath>
#include <iostream>
#include <cassert>
#include <string>

void testDynamicArray() {
    std::cout << "Testing DynamicArray...\n";
    int arr[] = {1,2,3};
    DynamicArray<int> da(arr, 3);
    assert(da.Get(1) == 2);
    da.Set(1, 5);
    assert(da.Get(1) == 5);
    da.Resize(5);
    assert(da.GetSize() == 5);
    assert(da.Get(3) == 0);
    
    try {
        da.Get(5);
        assert(false);
    } catch (const IndexOutOfRange&) {}

    da.Resize(2);
    assert(da.GetSize() == 2);
    assert(da.Get(0) == 1);
    assert(da.Get(1) == 5);
    
    try {
        da.Get(2);
        assert(false);
    } catch (const IndexOutOfRange&) {}

    DynamicArray<int> da2(da);
    assert(da2.GetSize() == 2);
    assert(da2.Get(0) == 1);
    da.Set(0, 100);
    assert(da2.Get(0) == 1);

    DynamicArray<int> empty(0);
    assert(empty.GetSize() == 0);
    
    try {
        empty.Get(0);
        assert(false);
    } catch (const IndexOutOfRange&) {}
}

void testLinkedList() {
    std::cout << "Testing LinkedList...\n";
    int arr[] = {1,2,3};
    LinkedList<int> ll(arr, 3);
    assert(ll.GetFirst() == 1);
    assert(ll.GetLast() == 3);
    ll.Append(4);
    assert(ll.GetLength() == 4);
    assert(ll.GetLast() == 4);
    ll.Prepend(0);
    assert(ll.GetFirst() == 0);
    ll.InsertAt(99, 2);

    // Проверка порядка элементов
    assert(ll.Get(0) == 0);
    assert(ll.Get(1) == 1);
    assert(ll.Get(2) == 99);
    assert(ll.Get(3) == 2);
    assert(ll.Get(4) == 3);
    assert(ll.Get(5) == 4);

    LinkedList<int>* sub = ll.GetSubList(1, 3);
    assert(sub->GetLength() == 3);
    assert(sub->Get(0) == 1);
    assert(sub->Get(1) == 99);
    assert(sub->Get(2) == 2);
    delete sub;

    try {
        ll.Get(-1);
        assert(false);
    } catch (const IndexOutOfRange&) {}

    try {
        ll.Get(10);
        assert(false);
    } catch (const IndexOutOfRange&) {}

    try {
        ll.InsertAt(5, -1);
        assert(false);
    } catch (const IndexOutOfRange&) {}

    LinkedList<int> empty;
    
    try {
        empty.GetFirst();
        assert(false);
    } catch (const IndexOutOfRange&) {}

    try {
        empty.GetLast();
        assert(false);
    } catch (const IndexOutOfRange&) {}

    int a2[] = {10,20};
    LinkedList<int> ll2(a2,2);
    LinkedList<int>* concat = ll.Concat(&ll2);
    assert(concat->GetLength() == 8);
    assert(concat->Get(6) == 10);
    assert(concat->Get(7) == 20);
    delete concat;
}

void testMutableArraySequence() {
    std::cout << "Testing MutableArraySequence...\n";
    int arr[] = {1,2,3};
    MutableArraySequence<int> mas(arr,3);
    assert(mas.GetLength() == 3);
    mas.Append(4);
    assert(mas.GetLength() == 4);
    assert(mas.GetLast() == 4);
    mas.Prepend(0);
    assert(mas.GetFirst() == 0);
    mas.InsertAt(99, 2);

    // Порядок: [0,1,99,2,3,4]
    assert(mas.Get(0) == 0);
    assert(mas.Get(1) == 1);
    assert(mas.Get(2) == 99);
    assert(mas.Get(3) == 2);
    assert(mas.Get(4) == 3);
    assert(mas.Get(5) == 4);

    mas.Append(5)->Prepend(-1);
    assert(mas.GetFirst() == -1);
    assert(mas.GetLast() == 5);
    assert(mas.GetLength() == 8);
    
    Sequence<int>* sub = mas.GetSubsequence(2, 5);
    assert(sub->GetLength() == 4);
    assert(sub->Get(0) == 1);
    assert(sub->Get(1) == 99);
    assert(sub->Get(2) == 2);
    assert(sub->Get(3) == 3);
    delete sub;

    int arr2[] = {100,200};
    MutableArraySequence<int> mas2(arr2,2);
    mas.Concat(&mas2);
    assert(mas.GetLength() == 10);
    assert(mas.Get(8) == 100);
    assert(mas.Get(9) == 200);
}

void testImmutableArraySequence() {
    std::cout << "Testing ImmutableArraySequence...\n";
    int arr[] = {1,2,3};
    ImmutableArraySequence<int> ias(arr,3);
    assert(ias.GetLength() == 3);
    Sequence<int>* ias2 = ias.Append(4);
    assert(ias.GetLength() == 3);
    assert(ias2->GetLength() == 4);
    assert(ias2->GetLast() == 4);
    Sequence<int>* ias3 = ias2->Prepend(0);
    assert(ias2->GetLength() == 4);
    assert(ias3->GetLength() == 5);
    assert(ias3->GetFirst() == 0);
    Sequence<int>* ias4 = ias3->InsertAt(99,2);
    assert(ias4->Get(2) == 99);
    assert(ias4->GetLength() == 6);
    delete ias2;
    delete ias3;
    delete ias4;

    int arr2[] = {10,20};
    ImmutableArraySequence<int> ias5(arr2,2);
    Sequence<int>* concat = ias.Concat(&ias5);
    assert(concat->GetLength() == 5);
    assert(concat->Get(0) == 1);
    assert(concat->Get(1) == 2);
    assert(concat->Get(2) == 3);
    assert(concat->Get(3) == 10);
    assert(concat->Get(4) == 20);
    delete concat;
}

void testMutableListSequence() {
    std::cout << "Testing MutableListSequence...\n";
    int arr[] = {1,2,3};
    MutableListSequence<int> mls(arr,3);
    assert(mls.GetLength() == 3);
    mls.Append(4);
    assert(mls.GetLength() == 4);
    assert(mls.GetLast() == 4);
    mls.Prepend(0);
    assert(mls.GetFirst() == 0);
    mls.InsertAt(99, 2);

    assert(mls.Get(0) == 0);
    assert(mls.Get(1) == 1);
    assert(mls.Get(2) == 99);
    assert(mls.Get(3) == 2);
    assert(mls.Get(4) == 3);
    assert(mls.Get(5) == 4);

    mls.Append(5)->Prepend(-1);
    assert(mls.GetFirst() == -1);
    assert(mls.GetLast() == 5);
    assert(mls.GetLength() == 8);

    int arr2[] = {100,200};
    MutableListSequence<int> mls2(arr2,2);
    mls.Concat(&mls2);
    assert(mls.GetLength() == 10);
    assert(mls.Get(8) == 100);
    assert(mls.Get(9) == 200);
}

void testImmutableListSequence() {
    std::cout << "Testing ImmutableListSequence...\n";
    int arr[] = {1,2,3};
    ImmutableListSequence<int> ils(arr,3);
    assert(ils.GetLength() == 3);
    Sequence<int>* ils2 = ils.Append(4);
    assert(ils.GetLength() == 3);
    assert(ils2->GetLength() == 4);
    assert(ils2->GetLast() == 4);
    Sequence<int>* ils3 = ils2->Prepend(0);
    assert(ils2->GetLength() == 4);
    assert(ils3->GetLength() == 5);
    assert(ils3->GetFirst() == 0);
    Sequence<int>* ils4 = ils3->InsertAt(99,2);
    assert(ils4->Get(2) == 99);
    assert(ils4->GetLength() == 6);
    delete ils2;
    delete ils3;
    delete ils4;

    int arr2[] = {10,20};
    ImmutableListSequence<int> ils5(arr2,2);
    Sequence<int>* concat = ils.Concat(&ils5);
    assert(concat->GetLength() == 5);
    assert(concat->Get(0) == 1);
    assert(concat->Get(1) == 2);
    assert(concat->Get(2) == 3);
    assert(concat->Get(3) == 10);
    assert(concat->Get(4) == 20);
    delete concat;
}

void testPolymorphism() {
    std::cout << "Testing polymorphism via Sequence*...\n";
    int arr[] = {1,2,3};
    Sequence<int>* seq = new MutableArraySequence<int>(arr,3);
    seq->Append(4);
    assert(seq->GetLength() == 4);
    assert(seq->GetLast() == 4);
    delete seq;

    seq = new ImmutableArraySequence<int>(arr,3);
    Sequence<int>* newSeq = seq->Append(4);
    assert(seq->GetLength() == 3);
    assert(newSeq->GetLength() == 4);
    delete seq;
    delete newSeq;

    seq = new MutableListSequence<int>(arr,3);
    seq->Append(4);
    assert(seq->GetLength() == 4);
    delete seq;

    seq = new ImmutableListSequence<int>(arr,3);
    newSeq = seq->Append(4);
    assert(seq->GetLength() == 3);
    assert(newSeq->GetLength() == 4);
    delete seq;
    delete newSeq;
}

void testStack() {
    std::cout << "Testing Stack (LinkedList based)...\n";

    // Базовые операции
    Stack<int> s(new MutableListSequence<int>());
    assert(s.IsEmpty());
    s.Push(10);
    assert(s.Top() == 10);
    s.Push(20);
    assert(s.Top() == 20);
    assert(s.Pop() == 20);
    assert(s.Top() == 10);
    assert(s.Size() == 1);

    // Map
    Stack<int> s1(new MutableListSequence<int>());
    s1.Push(1); s1.Push(2); s1.Push(3);
    auto doubled = s1.Map([](int x) { return x * 2; });
    assert(doubled.Size() == 3);
    assert(doubled.Pop() == 6);
    assert(doubled.Pop() == 4);
    assert(doubled.Pop() == 2);

    // Where
    Stack<int> s2(new MutableListSequence<int>());
    s2.Push(1); s2.Push(2); s2.Push(3); s2.Push(4);
    auto evens = s2.Where([](int x) { return x % 2 == 0; });
    assert(evens.Size() == 2);
    assert(evens.Pop() == 4);
    assert(evens.Pop() == 2);

    // Reduce
    Stack<int> s3(new MutableListSequence<int>());
    s3.Push(5); s3.Push(10); s3.Push(15);
    int sum = s3.Reduce(0, [](int acc, int x) { return acc + x; });
    assert(sum == 30);

    // Concat
    Stack<int> a(new MutableListSequence<int>());
    a.Push(1); a.Push(2);
    Stack<int> b(new MutableListSequence<int>());
    b.Push(3); b.Push(4);
    auto ab = a.Concat(b);
    assert(ab.Size() == 4);
    assert(ab.Pop() == 4);
    assert(ab.Pop() == 3);
    assert(ab.Pop() == 2);
    assert(ab.Pop() == 1);

    // GetSubsequence
    Stack<int> seq(new MutableListSequence<int>());
    seq.Push(10); seq.Push(20); seq.Push(30); seq.Push(40);
    auto sub = seq.GetSubsequence(1, 2);
    assert(sub.Size() == 2);
    assert(sub.Pop() == 30);
    assert(sub.Pop() == 20);

    // ContainsSubsequence
    Stack<int> big(new MutableListSequence<int>());
    big.Push(1); big.Push(2); big.Push(3); big.Push(4);
    Stack<int> sub1(new MutableListSequence<int>());
    sub1.Push(2); sub1.Push(3);
    assert(big.ContainsSubsequence(sub1));
    Stack<int> sub2(new MutableListSequence<int>());
    sub2.Push(3); sub2.Push(5);
    assert(!big.ContainsSubsequence(sub2));

    std::cout << "Stack tests passed!\n";
}

void testDeque() {
    std::cout << "Testing Deque (LinkedList based)...\n";

    // 1. Базовые операции
    Deque<int> d(new MutableListSequence<int>());
    assert(d.IsEmpty());
    d.PushBack(10);
    assert(d.Back() == 10);
    d.PushFront(5);
    assert(d.Front() == 5);
    assert(d.Size() == 2);

    assert(d.PopFront() == 5);
    assert(d.Front() == 10);
    assert(d.PopBack() == 10);
    assert(d.IsEmpty());

    // 2. Map
    Deque<int> d1(new MutableListSequence<int>());
    d1.PushBack(1); d1.PushBack(2); d1.PushBack(3);
    auto doubled = d1.Map([](int x) { return x * 2; });
    assert(doubled.Size() == 3);
    assert(doubled.PopFront() == 2);
    assert(doubled.PopFront() == 4);
    assert(doubled.PopFront() == 6);

    // 3. Where
    Deque<int> d2(new MutableListSequence<int>());
    d2.PushBack(1); d2.PushBack(2); d2.PushBack(3); d2.PushBack(4);
    auto evens = d2.Where([](int x) { return x % 2 == 0; });
    assert(evens.Size() == 2);
    assert(evens.PopFront() == 2);
    assert(evens.PopFront() == 4);

    // 4. Reduce
    Deque<int> d3(new MutableListSequence<int>());
    d3.PushBack(5); d3.PushBack(10); d3.PushBack(15);
    int sum = d3.Reduce(0, [](int acc, int x) { return acc + x; });
    assert(sum == 30);

    // 5. Concat
    Deque<int> a(new MutableListSequence<int>());
    a.PushBack(1); a.PushBack(2);
    Deque<int> b(new MutableListSequence<int>());
    b.PushBack(3); b.PushBack(4);
    auto cat = a.Concat(b);
    assert(cat.Size() == 4);
    assert(cat.PopFront() == 1);
    assert(cat.PopFront() == 2);
    assert(cat.PopFront() == 3);
    assert(cat.PopFront() == 4);

    // 6. GetSubsequence
    Deque<int> seq(new MutableListSequence<int>());
    seq.PushBack(10); seq.PushBack(20); seq.PushBack(30); seq.PushBack(40);
    auto sub = seq.GetSubsequence(1, 2);
    assert(sub.PopFront() == 20);
    assert(sub.PopFront() == 30);

    // 7. ContainsSubsequence
    Deque<int> big(new MutableListSequence<int>());
    big.PushBack(1); big.PushBack(2); big.PushBack(3); big.PushBack(4);
    Deque<int> sub1(new MutableListSequence<int>());
    sub1.PushBack(2); sub1.PushBack(3);
    assert(big.ContainsSubsequence(sub1));
    Deque<int> sub2(new MutableListSequence<int>());
    sub2.PushBack(3); sub2.PushBack(5);
    assert(!big.ContainsSubsequence(sub2));

    // 8. Sort
    Deque<int> unsorted(new MutableListSequence<int>());
    unsorted.PushBack(3); unsorted.PushBack(1); unsorted.PushBack(2);
    auto sorted = unsorted.Sort();
    assert(sorted.PopFront() == 1);
    assert(sorted.PopFront() == 2);
    assert(sorted.PopFront() == 3);

    // 9. Merge
    Deque<int> sorted1(new MutableListSequence<int>());
    sorted1.PushBack(1); sorted1.PushBack(3); sorted1.PushBack(5);
    Deque<int> sorted2(new MutableListSequence<int>());
    sorted2.PushBack(2); sorted2.PushBack(4); sorted2.PushBack(6);
    auto merged = sorted1.Merge(sorted2);
    assert(merged.Size() == 6);
    assert(merged.PopFront() == 1);
    assert(merged.PopFront() == 2);
    assert(merged.PopFront() == 3);
    assert(merged.PopFront() == 4);
    assert(merged.PopFront() == 5);
    assert(merged.PopFront() == 6);

    std::cout << "Deque tests passed!\n";
}

void testQueue() {
    std::cout << "Testing Queue (LinkedList based)...\n";

    // Базовые операции
    Queue<int> q(new MutableListSequence<int>());
    assert(q.IsEmpty());
    q.Enqueue(10);
    assert(q.Front() == 10);
    q.Enqueue(20);
    assert(q.Size() == 2);
    assert(q.Dequeue() == 10);
    assert(q.Front() == 20);
    assert(q.Dequeue() == 20);
    assert(q.IsEmpty());

    // Map
    Queue<int> q1(new MutableListSequence<int>());
    q1.Enqueue(1); q1.Enqueue(2); q1.Enqueue(3);
    auto doubled = q1.Map([](int x) { return x * 2; });
    assert(doubled.Dequeue() == 2);
    assert(doubled.Dequeue() == 4);
    assert(doubled.Dequeue() == 6);

    // Where
    Queue<int> q2(new MutableListSequence<int>());
    q2.Enqueue(1); q2.Enqueue(2); q2.Enqueue(3); q2.Enqueue(4);
    auto evens = q2.Where([](int x) { return x % 2 == 0; });
    assert(evens.Dequeue() == 2);
    assert(evens.Dequeue() == 4);

    // Reduce
    Queue<int> q3(new MutableListSequence<int>());
    q3.Enqueue(5); q3.Enqueue(10); q3.Enqueue(15);
    int sum = q3.Reduce(0, [](int acc, int x) { return acc + x; });
    assert(sum == 30);

    // Concat
    Queue<int> a(new MutableListSequence<int>());
    a.Enqueue(1); a.Enqueue(2);
    Queue<int> b(new MutableListSequence<int>());
    b.Enqueue(3); b.Enqueue(4);
    auto ab = a.Concat(b);
    assert(ab.Dequeue() == 1);
    assert(ab.Dequeue() == 2);
    assert(ab.Dequeue() == 3);
    assert(ab.Dequeue() == 4);

    // GetSubsequence
    Queue<int> seq(new MutableListSequence<int>());
    seq.Enqueue(10); seq.Enqueue(20); seq.Enqueue(30); seq.Enqueue(40);
    auto sub = seq.GetSubsequence(1, 2);
    assert(sub.Dequeue() == 20);
    assert(sub.Dequeue() == 30);

    // ContainsSubsequence
    Queue<int> big(new MutableListSequence<int>());
    big.Enqueue(1); big.Enqueue(2); big.Enqueue(3); big.Enqueue(4);
    Queue<int> sub1(new MutableListSequence<int>());
    sub1.Enqueue(2); sub1.Enqueue(3);
    assert(big.ContainsSubsequence(sub1));
    Queue<int> sub2(new MutableListSequence<int>());
    sub2.Enqueue(3); sub2.Enqueue(5);
    assert(!big.ContainsSubsequence(sub2));

    // Zip
    Queue<int> zip1(new MutableListSequence<int>());
    zip1.Enqueue(1); zip1.Enqueue(3); zip1.Enqueue(5);
    Queue<int> zip2(new MutableListSequence<int>());
    zip2.Enqueue(2); zip2.Enqueue(4);
    auto zipped = zip1.Zip(zip2);
    assert(zipped.Dequeue() == 1);
    assert(zipped.Dequeue() == 2);
    assert(zipped.Dequeue() == 3);
    assert(zipped.Dequeue() == 4);
    assert(zipped.Dequeue() == 5);

    // Split
    Queue<int> splitSrc(new MutableListSequence<int>());
    splitSrc.Enqueue(1); splitSrc.Enqueue(2); splitSrc.Enqueue(3); splitSrc.Enqueue(4);
    auto [evensSplit, oddsSplit] = splitSrc.Split([](int x) { return x % 2 == 0; });
    assert(evensSplit.Dequeue() == 2);
    assert(evensSplit.Dequeue() == 4);
    assert(evensSplit.IsEmpty());
    assert(oddsSplit.Dequeue() == 1);
    assert(oddsSplit.Dequeue() == 3);
    assert(oddsSplit.IsEmpty());

    std::cout << "Queue tests passed!\n";
}

void testVector() {
    std::cout << "Testing Vector...\n";

    // Создание и запись
    Vector<int> v(3);
    v[0] = 1; v[1] = 2; v[2] = 3;
    assert(v[0] == 1);
    assert(v[1] == 2);
    assert(v[2] == 3);
    assert(v.Size() == 3);

    // Сложение
    Vector<int> w(3);
    w[0] = 4; w[1] = 5; w[2] = 6;
    auto sum = v + w;
    assert(sum[0] == 5);
    assert(sum[1] == 7);
    assert(sum[2] == 9);

    // Умножение на скаляр
    auto scaled = v * 10;
    assert(scaled[0] == 10);
    assert(scaled[1] == 20);
    assert(scaled[2] == 30);

    // Скалярное произведение
    int dot = v.dot(w);
    assert(dot == 1*4 + 2*5 + 3*6); // 4+10+18 = 32

    // Норма
    double norm = v.norm();
    assert(std::abs(norm - std::sqrt(14.0)) < 1e-9); // 1+4+9 = 14

    // Исключение при сложении разных размерностей
    Vector<int> u(2);
    try {
        v + u;
        assert(false); // не должно произойти
    } catch (const std::invalid_argument&) {
        // ожидаемо
    }

    std::cout << "Vector tests passed!\n";
}

void testMatrix() {
    std::cout << "Testing Matrix (flat array)...\n";

    // Создание и доступ
    Matrix<int> m(3, 2);   // 3 строки, 2 столбца
    assert(m.Rows() == 3 && m.Cols() == 2);
    m.At(0,0) = 1; m.At(0,1) = 2;
    m.At(1,0) = 3; m.At(1,1) = 4;
    m.At(2,0) = 5; m.At(2,1) = 6;

    // Сложение
    auto sum = m + m;
    assert(sum.At(0,0) == 2);
    assert(sum.At(2,1) == 12);

    // Умножение на скаляр
    auto scaled = m * 10;
    assert(scaled.At(0,0) == 10);

    // Умножение матриц
    Matrix<int> n(2, 3);
    n.At(0,0)=1; n.At(0,1)=2; n.At(0,2)=3;
    n.At(1,0)=4; n.At(1,1)=5; n.At(1,2)=6;
    auto mult = m * n;   // (3x2) * (2x3) = (3x3)
    assert(mult.Rows() == 3 && mult.Cols() == 3);
    // Первый элемент: 1*1 + 2*4 = 9
    assert(mult.At(0,0) == 9);

    // Транспонирование
    auto trans = m.Transpose();
    assert(trans.Rows() == 2 && trans.Cols() == 3);
    assert(trans.At(0,0) == 1);
    assert(trans.At(1,0) == 2);

    // Норма Фробениуса
    double norm = m.Norm();
    double expected = std::sqrt(1.0 + 4.0 + 9.0 + 16.0 + 25.0 + 36.0); // сумма квадратов 1..6 = 91
    assert(std::abs(norm - expected) < 1e-9);

    std::cout << "Matrix tests passed!\n";
}

void runTests() {
    testDynamicArray();
    testLinkedList();
    testMutableArraySequence();
    testImmutableArraySequence();
    testMutableListSequence();
    testImmutableListSequence();
    testPolymorphism();
    testStack();
    testDeque();
    testQueue();
    testVector();
    testMatrix();
    std::cout << "All tests passed!\n";
}