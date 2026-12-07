// Min Deque
//

struct MIN_Deque {
    deque<int> dq;
    
    MIN_Queue() {}
 
    void push(int x) {
        while(!dq.empty() and x < dq.back()) {
            dq.pop_back();
        }
        dq.push_back(x);
    }
    void pop(int x) {
        if (dq.front() == x) {
            dq.pop_front();
        }
    }
    int query() {
        return dq.front();
    }
};

