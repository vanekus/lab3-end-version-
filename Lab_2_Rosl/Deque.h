#pragma once
#include "ListSequence.h"    // MutableListSequence
#include "Sequence.h"
#include <stdexcept>
#include <utility>

template <typename T>
class Deque {
private:
    Sequence<T>* seq;   // теперь будет хранить именно MutableListSequence (но может и другую)

public:
    explicit Deque(Sequence<T>* implementation) : seq(implementation) {}
    ~Deque() { delete seq; }

    Deque(const Deque&) = delete;
    Deque& operator=(const Deque&) = delete;
    Deque(Deque&&) = delete;
    Deque& operator=(Deque&&) = delete;

    void PushFront(const T& item) {
        Sequence<T>* newSeq = seq->Prepend(item);
        if (newSeq != seq) { delete seq; seq = newSeq; }
    }

    void PushBack(const T& item) {
        Sequence<T>* newSeq = seq->Append(item);
        if (newSeq != seq) { delete seq; seq = newSeq; }
    }

    T PopFront() {
        if (seq->GetLength() == 0) throw std::out_of_range("Deque is empty");
        T item = seq->GetFirst();
        Sequence<T>* newSeq = seq->RemoveAt(0);
        if (newSeq != seq) { delete seq; seq = newSeq; }
        return item;
    }

    T PopBack() {
        if (seq->GetLength() == 0) throw std::out_of_range("Deque is empty");
        T item = seq->GetLast();
        Sequence<T>* newSeq = seq->RemoveAt(seq->GetLength() - 1);
        if (newSeq != seq) { delete seq; seq = newSeq; }
        return item;
    }

    const T& Front() const {
        if (seq->GetLength() == 0) throw std::out_of_range("Deque is empty");
        return seq->GetFirst();
    }

    const T& Back() const {
        if (seq->GetLength() == 0) throw std::out_of_range("Deque is empty");
        return seq->GetLast();
    }

    bool IsEmpty() const { return seq->GetLength() == 0; }
    int Size() const { return seq->GetLength(); }
    const Sequence<T>* AsSequence() const { return seq; }

    // Дополнительные операции – новые последовательности теперь тоже списки
    template <typename Func>
    Deque<T> Map(Func f) const {
        Sequence<T>* newSeq = new MutableListSequence<T>();
        for (int i = 0; i < seq->GetLength(); ++i)
            newSeq = newSeq->Append(f(seq->Get(i)));
        return Deque<T>(newSeq);
    }

    template <typename Pred>
    Deque<T> Where(Pred pred) const {
        Sequence<T>* newSeq = new MutableListSequence<T>();
        for (int i = 0; i < seq->GetLength(); ++i) {
            T val = seq->Get(i);
            if (pred(val)) newSeq = newSeq->Append(val);
        }
        return Deque<T>(newSeq);
    }

    template <typename Acc, typename BinOp>
    Acc Reduce(Acc init, BinOp op) const {
        Acc acc = init;
        for (int i = 0; i < seq->GetLength(); ++i)
            acc = op(acc, seq->Get(i));
        return acc;
    }

    Deque<T> Concat(const Deque<T>& other) const {
        Sequence<T>* newSeq = new MutableListSequence<T>();
        for (int i = 0; i < seq->GetLength(); ++i)
            newSeq = newSeq->Append(seq->Get(i));
        for (int i = 0; i < other.seq->GetLength(); ++i)
            newSeq = newSeq->Append(other.seq->Get(i));
        return Deque<T>(newSeq);
    }

    Deque<T> GetSubsequence(int start, int end) const {
        int len = seq->GetLength();
        if (start < 0 || end >= len || start > end)
            throw std::out_of_range("Invalid indices");
        Sequence<T>* newSeq = new MutableListSequence<T>();
        for (int i = start; i <= end; ++i)
            newSeq = newSeq->Append(seq->Get(i));
        return Deque<T>(newSeq);
    }

    bool ContainsSubsequence(const Deque<T>& sub) const {
        return ContainsSubsequence(sub.AsSequence());
    }

    bool ContainsSubsequence(const Sequence<T>* subSeq) const {
        int mainLen = seq->GetLength();
        int subLen = subSeq->GetLength();
        if (subLen == 0) return true;
        if (subLen > mainLen) return false;
        for (int i = 0; i <= mainLen - subLen; ++i) {
            bool match = true;
            for (int j = 0; j < subLen; ++j) {
                if (seq->Get(i + j) != subSeq->Get(j)) {
                    match = false;
                    break;
                }
            }
            if (match) return true;
        }
        return false;
    }

    Deque<T> Sort() const {
        int len = seq->GetLength();
        if (len <= 1) {
            Sequence<T>* newSeq = new MutableListSequence<T>();
            for (int i = 0; i < len; ++i) newSeq = newSeq->Append(seq->Get(i));
            return Deque<T>(newSeq);
        }
        T* arr = new T[len];
        for (int i = 0; i < len; ++i) arr[i] = seq->Get(i);
        // Пузырьковая сортировка
        for (int i = 0; i < len - 1; ++i)
            for (int j = 0; j < len - i - 1; ++j)
                if (arr[j] > arr[j+1]) {
                    T temp = arr[j];
                    arr[j] = arr[j+1];
                    arr[j+1] = temp;
                }
        Sequence<T>* newSeq = new MutableListSequence<T>();
        for (int i = 0; i < len; ++i) newSeq = newSeq->Append(arr[i]);
        delete[] arr;
        return Deque<T>(newSeq);
    }

    Deque<T> Merge(const Deque<T>& other) const {
        const Sequence<T>* s1 = seq;
        const Sequence<T>* s2 = other.seq;
        int i = 0, j = 0;
        int len1 = s1->GetLength(), len2 = s2->GetLength();
        Sequence<T>* newSeq = new MutableListSequence<T>();
        while (i < len1 && j < len2) {
            if (s1->Get(i) < s2->Get(j))
                newSeq = newSeq->Append(s1->Get(i++));
            else
                newSeq = newSeq->Append(s2->Get(j++));
        }
        while (i < len1) newSeq = newSeq->Append(s1->Get(i++));
        while (j < len2) newSeq = newSeq->Append(s2->Get(j++));
        return Deque<T>(newSeq);
    }
};