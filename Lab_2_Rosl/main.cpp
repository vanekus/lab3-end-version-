#include <iostream>
#include <string>
#include "tests.h"
#include "ArraySequence.h"
#include "ListSequence.h"
#include "Stack.h"
#include "Deque.h"
#include "Queue.h"
#include "Vector.h"
#include "Matrix.h"

// -------------------------------------------------------------
// Вспомогательная функция печати последовательности (для тестов)
// -------------------------------------------------------------
void printSequence(Sequence<int>* seq, const std::string& name) {
    std::cout << name << " [";
    for (int i = 0; i < seq->GetLength(); ++i) {
        std::cout << seq->Get(i);
        if (i < seq->GetLength() - 1) std::cout << ", ";
    }
    std::cout << "]\n";
}

// -------------------------------------------------------------
// Подменю для стека
// -------------------------------------------------------------
void stackMenu(Stack<int>*& stack) {
    bool back = false;
    while (!back) {
        std::cout << "\n=== Stack Menu ===\n";
        std::cout << "1. Push\n";
        std::cout << "2. Pop\n";
        std::cout << "3. Top\n";
        std::cout << "4. Size\n";
        std::cout << "5. IsEmpty\n";
        std::cout << "6. Map (x2)\n";
        std::cout << "7. Where (even)\n";
        std::cout << "8. Reduce (sum)\n";
        std::cout << "9. Concat\n";
        std::cout << "10. GetSubsequence\n";
        std::cout << "11. ContainsSubsequence\n";
        std::cout << "12. Print (top to bottom)\n";
        std::cout << "0. Back to main menu\n";
        std::cout << "Choose: ";

        int op;
        std::cin >> op;
        if (std::cin.fail()) {
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            std::cout << "Invalid input.\n";
            continue;
        }

        try {
            if (op == 0) back = true;
            else if (op == 1) { // Push
                if (!stack) {
                    std::cout << "Stack not created. Create it first? (y/n): ";
                    char c; std::cin >> c;
                    if (c == 'y' || c == 'Y') {
                        delete stack;
                        stack = new Stack<int>(new MutableListSequence<int>());
                        std::cout << "Empty stack (LinkedList) created.\n";
                    } else continue;
                }
                int val;
                std::cout << "Value: "; std::cin >> val;
                stack->Push(val);
                std::cout << "Pushed.\n";
            }
            else if (op == 2) { // Pop
                if (!stack || stack->IsEmpty()) {
                    std::cout << "Stack empty or not created.\n";
                    continue;
                }
                std::cout << "Popped: " << stack->Pop() << "\n";
            }
            else if (op == 3) { // Top
                if (!stack || stack->IsEmpty()) {
                    std::cout << "Stack empty or not created.\n";
                    continue;
                }
                std::cout << "Top: " << stack->Top() << "\n";
            }
            else if (op == 4) { // Size
                if (!stack) {
                    std::cout << "Stack not created.\n";
                    continue;
                }
                std::cout << "Size: " << stack->Size() << "\n";
            }
            else if (op == 5) { // IsEmpty
                if (!stack) {
                    std::cout << "Stack not created.\n";
                    continue;
                }
                std::cout << (stack->IsEmpty() ? "Empty" : "Not empty") << "\n";
            }
            else if (op == 6) { // Map
                if (!stack) {
                    std::cout << "Stack not created.\n";
                    continue;
                }
                auto doubled = stack->Map([](int x) { return x * 2; });
                std::cout << "Mapped (top to bottom): ";
                while (!doubled.IsEmpty()) std::cout << doubled.Pop() << " ";
                std::cout << "\n";
            }
            else if (op == 7) { // Where
                if (!stack) {
                    std::cout << "Stack not created.\n";
                    continue;
                }
                auto evens = stack->Where([](int x) { return x % 2 == 0; });
                std::cout << "Filtered (even, top to bottom): ";
                while (!evens.IsEmpty()) std::cout << evens.Pop() << " ";
                std::cout << "\n";
            }
            else if (op == 8) { // Reduce
                if (!stack) {
                    std::cout << "Stack not created.\n";
                    continue;
                }
                int sum = stack->Reduce(0, [](int acc, int x) { return acc + x; });
                std::cout << "Sum: " << sum << "\n";
            }
            else if (op == 9) { // Concat
                if (!stack) {
                    std::cout << "Stack not created.\n";
                    continue;
                }
                int n;
                std::cout << "Number of elements for second stack: ";
                std::cin >> n;
                Stack<int> second(new MutableListSequence<int>());
                std::cout << "Enter elements: ";
                for (int i = 0; i < n; ++i) {
                    int v; std::cin >> v;
                    second.Push(v);
                }
                auto combined = stack->Concat(second);
                std::cout << "Concatenated (top to bottom): ";
                while (!combined.IsEmpty()) std::cout << combined.Pop() << " ";
                std::cout << "\n";
            }
            else if (op == 10) { // GetSubsequence
                if (!stack) {
                    std::cout << "Stack not created.\n";
                    continue;
                }
                int s, e;
                std::cout << "Start and end indices (0 = bottom): ";
                std::cin >> s >> e;
                try {
                    auto sub = stack->GetSubsequence(s, e);
                    std::cout << "Subsequence (top to bottom): ";
                    while (!sub.IsEmpty()) std::cout << sub.Pop() << " ";
                    std::cout << "\n";
                } catch (const std::exception& ex) {
                    std::cout << "Error: " << ex.what() << "\n";
                }
            }
            else if (op == 11) { // ContainsSubsequence
                if (!stack) {
                    std::cout << "Stack not created.\n";
                    continue;
                }
                int n;
                std::cout << "Number of elements for subsequence: ";
                std::cin >> n;
                Stack<int> sub(new MutableListSequence<int>());
                std::cout << "Enter elements (from bottom to top): ";
                for (int i = 0; i < n; ++i) {
                    int v; std::cin >> v;
                    sub.Push(v);
                }
                bool contains = stack->ContainsSubsequence(sub);
                std::cout << (contains ? "Yes, contains." : "No, not found.") << "\n";
            }
            else if (op == 12) { // Print
                if (!stack) {
                    std::cout << "Stack not created.\n";
                    continue;
                }
                const Sequence<int>* s = stack->AsSequence();
                std::cout << "Stack (top to bottom): ";
                for (int i = s->GetLength() - 1; i >= 0; --i)
                    std::cout << s->Get(i) << " ";
                std::cout << "\n";
            }
            else {
                std::cout << "Invalid option.\n";
            }
        } catch (const std::exception& e) {
            std::cout << "Error: " << e.what() << "\n";
        }
    }
}

