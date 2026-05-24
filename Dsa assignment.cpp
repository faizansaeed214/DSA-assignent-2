
Assignment 3 – Stacks and Queues


Resource Person: Dr. Sadaf Jabeen
Student Name: [Faizan Saeed]
Student ID: [f2024332013]

---

SECTION A – Stacks (15 Marks)

Q1 – Stack Theory (5 Marks)

Q1.1 – What is a Stack?

A stack is a linear data structure that follows the Last In, First Out (LIFO) principle. The last element added is the first one to be removed.
Real-world examples:

· Undo feature in text editors – each action is pushed onto a stack; pressing undo pops the last action.
· Browser back button – visited pages are stacked; clicking back goes to the previous page.

Q1.2 – Core Stack Operations

Operation Description Time Complexity Justification
push(x) Add element x to the top O(1) Insertion happens only at the top, no shifting
pop() Remove and return the top element O(1) Removal only from the top, no shifting
peek() Return top element without removal O(1) Direct access to top index/pointer
isEmpty() Check if stack has no elements O(1) Only checks a flag or top index

Q1.3 – Stack Overflow & Underflow

· Stack overflow – Occurs during push when the stack is full (array‑based fixed size). A proper implementation checks isFull() before pushing and prints an overflow message.
· Stack underflow – Occurs during pop or peek when the stack is empty. A robust implementation checks isEmpty() first and prints an underflow message instead of crashing.

Q1.4 – Array vs Linked List for Stack

Aspect Array Linked List
Memory Fixed size, may waste memory if underused. Grows dynamically, only uses needed memory.
Flexibility Size fixed at compile time (unless resized). No fixed size, can grow/shrink freely.
Overhead No per‑element pointer overhead. Each node stores an extra pointer (8 bytes on 64‑bit).
Cache Contiguous memory, cache friendly. Nodes scattered, worse cache locality.

Q1.5 – Trace of Stack Operations

Initially: empty stack []

Step Operation Return Value Stack State (top → bottom)
1 push(10) – [10]
2 push(20) – [20, 10]
3 push(5) – [5, 20, 10]
4 pop() 5 [20, 10]
5 peek() 20 [20, 10] (unchanged)
6 push(30) – [30, 20, 10]
7 pop() 30 [20, 10]
8 pop() 20 [10]

---

Q2 – Stack Implementation (8 Marks)

Q2.1 – Array‑based Stack (Fixed capacity 10)

```cpp
#include <iostream>
using namespace std;

class StackArray {
private:
    static const int CAPACITY = 10;
    int arr[CAPACITY];
    int topIndex;

public:
    StackArray() : topIndex(-1) {}

    void push(int val) {
        if (isFull()) {
            cout << "Stack Overflow! Cannot push " << val << endl;
            return;
        }
        arr[++topIndex] = val;
    }

    int pop() {
        if (isEmpty()) {
            cout << "Stack Underflow! Cannot pop from empty stack." << endl;
            return -1;
        }
        return arr[topIndex--];
    }

    int peek() {
        if (isEmpty()) {
            cout << "Stack is empty. No top element." << endl;
            return -1;
        }
        return arr[topIndex];
    }

    bool isEmpty() {
        return topIndex == -1;
    }

    bool isFull() {
        return topIndex == CAPACITY - 1;
    }

    void display() {
        if (isEmpty()) {
            cout << "Stack is empty." << endl;
            return;
        }
        cout << "Stack (top to bottom): ";
        for (int i = topIndex; i >= 0; i--)
            cout << arr[i] << " ";
        cout << endl;
    }
};
```

Q2.2 – Linked List‑based Stack (No fixed capacity)

```cpp
struct Node {
    int data;
    Node* next;
    Node(int val) : data(val), next(nullptr) {}
};

class StackList {
private:
    Node* topNode;

public:
    StackList() : topNode(nullptr) {}

    ~StackList() {
        while (!isEmpty())
            pop();
    }

    void push(int val) {
        Node* newNode = new Node(val);
        newNode->next = topNode;
        topNode = newNode;
    }

    int pop() {
        if (isEmpty()) {
            cout << "Stack Underflow! Cannot pop from empty stack." << endl;
            return -1;
        }
        Node* temp = topNode;
        int val = temp->data;
        topNode = topNode->next;
        delete temp;
        return val;
    }

    int peek() {
        if (isEmpty()) {
            cout << "Stack is empty. No top element." << endl;
            return -1;
        }
        return topNode->data;
    }

    bool isEmpty() {
        return topNode == nullptr;
    }

    void display() {
        if (isEmpty()) {
            cout << "Stack is empty." << endl;
            return;
        }
        cout << "Stack (top to bottom): ";
        Node* curr = topNode;
        while (curr) {
            cout << curr->data << " ";
            curr = curr->next;
        }
        cout << endl;
    }
};
```

Q2.3 – Demonstration in main()

