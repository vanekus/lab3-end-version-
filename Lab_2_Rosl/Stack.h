#pragma once
#include "Sequence.h"
#include "ListSequence.h"   // MutableListSequence
#include <stdexcept>

template <typename T>
class Stack {
private:
    Sequence<T>* seq;       // теперь связный список

public:
    explicit Stack(Sequence<T>* implementation) : seq(implementation) {}
    ~Stack() { delete seq; }

    // Копирование запрещено
    Stack(const Stack&) = delete;
    Stack& operator=(const Stack&) = delete;

    // Перемещение разрешено (для возврата из Map, Where и т.д.)
    Stack(Stack&& other) noexcept : seq(other.seq) {
        other.seq = nullptr;
    }
    Stack& operator=(Stack&& other) noexcept {
        if (this != &other) {
            delete seq;
            seq = other.seq;
            other.seq = nullptr;
        }
        return *this;
    }

    void Push(const T& item) {
        Sequence<T>* newSeq = seq->Append(item);
        if (newSeq != seq) {
            delete seq;
            seq = newSeq;
        }
    }

    T Pop() {
        if (seq->GetLength() == 0)
            throw std::out_of_range("Stack is empty");
        T item = seq->GetLast();
        Sequence<T>* newSeq = seq->RemoveAt(seq->GetLength() - 1);
        if (newSeq != seq) {
            delete seq;
            seq = newSeq;
        }
        return item;
    }

    const T& Top() const {
        if (seq->GetLength() == 0)
            throw std::out_of_range("Stack is empty");
        return seq->GetLast();
    }

    bool IsEmpty() const { return seq->GetLength() == 0; }
    int Size() const { return seq->GetLength(); }
    const Sequence<T>* AsSequence() const { return seq; }

    // Дополнительные операции
    template <typename Func>
    Stack<T> Map(Func f) const {
        Sequence<T>* newSeq = new MutableListSequence<T>();
        for (int i = 0; i < seq->GetLength(); ++i)
            newSeq = newSeq->Append(f(seq->Get(i)));
        return Stack<T>(newSeq);
    }

    template <typename Pred>
    Stack<T> Where(Pred pred) const {
        Sequence<T>* newSeq = new MutableListSequence<T>();
        for (int i = 0; i < seq->GetLength(); ++i) {
            T val = seq->Get(i);
            if (pred(val))
                newSeq = newSeq->Append(val);
        }
        return Stack<T>(newSeq);
    }

    template <typename Acc, typename BinOp>
    Acc Reduce(Acc init, BinOp op) const {
        Acc acc = init;
        for (int i = 0; i < seq->GetLength(); ++i)
            acc = op(acc, seq->Get(i));
        return acc;
    }

    Stack<T> Concat(const Stack<T>& other) const {
        Sequence<T>* newSeq = new MutableListSequence<T>();
        for (int i = 0; i < seq->GetLength(); ++i)
            newSeq = newSeq->Append(seq->Get(i));
        for (int i = 0; i < other.seq->GetLength(); ++i)
            newSeq = newSeq->Append(other.seq->Get(i));
        return Stack<T>(newSeq);
    }

    Stack<T> GetSubsequence(int start, int end) const {
        int len = seq->GetLength();
        if (start < 0 || end >= len || start > end)
            throw std::out_of_range("Invalid indices");
        Sequence<T>* newSeq = new MutableListSequence<T>();
        for (int i = start; i <= end; ++i)
            newSeq = newSeq->Append(seq->Get(i));
        return Stack<T>(newSeq);
    }

    bool ContainsSubsequence(const Stack<T>& sub) const {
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
};