// -------------------------------------------------------------
// Подменю для очереди
// -------------------------------------------------------------
void queueMenu(Queue<int>*& queue) {
    bool back = false;
    while (!back) {
        std::cout << "\n=== Queue Menu ===\n";
        std::cout << "1. Enqueue\n";
        std::cout << "2. Dequeue\n";
        std::cout << "3. Front\n";
        std::cout << "4. Size\n";
        std::cout << "5. IsEmpty\n";
        std::cout << "6. Map (x2)\n";
        std::cout << "7. Where (even)\n";
        std::cout << "8. Reduce (sum)\n";
        std::cout << "9. Concat\n";
        std::cout << "10. GetSubsequence\n";
        std::cout << "11. ContainsSubsequence\n";
        std::cout << "12. Zip (interleave)\n";
        std::cout << "13. Split (even/odd)\n";
        std::cout << "14. Print (front to back)\n";
        std::cout << "0. Back to main menu\n";
        std::cout << "Choose: ";

        int op;
        std::cin >> op;
        if (std::cin.fail()) {
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            std::cout << "Invalid input.\n";
            continue;
        }

        try {
            if (op == 0) back = true;
            else if (op == 1) { // Enqueue
                if (!queue) {
                    std::cout << "Queue not created. Create? (y/n): ";
                    char c; std::cin >> c;
                    if (c == 'y' || c == 'Y') {
                        delete queue;
                        queue = new Queue<int>(new MutableListSequence<int>());
                        std::cout << "Empty queue (LinkedList) created.\n";
                    } else continue;
                }
                int val;
                std::cout << "Value: "; std::cin >> val;
                queue->Enqueue(val);
                std::cout << "Enqueued.\n";
            }
            else if (op == 2) { // Dequeue
                if (!queue || queue->IsEmpty()) {
                    std::cout << "Queue empty or not created.\n";
                    continue;
                }
                std::cout << "Dequeued: " << queue->Dequeue() << "\n";
            }
            else if (op == 3) { // Front
                if (!queue || queue->IsEmpty()) {
                    std::cout << "Queue empty or not created.\n";
                    continue;
                }
                std::cout << "Front: " << queue->Front() << "\n";
            }
            else if (op == 4) { // Size
                if (!queue) {
                    std::cout << "Queue not created.\n";
                    continue;
                }
                std::cout << "Size: " << queue->Size() << "\n";
            }
            else if (op == 5) { // IsEmpty
                if (!queue) {
                    std::cout << "Queue not created.\n";
                    continue;
                }
                std::cout << (queue->IsEmpty() ? "Empty" : "Not empty") << "\n";
            }
            else if (op == 6) { // Map
                if (!queue) {
                    std::cout << "Queue not created.\n";
                    continue;
                }
                auto mapped = queue->Map([](int x) { return x * 2; });
                std::cout << "Mapped (front to back): ";
                while (!mapped.IsEmpty()) std::cout << mapped.Dequeue() << " ";
                std::cout << "\n";
            }
            else if (op == 7) { // Where
                if (!queue) {
                    std::cout << "Queue not created.\n";
                    continue;
                }
                auto evens = queue->Where([](int x) { return x % 2 == 0; });
                std::cout << "Filtered (even, front to back): ";
                while (!evens.IsEmpty()) std::cout << evens.Dequeue() << " ";
                std::cout << "\n";
            }
            else if (op == 8) { // Reduce
                if (!queue) {
                    std::cout << "Queue not created.\n";
                    continue;
                }
                int sum = queue->Reduce(0, [](int acc, int x) { return acc + x; });
                std::cout << "Sum: " << sum << "\n";
            }
            else if (op == 9) { // Concat
                if (!queue) {
                    std::cout << "Queue not created.\n";
                    continue;
                }
                int n;
                std::cout << "Number of elements for second queue: ";
                std::cin >> n;
                Queue<int> second(new MutableListSequence<int>());
                std::cout << "Enter elements: ";
                for (int i = 0; i < n; ++i) {
                    int v; std::cin >> v;
                    second.Enqueue(v);
                }
                auto combined = queue->Concat(second);
                std::cout << "Concatenated (front to back): ";
                while (!combined.IsEmpty()) std::cout << combined.Dequeue() << " ";
                std::cout << "\n";
            }
            else if (op == 10) { // GetSubsequence
                if (!queue) {
                    std::cout << "Queue not created.\n";
                    continue;
                }
                int s, e;
                std::cout << "Start and end indices (0 = front): ";
                std::cin >> s >> e;
                try {
                    auto sub = queue->GetSubsequence(s, e);
                    std::cout << "Subsequence (front to back): ";
                    while (!sub.IsEmpty()) std::cout << sub.Dequeue() << " ";
                    std::cout << "\n";
                } catch (const std::exception& ex) {
                    std::cout << "Error: " << ex.what() << "\n";
                }
            }
            else if (op == 11) { // ContainsSubsequence
                if (!queue) {
                    std::cout << "Queue not created.\n";
                    continue;
                }
                int n;
                std::cout << "Number of elements for subsequence: ";
                std::cin >> n;
                Queue<int> sub(new MutableListSequence<int>());
                std::cout << "Enter elements (from front to back): ";
                for (int i = 0; i < n; ++i) {
                    int v; std::cin >> v;
                    sub.Enqueue(v);
                }
                bool contains = queue->ContainsSubsequence(sub);
                std::cout << (contains ? "Yes, contains." : "No.") << "\n";
            }
            else if (op == 12) { // Zip
                if (!queue) {
                    std::cout << "Queue not created.\n";
                    continue;
                }
                int n;
                std::cout << "Number of elements for second queue: ";
                std::cin >> n;
                Queue<int> second(new MutableListSequence<int>());
                std::cout << "Enter elements: ";
                for (int i = 0; i < n; ++i) {
                    int v; std::cin >> v;
                    second.Enqueue(v);
                }
                auto zipped = queue->Zip(second);
                std::cout << "Zipped (front to back): ";
                while (!zipped.IsEmpty()) std::cout << zipped.Dequeue() << " ";
                std::cout << "\n";
            }
            else if (op == 13) { // Split
                if (!queue) {
                    std::cout << "Queue not created.\n";
                    continue;
                }
                auto [evenQ, oddQ] = queue->Split([](int x) { return x % 2 == 0; });
                std::cout << "Even queue (front to back): ";
                while (!evenQ.IsEmpty()) std::cout << evenQ.Dequeue() << " ";
                std::cout << "\nOdd queue (front to back): ";
                while (!oddQ.IsEmpty()) std::cout << oddQ.Dequeue() << " ";
                std::cout << "\n";
            }
            else if (op == 14) { // Print
                if (!queue) {
                    std::cout << "Queue not created.\n";
                    continue;
                }
                const Sequence<int>* s = queue->AsSequence();
                std::cout << "Queue (front to back): ";
                for (int i = 0; i < s->GetLength(); ++i)
                    std::cout << s->Get(i) << " ";
                std::cout << "\n";
            }
            else {
                std::cout << "Invalid option.\n";
            }
        } catch (const std::exception& e) {
            std::cout << "Error: " << e.what() << "\n";
        }
    }
}