```cpp
int main() {
    cout << "========== ARRAY STACK ==========" << endl;
    StackArray sa;
    // Push 5 values
    sa.push(10);
    sa.push(20);
    sa.push(30);
    sa.push(40);
    sa.push(50);
    sa.display();

    // Pop 2 values
    cout << "Popped: " << sa.pop() << endl;
    cout << "Popped: " << sa.pop() << endl;
    sa.display();

    // Attempt underflow
    for (int i = 0; i < 5; i++) sa.pop(); // empties it
    sa.pop(); // underflow message

    // Peek on non-empty stack (re-push one)
    sa.push(100);
    cout << "Peek: " << sa.peek() << endl;

    cout << "\n========== LINKED LIST STACK ==========" << endl;
    StackList sl;
    sl.push(1);
    sl.push(2);
    sl.push(3);
    sl.push(4);
    sl.push(5);
    sl.display();

    cout << "Popped: " << sl.pop() << endl;
    cout << "Popped: " << sl.pop() << endl;
    sl.display();

    // Underflow
    while (!sl.isEmpty()) sl.pop();
    sl.pop(); // underflow message

    sl.push(999);
    cout << "Peek: " << sl.peek() << endl;

    return 0;
}
```

---

Q3 – Balanced Brackets Checker (2 Marks)

Stack logic:
Iterate through each character. If it is an opening bracket ((, {, [), push it onto the stack. If it is a closing bracket (), }, ]), check if the stack is empty (unbalanced) or if the top of the stack does not match the corresponding opening bracket (unbalanced); otherwise pop the stack. At the end, the stack must be empty for the expression to be balanced.

```cpp
#include <stack>
#include <string>
using namespace std;

bool isBalanced(string expr) {
    stack<char> s;
    for (char ch : expr) {
        if (ch == '(' || ch == '{' || ch == '[') {
            s.push(ch);
        }
        else if (ch == ')' || ch == '}' || ch == ']') {
            if (s.empty()) return false;
            char top = s.top();
            if ((ch == ')' && top != '(') ||
                (ch == '}' && top != '{') ||
                (ch == ']' && top != '[')) {
                return false;
            }
            s.pop();
        }
    }
    return s.empty();
}

// Test in main:
// cout << isBalanced("(a+[b*(c+d)])") << endl; // 1 (true)
// cout << isBalanced("(a+(b-[c])") << endl;    // 0 (false)
```

---

SECTION B – Queues (15 Marks)

Q4 – Queue Theory (5 Marks)

Q4.1 – What is a Queue?

A queue is a linear data structure that follows the First In, First Out (FIFO) principle. The first element added is the first one to be removed.
Real-world examples:

· Printer spooler – print jobs are processed in the order they arrive.
· Ticket counter line – the person who arrives first gets served first.

Q4.2 – Core Queue Operations

Operation Description Time Complexity Justification
enqueue(x) Add element to the rear O(1) Insertion at rear, no shifting
dequeue() Remove and return front element O(1) Removal from front, no shifting
front() Return front element without removal O(1) Direct access via front pointer
isEmpty() Check if queue has no elements O(1) Checks front/rear flags or pointers

Q4.3 – Circular Queue

A circular queue connects the last position of the array back to the first, forming a logical circle. It reuses empty slots created by dequeues, preventing the need to shift elements.
Memory efficiency: A linear array queue wastes space once elements are dequeued because the front moves forward but those cells cannot be reused. A circular queue wraps the rear pointer using modulo arithmetic, so the array is fully utilised.
Front and rear pointers: Both move forward cyclically; when they reach the end, they wrap to index 0 using (index + 1) % capacity.

Q4.4 – Array vs Linked List for Queue

· Linked list is generally preferred for unbounded queues because it grows and shrinks dynamically without wasting memory or requiring resizing.
· Array disadvantage: Fixed capacity leads to overflow if many elements arrive, or wasted space if capacity is too large. Resizing an array is costly (O(n) copy).
· Scenario where array is disadvantageous: When the number of elements is unpredictable and can become very large – a linked list handles this gracefully.

Q4.5 – Trace of Queue Operations

Initially: empty queue [front → rear]

Step Operation Return Value Queue State (front → rear)
1 enqueue(5) – [5]
2 enqueue(12) – [5, 12]
3 enqueue(8) – [5, 12, 8]
4 dequeue() 5 [12, 8]
5 front() 12 [12, 8] (unchanged)
6 enqueue(20) – [12, 8, 20]
7 dequeue() 12 [8, 20]

---

Q5 – Queue Implementation (8 Marks)

Q5.1 – Linked List‑based Queue (with front & rear)

