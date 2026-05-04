#include <iostream>
#include <stack>
using namespace std;

string transformInfixToPostfix(string s) {
    stack<char> st;
    string result;
    int n = s.size();
    bool expectNumber = true;

    for (int i = 0; i < n; i++) {

        if (s[i] == ' ') continue;

  
        if (isdigit(s[i])) {
            string num = "";
            while (i < n && isdigit(s[i])) {
                num += s[i];
                i++;
            }
            i--;
            result += num + " ";
            expectNumber = false;
        }

        else if (s[i] == '-' && expectNumber) {
            result += "0 ";
            st.push(s[i]);
        }
        
        else if (s[i] == '+' || s[i] == '-') {
            while (!st.empty() && (st.top() == '+' || st.top() == '-')) {
                result += st.top();
                result += " ";
                st.pop();
            }
            st.push(s[i]);
            expectNumber = true;
        }

        else if (s[i] == '(') {
            st.push(s[i]);
            expectNumber = true;
        }

        else if (s[i] == ')') {
            while (!st.empty() && st.top() != '(') {
                result += st.top();
                result += " ";
                st.pop();
            }
            if (!st.empty()) st.pop();
            expectNumber = false;
        }
    }

    while (!st.empty()) {
        result += st.top();
        result += " ";
        st.pop();
    }
    return result;
}

int postfixEvaluation(string s) {
    stack<int> st;
    int n = s.size();

    for (int i = 0; i < n; i++) {

        if (s[i] == ' ') continue;


        if (isdigit(s[i])) {
            int num = 0;
            while (i < n && isdigit(s[i])) {
                num = num * 10 + (s[i] - '0');
                i++;
            }
            i--;
            st.push(num);
        }

        else {
            int b = st.top(); st.pop();
            int a = st.top(); st.pop();

            if (s[i] == '+') st.push(a + b);
            else if (s[i] == '-') st.push(a - b);
        }
    }

    return st.top();
}


int evaluateInfixExpression(string s) {
    string postfix = transformInfixToPostfix(s);
    return postfixEvaluation(postfix);
}

int main() {
    string s;

    cout << "Enter expression: ";
    getline(cin, s);

    cout << "Result: " << evaluateInfixExpression(s) << endl;

    return 0;
}