// -------------------------------------------------------------
// Подменю для дека
// -------------------------------------------------------------
void dequeMenu(Deque<int>*& deq) {
    bool back = false;
    while (!back) {
        std::cout << "\n=== Deque Menu ===\n";
        std::cout << "1. PushFront\n";
        std::cout << "2. PushBack\n";
        std::cout << "3. PopFront\n";
        std::cout << "4. PopBack\n";
        std::cout << "5. Front\n";
        std::cout << "6. Back\n";
        std::cout << "7. Size\n";
        std::cout << "8. IsEmpty\n";
        std::cout << "9. Map (x2)\n";
        std::cout << "10. Where (even)\n";
        std::cout << "11. Reduce (sum)\n";
        std::cout << "12. Concat\n";
        std::cout << "13. GetSubsequence\n";
        std::cout << "14. ContainsSubsequence\n";
        std::cout << "15. Sort\n";
        std::cout << "16. Merge\n";
        std::cout << "17. Print (front to back)\n";
        std::cout << "0. Back to main menu\n";
        std::cout << "Choose: ";

        int op;
        std::cin >> op;
        if (std::cin.fail()) {
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            std::cout << "Invalid input.\n";
            continue;
        }

        try {
            if (op == 0) back = true;
            else if (op == 1) { // PushFront
                if (!deq) {
                    std::cout << "Deque not created. Create? (y/n): ";
                    char c; std::cin >> c;
                    if (c == 'y' || c == 'Y') {
                        delete deq;
                        deq = new Deque<int>(new MutableListSequence<int>());
                        std::cout << "Empty deque (LinkedList) created.\n";
                    } else continue;
                }
                int val;
                std::cout << "Value: "; std::cin >> val;
                deq->PushFront(val);
                std::cout << "Pushed front.\n";
            }
            else if (op == 2) { // PushBack
                if (!deq) {
                    std::cout << "Deque not created. Create? (y/n): ";
                    char c; std::cin >> c;
                    if (c == 'y' || c == 'Y') {
                        delete deq;
                        deq = new Deque<int>(new MutableListSequence<int>());
                        std::cout << "Empty deque (LinkedList) created.\n";
                    } else continue;
                }
                int val;
                std::cout << "Value: "; std::cin >> val;
                deq->PushBack(val);
                std::cout << "Pushed back.\n";
            }
            else if (op == 3) { // PopFront
                if (!deq || deq->IsEmpty()) {
                    std::cout << "Deque is empty or not created.\n";
                    continue;
                }
                std::cout << "Popped front: " << deq->PopFront() << "\n";
            }
            else if (op == 4) { // PopBack
                if (!deq || deq->IsEmpty()) {
                    std::cout << "Deque is empty or not created.\n";
                    continue;
                }
                std::cout << "Popped back: " << deq->PopBack() << "\n";
            }
            else if (op == 5) { // Front
                if (!deq || deq->IsEmpty()) {
                    std::cout << "Deque is empty or not created.\n";
                    continue;
                }
                std::cout << "Front: " << deq->Front() << "\n";
            }
            else if (op == 6) { // Back
                if (!deq || deq->IsEmpty()) {
                    std::cout << "Deque is empty or not created.\n";
                    continue;
                }
                std::cout << "Back: " << deq->Back() << "\n";
            }
            else if (op == 7) { // Size
                if (!deq) {
                    std::cout << "Deque not created.\n";
                    continue;
                }
                std::cout << "Size: " << deq->Size() << "\n";
            }
            else if (op == 8) { // IsEmpty
                if (!deq) {
                    std::cout << "Deque not created.\n";
                    continue;
                }
                std::cout << (deq->IsEmpty() ? "Empty" : "Not empty") << "\n";
            }
            else if (op == 9) { // Map
                if (!deq) {
                    std::cout << "Deque not created.\n";
                    continue;
                }
                auto mapped = deq->Map([](int x) { return x * 2; });
                std::cout << "Mapped (front to back): ";
                while (!mapped.IsEmpty()) std::cout << mapped.PopFront() << " ";
                std::cout << "\n";
            }
            else if (op == 10) { // Where
                if (!deq) {
                    std::cout << "Deque not created.\n";
                    continue;
                }
                auto evens = deq->Where([](int x) { return x % 2 == 0; });
                std::cout << "Filtered (even, front to back): ";
                while (!evens.IsEmpty()) std::cout << evens.PopFront() << " ";
                std::cout << "\n";
            }
            else if (op == 11) { // Reduce
                if (!deq) {
                    std::cout << "Deque not created.\n";
                    continue;
                }
                int sum = deq->Reduce(0, [](int acc, int x) { return acc + x; });
                std::cout << "Sum: " << sum << "\n";
            }
            else if (op == 12) { // Concat
                if (!deq) {
                    std::cout << "Deque not created.\n";
                    continue;
                }
                int n;
                std::cout << "Number of elements for second deque: ";
                std::cin >> n;
                Deque<int> second(new MutableListSequence<int>());
                std::cout << "Enter elements (will be pushed back): ";
                for (int i = 0; i < n; ++i) {
                    int val; std::cin >> val;
                    second.PushBack(val);
                }
                auto combined = deq->Concat(second);
                std::cout << "Concatenated (front to back): ";
                while (!combined.IsEmpty()) std::cout << combined.PopFront() << " ";
                std::cout << "\n";
            }
            else if (op == 13) { // GetSubsequence
                if (!deq) {
                    std::cout << "Deque not created.\n";
                    continue;
                }
                int start, end;
                std::cout << "Start and end indices (0 = front): ";
                std::cin >> start >> end;
                try {
                    auto sub = deq->GetSubsequence(start, end);
                    std::cout << "Subsequence (front to back): ";
                    while (!sub.IsEmpty()) std::cout << sub.PopFront() << " ";
                    std::cout << "\n";
                } catch (const std::exception& ex) {
                    std::cout << "Error: " << ex.what() << "\n";
                }
            }
            else if (op == 14) { // ContainsSubsequence
                if (!deq) {
                    std::cout << "Deque not created.\n";
                    continue;
                }
                int n;
                std::cout << "Number of elements for subsequence: ";
                std::cin >> n;
                Deque<int> sub(new MutableListSequence<int>());
                std::cout << "Enter elements (from front to back): ";
                for (int i = 0; i < n; ++i) {
                    int val; std::cin >> val;
                    sub.PushBack(val);
                }
                bool contains = deq->ContainsSubsequence(sub);
                std::cout << (contains ? "Yes, contains." : "No, not found.") << "\n";
            }
            else if (op == 15) { // Sort
                if (!deq) {
                    std::cout << "Deque not created.\n";
                    continue;
                }
                auto sorted = deq->Sort();
                std::cout << "Sorted deque (front to back): ";
                while (!sorted.IsEmpty()) std::cout << sorted.PopFront() << " ";
                std::cout << "\n";
            }
            else if (op == 16) { // Merge
                if (!deq) {
                    std::cout << "Deque not created.\n";
                    continue;
                }
                int n;
                std::cout << "Number of elements for second (sorted) deque: ";
                std::cin >> n;
                Deque<int> second(new MutableListSequence<int>());
                std::cout << "Enter elements in ascending order: ";
                for (int i = 0; i < n; ++i) {
                    int val; std::cin >> val;
                    second.PushBack(val);
                }
                auto merged = deq->Merge(second);
                std::cout << "Merged (front to back): ";
                while (!merged.IsEmpty()) std::cout << merged.PopFront() << " ";
                std::cout << "\n";
            }
            else if (op == 17) { // Print
                if (!deq) {
                    std::cout << "Deque not created.\n";
                    continue;
                }
                const Sequence<int>* s = deq->AsSequence();
                std::cout << "Deque (front to back): ";
                for (int i = 0; i < s->GetLength(); ++i)
                    std::cout << s->Get(i) << " ";
                std::cout << "\n";
            }
            else {
                std::cout << "Invalid option.\n";
            }
        } catch (const std::exception& e) {
            std::cout << "Error: " << e.what() << "\n";
        }
    }
}