```cpp
struct Node {
    int data;
    Node* next;
    Node(int val) : data(val), next(nullptr) {}
};

class QueueList {
private:
    Node* frontNode;
    Node* rearNode;

public:
    QueueList() : frontNode(nullptr), rearNode(nullptr) {}

    ~QueueList() {
        while (!isEmpty())
            dequeue();
    }

    void enqueue(int val) {
        Node* newNode = new Node(val);
        if (isEmpty()) {
            frontNode = rearNode = newNode;
        } else {
            rearNode->next = newNode;
            rearNode = newNode;
        }
    }

    int dequeue() {
        if (isEmpty()) {
            cout << "Queue Underflow! Cannot dequeue from empty queue." << endl;
            return -1;
        }
        Node* temp = frontNode;
        int val = temp->data;
        frontNode = frontNode->next;
        if (frontNode == nullptr) rearNode = nullptr;
        delete temp;
        return val;
    }

    int front() {
        if (isEmpty()) {
            cout << "Queue is empty. No front element." << endl;
            return -1;
        }
        return frontNode->data;
    }

    bool isEmpty() {
        return frontNode == nullptr;
    }

    void display() {
        if (isEmpty()) {
            cout << "Queue is empty." << endl;
            return;
        }
        cout << "Queue (front → rear): ";
        Node* curr = frontNode;
        while (curr) {
            cout << curr->data << " ";
            curr = curr->next;
        }
        cout << endl;
    }
};
```

Q5.2 – Circular Queue (Array, fixed size 6)

```cpp
class CircularQueue {
private:
    static const int CAPACITY = 6;
    int arr[CAPACITY];
    int frontIdx, rearIdx;
    int count; // optional but simplifies emptiness/fullness

public:
    CircularQueue() : frontIdx(0), rearIdx(-1), count(0) {}

    bool isEmpty() { return count == 0; }
    bool isFull()  { return count == CAPACITY; }

    void enqueue(int val) {
        if (isFull()) {
            cout << "Circular Queue Overflow! Cannot enqueue " << val << endl;
            return;
        }
        rearIdx = (rearIdx + 1) % CAPACITY;
        arr[rearIdx] = val;
        count++;
    }

    int dequeue() {
        if (isEmpty()) {
            cout << "Circular Queue Underflow! Cannot dequeue." << endl;
            return -1;
        }
        int val = arr[frontIdx];
        frontIdx = (frontIdx + 1) % CAPACITY;
        count--;
        return val;
    }

    int front() {
        if (isEmpty()) {
            cout << "Queue is empty." << endl;
            return -1;
        }
        return arr[frontIdx];
    }

    void display() {
        if (isEmpty()) {
            cout << "Queue is empty." << endl;
            return;
        }
        cout << "Circular Queue (front → rear): ";
        for (int i = 0, idx = frontIdx; i < count; i++) {
            cout << arr[idx] << " ";
            idx = (idx + 1) % CAPACITY;
        }
        cout << endl;
    }
};
```

Q5.3 – Demonstration in main()

```cpp
int main() {
    cout << "========== LINKED LIST QUEUE ==========" << endl;
    QueueList ql;
    ql.enqueue(10);
    ql.enqueue(20);
    ql.enqueue(30);
    ql.enqueue(40);
    ql.enqueue(50);
    ql.display();

    cout << "Dequeued: " << ql.dequeue() << endl;
    cout << "Dequeued: " << ql.dequeue() << endl;
    ql.display();

    cout << "\n========== CIRCULAR QUEUE (size 6) ==========" << endl;
    CircularQueue cq;
    // Fill to capacity
    for (int i = 1; i <= 6; i++)
        cq.enqueue(i * 10);
    cq.display();

    // Attempt overflow
    cq.enqueue(999);

    // Dequeue 2, then enqueue 2 to demonstrate wrap‑around
    cout << "Dequeued: " << cq.dequeue() << endl;
    cout << "Dequeued: " << cq.dequeue() << endl;
    cq.enqueue(111);
    cq.enqueue(222);
    cq.display();

    return 0;
}
```

---

Q6 – Evaluate Postfix Expression (2 Marks)

Stack logic for postfix evaluation:
Scan the expression left to right.

· If a digit is encountered, push its integer value onto the stack.
· If an operator is encountered, pop two operands from the stack (right operand first, then left operand), apply the operator, and push the result.
· After processing all tokens, the stack’s only element is the result.
  Division by zero: check before dividing; print error and return -1.

```cpp
#include <stack>
#include <string>
#include <cctype>
using namespace std;

int evaluatePostfix(string expr) {
    stack<int> s;
    for (char ch : expr) {
        if (isdigit(ch)) {
            s.push(ch - '0');
        }
        else if (ch == '+' || ch == '-' || ch == '*' || ch == '/') {
            if (s.size() < 2) {
                cout << "Invalid expression: not enough operands." << endl;
                return -1;
            }
            int right = s.top(); s.pop();
            int left = s.top(); s.pop();
            int result;
            switch (ch) {
                case '+': result = left + right; break;
                case '-': result = left - right; break;
                case '*': result = left * right; break;
                case '/': 
                    if (right == 0) {
                        cout << "Division by zero error!" << endl;
                        return -1;
                    }
                    result = left / right;
                    break;
                default: return -1;
            }
            s.push(result);
        }
    }
    if (s.size() != 1) {
        cout << "Invalid expression: leftover operands." << endl;
        return -1;
    }
    return s.top();
}

// Tests:
// cout << evaluatePostfix("23+") << endl;      // 5
// cout << evaluatePostfix("53*2+") << endl;    // 17
// cout << evaluatePostfix("842-*") << endl;    // 16
```

---

GitHub Repository Link
https://github.com/YourUsername/DSA-Assignments

