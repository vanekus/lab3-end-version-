#pragma once
#include "Sequence.h"
#include "ListSequence.h"   // MutableListSequence
#include <stdexcept>
#include <utility>          // std::pair

template <typename T>
class Queue {
private:
    Sequence<T>* seq;       // владеющая последовательность (теперь список)

public:
    explicit Queue(Sequence<T>* implementation) : seq(implementation) {}
    ~Queue() { delete seq; }

    // Копирование запрещено
    Queue(const Queue&) = delete;
    Queue& operator=(const Queue&) = delete;

    // Перемещение разрешено (необходимо для Split)
    Queue(Queue&& other) noexcept : seq(other.seq) {
        other.seq = nullptr;
    }
    Queue& operator=(Queue&& other) noexcept {
        if (this != &other) {
            delete seq;
            seq = other.seq;
            other.seq = nullptr;
        }
        return *this;
    }

    // Основные операции очереди
    void Enqueue(const T& item) {
        Sequence<T>* newSeq = seq->Append(item);
        if (newSeq != seq) {
            delete seq;
            seq = newSeq;
        }
    }

    T Dequeue() {
        if (seq->GetLength() == 0)
            throw std::out_of_range("Queue is empty");
        T item = seq->GetFirst();
        Sequence<T>* newSeq = seq->RemoveAt(0);
        if (newSeq != seq) {
            delete seq;
            seq = newSeq;
        }
        return item;
    }

    const T& Front() const {
        if (seq->GetLength() == 0)
            throw std::out_of_range("Queue is empty");
        return seq->GetFirst();
    }

    bool IsEmpty() const { return seq->GetLength() == 0; }
    int Size() const { return seq->GetLength(); }
    const Sequence<T>* AsSequence() const { return seq; }

    // map
    template <typename Func>
    Queue<T> Map(Func f) const {
        Sequence<T>* newSeq = new MutableListSequence<T>();
        for (int i = 0; i < seq->GetLength(); ++i)
            newSeq = newSeq->Append(f(seq->Get(i)));
        return Queue<T>(newSeq);
    }

    // where
    template <typename Pred>
    Queue<T> Where(Pred pred) const {
        Sequence<T>* newSeq = new MutableListSequence<T>();
        for (int i = 0; i < seq->GetLength(); ++i) {
            T val = seq->Get(i);
            if (pred(val))
                newSeq = newSeq->Append(val);
        }
        return Queue<T>(newSeq);
    }

    // reduce
    template <typename Acc, typename BinOp>
    Acc Reduce(Acc init, BinOp op) const {
        Acc acc = init;
        for (int i = 0; i < seq->GetLength(); ++i)
            acc = op(acc, seq->Get(i));
        return acc;
    }

    // concat
    Queue<T> Concat(const Queue<T>& other) const {
        Sequence<T>* newSeq = new MutableListSequence<T>();
        for (int i = 0; i < seq->GetLength(); ++i)
            newSeq = newSeq->Append(seq->Get(i));
        for (int i = 0; i < other.seq->GetLength(); ++i)
            newSeq = newSeq->Append(other.seq->Get(i));
        return Queue<T>(newSeq);
    }

    // subsequence
    Queue<T> GetSubsequence(int start, int end) const {
        int len = seq->GetLength();
        if (start < 0 || end >= len || start > end)
            throw std::out_of_range("Invalid indices");
        Sequence<T>* newSeq = new MutableListSequence<T>();
        for (int i = start; i <= end; ++i)
            newSeq = newSeq->Append(seq->Get(i));
        return Queue<T>(newSeq);
    }

    // contains subsequence
    bool ContainsSubsequence(const Queue<T>& sub) const {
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

    // zip (сцепление)
    Queue<T> Zip(const Queue<T>& other) const {
        Sequence<T>* newSeq = new MutableListSequence<T>();
        int len1 = seq->GetLength();
        int len2 = other.seq->GetLength();
        int maxLen = (len1 > len2) ? len1 : len2;
        for (int i = 0; i < maxLen; ++i) {
            if (i < len1) newSeq = newSeq->Append(seq->Get(i));
            if (i < len2) newSeq = newSeq->Append(other.seq->Get(i));
        }
        return Queue<T>(newSeq);
    }

    // split
    template <typename Pred>
    std::pair<Queue<T>, Queue<T>> Split(Pred pred) const {
        Sequence<T>* seqTrue = new MutableListSequence<T>();
        Sequence<T>* seqFalse = new MutableListSequence<T>();
        for (int i = 0; i < seq->GetLength(); ++i) {
            T val = seq->Get(i);
            if (pred(val))
                seqTrue = seqTrue->Append(val);
            else
                seqFalse = seqFalse->Append(val);
        }
        return { Queue<T>(seqTrue), Queue<T>(seqFalse) };
    }
};