// -------------------------------------------------------------
// Подменю для вектора
// -------------------------------------------------------------
void vectorMenu(Vector<int>*& vec) {
    bool back = false;
    while (!back) {
        std::cout << "\n=== Vector Menu ===\n";
        std::cout << "1. Set element\n";
        std::cout << "2. Print\n";
        std::cout << "3. Vector + Vector\n";
        std::cout << "4. Vector * scalar\n";
        std::cout << "5. Dot product\n";
        std::cout << "6. Norm\n";
        std::cout << "0. Back to main menu\n";
        std::cout << "Choose: ";

        int op;
        std::cin >> op;
        if (std::cin.fail()) {
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            std::cout << "Invalid input.\n";
            continue;
        }

        try {
            if (op == 0) back = true;
            else if (op == 1) { // Set element
                if (!vec) {
                    std::cout << "Vector not created. Create with dimension? (y/n): ";
                    char c; std::cin >> c;
                    if (c == 'y' || c == 'Y') {
                        int dim;
                        std::cout << "Dimension: ";
                        std::cin >> dim;
                        delete vec;
                        vec = new Vector<int>(dim);
                        std::cout << "Zero vector created.\n";
                    } else continue;
                }
                int idx, val;
                std::cout << "Index and value: ";
                std::cin >> idx >> val;
                (*vec)[idx] = val;
                std::cout << "Set.\n";
            }
            else if (op == 2) { // Print
                if (!vec) {
                    std::cout << "Vector not created.\n";
                    continue;
                }
                std::cout << "Vector: ";
                vec->Print();
                std::cout << "\n";
            }
            else if (op == 3) { // Vector + Vector
                if (!vec) {
                    std::cout << "Vector not created.\n";
                    continue;
                }
                int dim = vec->Size();
                Vector<int> other(dim);
                std::cout << "Enter " << dim << " elements: ";
                for (int i = 0; i < dim; ++i) {
                    int v; std::cin >> v;
                    other[i] = v;
                }
                auto sum = *vec + other;
                std::cout << "Sum: ";
                sum.Print();
                std::cout << "\n";
            }
            else if (op == 4) { // Vector * scalar
                if (!vec) {
                    std::cout << "Vector not created.\n";
                    continue;
                }
                int scalar;
                std::cout << "Scalar: ";
                std::cin >> scalar;
                auto prod = *vec * scalar;
                std::cout << "Product: ";
                prod.Print();
                std::cout << "\n";
            }
            else if (op == 5) { // Dot product
                if (!vec) {
                    std::cout << "Vector not created.\n";
                    continue;
                }
                int dim = vec->Size();
                Vector<int> other(dim);
                std::cout << "Enter " << dim << " elements: ";
                for (int i = 0; i < dim; ++i) {
                    int v; std::cin >> v;
                    other[i] = v;
                }
                int dp = vec->dot(other);
                std::cout << "Dot product: " << dp << "\n";
            }
            else if (op == 6) { // Norm
                if (!vec) {
                    std::cout << "Vector not created.\n";
                    continue;
                }
                std::cout << "Norm: " << vec->norm() << "\n";
            }
            else {
                std::cout << "Invalid option.\n";
            }
        } catch (const std::exception& e) {
            std::cout << "Error: " << e.what() << "\n";
        }
    }
}

// -------------------------------------------------------------
// Подменю для матрицы
// -------------------------------------------------------------
void matrixMenu(Matrix<int>*& mat) {
    bool back = false;
    while (!back) {
        std::cout << "\n=== Matrix Menu ===\n";
        std::cout << "1. Set element\n";
        std::cout << "2. Print\n";
        std::cout << "3. Matrix + Matrix\n";
        std::cout << "4. Matrix * scalar\n";
        std::cout << "5. Matrix * Matrix\n";
        std::cout << "6. Transpose\n";
        std::cout << "7. Norm\n";
        std::cout << "0. Back to main menu\n";
        std::cout << "Choose: ";

        int op;
        std::cin >> op;
        if (std::cin.fail()) {
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            std::cout << "Invalid input.\n";
            continue;
        }

        try {
            if (op == 0) back = true;
            else if (op == 1) { // Set element
                if (!mat) {
                    std::cout << "Matrix not created. Create? (y/n): ";
                    char c; std::cin >> c;
                    if (c == 'y' || c == 'Y') {
                        int r, c_;
                        std::cout << "Rows and cols: ";
                        std::cin >> r >> c_;
                        delete mat;
                        mat = new Matrix<int>(r, c_);
                        std::cout << "Zero matrix created.\n";
                    } else continue;
                }
                int i, j, val;
                std::cout << "Row col value: ";
                std::cin >> i >> j >> val;
                mat->At(i, j) = val;
                std::cout << "Set.\n";
            }
            else if (op == 2) { // Print
                if (!mat) {
                    std::cout << "Matrix not created.\n";
                    continue;
                }
                mat->Print();
            }
            else if (op == 3) { // Matrix + Matrix
                if (!mat) {
                    std::cout << "Matrix not created.\n";
                    continue;
                }
                int r = mat->Rows(), c_ = mat->Cols();
                Matrix<int> other(r, c_);
                std::cout << "Enter " << r << "x" << c_ << " elements:\n";
                for (int i = 0; i < r; ++i)
                    for (int j = 0; j < c_; ++j) {
                        int val; std::cin >> val;
                        other.At(i, j) = val;
                    }
                auto sum = *mat + other;
                std::cout << "Sum:\n";
                sum.Print();
            }
            else if (op == 4) { // Matrix * scalar
                if (!mat) {
                    std::cout << "Matrix not created.\n";
                    continue;
                }
                int scalar;
                std::cout << "Scalar: ";
                std::cin >> scalar;
                auto prod = *mat * scalar;
                std::cout << "Product:\n";
                prod.Print();
            }
            else if (op == 5) { // Matrix * Matrix
                if (!mat) {
                    std::cout << "Matrix not created.\n";
                    continue;
                }
                int r2, c2;
                std::cout << "Second matrix rows and cols: ";
                std::cin >> r2 >> c2;
                Matrix<int> other(r2, c2);
                std::cout << "Enter elements:\n";
                for (int i = 0; i < r2; ++i)
                    for (int j = 0; j < c2; ++j) {
                        int val; std::cin >> val;
                        other.At(i, j) = val;
                    }
                auto mult = *mat * other;
                std::cout << "Product:\n";
                mult.Print();
            }
            else if (op == 6) { // Transpose
                if (!mat) {
                    std::cout << "Matrix not created.\n";
                    continue;
                }
                auto trans = mat->Transpose();
                std::cout << "Transposed:\n";
                trans.Print();
            }
            else if (op == 7) { // Norm
                if (!mat) {
                    std::cout << "Matrix not created.\n";
                    continue;
                }
                std::cout << "Frobenius norm: " << mat->Norm() << "\n";
            }
            else {
                std::cout << "Invalid option.\n";
            }
        } catch (const std::exception& e) {
            std::cout << "Error: " << e.what() << "\n";
        }
    }
}

// -------------------------------------------------------------
// Главное меню
// -------------------------------------------------------------
void interact() {
    Stack<int>* currentStack = nullptr;
    Queue<int>* currentQueue = nullptr;
    Deque<int>* currentDeque = nullptr;
    Vector<int>* currentVector = nullptr;
    Matrix<int>* currentMatrix = nullptr;

    bool running = true;
    while (running) {
        std::cout << "\n===== MAIN MENU =====\n";
        std::cout << "1. Stack\n";
        std::cout << "2. Queue\n";
        std::cout << "3. Deque\n";
        std::cout << "4. Vector\n";
        std::cout << "5. Matrix\n";
        std::cout << "0. Exit\n";
        std::cout << "Choose: ";

        int choice;
        std::cin >> choice;
        if (std::cin.fail()) {
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            std::cout << "Invalid input.\n";
            continue;
        }

        switch (choice) {
            case 1: stackMenu(currentStack); break;
            case 2: queueMenu(currentQueue); break;
            case 3: dequeMenu(currentDeque); break;
            case 4: vectorMenu(currentVector); break;
            case 5: matrixMenu(currentMatrix); break;
            case 0: running = false; break;
            default: std::cout << "Wrong option.\n";
        }
    }

    delete currentStack;
    delete currentQueue;
    delete currentDeque;
    delete currentVector;
    delete currentMatrix;
}

int main() {
    runTests();
    interact();
    return 0;
}